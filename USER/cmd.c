#include "cmd.h"
#include <string.h>

volatile uint16_t dbg_len_before = 0;
volatile uint16_t dbg_pos_after  = 0;
volatile uint8_t  dbg_enq_cnt    = 0;   // 本次入队了几帧

static Cmd_t   cmd_packet[CMD_QUEUE_MAX];//指令包,一个数据段被处理成的多个指令，最多存CMD_QUEUE_MAX条
static uint8_t cmd_packet_w = 0;         //写入下一条指令的元素下标
static uint8_t cmd_packet_r = 0;         //读取下一条指令的元素下标
static uint8_t cmd_packet_cnt = 0;       //cmd_packet指令包内的指令数量
volatile uint16_t test_cmd_error = 0;    //指令包满错误次数
volatile uint16_t test_len_error = 0;    //长度错误次数
volatile uint16_t packet_error = 0;      //校验和失败丢包
volatile uint16_t tail_error = 0;        //包尾错误数量
volatile uint16_t ok_cnt = 0;      // 成功解出的帧数

/* ==============================================================================
*   清除ORE溢出标志位
* ============================================================================== */
static void USART1_ClearError(void){
    if(USART_GetFlagStatus(USART1, USART_FLAG_ORE) != RESET){
        (void)USART1->SR;
        (void)USART1->DR;
    }
}

/* ==============================================================================
*   取段函数：
*   1.定义中断状态暂存变量：primask
*   2.判断现在队列里面有没有数据段，没有则直接退出
*   3.保存当前中断状态，然后关闭中断
*   4.通过结构体指针取出一个数据段内容，队列段数量减1
*   5.通过设置中断状态函数，重新开启中断
* ============================================================================== */
static uint8_t PopSeg(queue_t *out){
    //1
    uint32_t primask;
    //2
    if (queue_cnt == 0) return 0;
    //3
    primask = __get_PRIMASK();     /* 保存当前中断状态 */
    __disable_irq();
    //4
    *out = queue[queue_r];
    queue_r = (queue_r + 1) % QUEUE_MAX;
    queue_cnt--;
    //5
    __set_PRIMASK(primask);        /* 恢复原状态，而不是无条件开中断 */
    return 1;
}
/* ==============================================================================
*   帧接收函数：（将Cmd_Input切好的数据帧储存为指令）
*   1.判断当包内指令数量大于上限时丢弃数据。当指令过长时丢弃数据
*   2.复制Cmd_Input切好的数据帧到指令包
*   3.记录指令长度，指向下一条指令写入位置，包内指令数量加一
* ============================================================================== */
static uint8_t Cmd_Enqueue(const uint8_t *frame, uint16_t len){
    //1
    if (cmd_packet_cnt >= CMD_QUEUE_MAX) return 0;
    if (len > CMD_FRAME_MAX)          return 0;
    //2
    memcpy(cmd_packet[cmd_packet_w].buf, frame, len);
    //3
    cmd_packet[cmd_packet_w].len = len;
    cmd_packet_w = (cmd_packet_w + 1) % CMD_QUEUE_MAX;
    cmd_packet_cnt++;
    return 1;
}
/* ==============================================================================
*   帧处理函数：
*   1.定义所有数据缓存区parse_buf[512];定义数据缓存区实际长度parse_len = 0;初始化临时队列，i，POS，
*   2.将所有数据段内容拼接到数据缓存区parse_buf[512];
*           for(i=0;i<数据段长度 且 缓存区长度不超过上限;i++){
                缓存区parse_buf内容=rxbuf[(seg.head + i) % RXBUF_MAX];
            } 
            rxbuf最大容量只有RXBUF_MAX,512的上限足够容纳至少2个包，可以把包拼起来
*   3.扫描切帧
            (1)除非剩余数据小于8不够最短帧，否则死循环                                                 parse_buf = [55 01 02 03 00 00 CS FF  55 04 05 06 02 AA BB CS FF]  parse_len = 16
            (2)找包头       --> parse_buf[pos] == 0x55？不是就 pos++ 继续找；                          pos=0：0x55 对，dlen=parse_buf[4]=0，flen=8，pos+8≤16 对
            (3)计算帧长     --> dlen = parse_buf[pos+4]，flen = dlen ? dlen+7 : 8；                        包尾 parse_buf[7]=0xFF 对，校验和 对
            (4)数据够不够：pos + flen > parse_len 就 break，等下次拼进来再切；                               Cmd_Enqueue(parse_buf+0, 8)，pos=8
            (5)验证包尾和校验和。任何一项不对，pos++ 继续找下一个 0x55。                                 pos=8：0x55 对，dlen=parse_buf[12]=2，flen=9，pos+9=17>16 对
            (6)Cmd_Enqueue 入队，pos += flen 跳过这一帧，继续切下一帧。                                      break，等下次拼齐
            (7)切完或者剩半帧，退出循环
*   4.已经切过的部分丢弃，剩下的放前面
* ============================================================================== */
void Cmd_Input(void){
    USART1_ClearError();
    //1
    static uint8_t  parse_buf[512];
    static uint16_t parse_len = 0;
    queue_t seg;
    uint16_t i, pos;
    
    //2
    while (PopSeg(&seg)){
        if (parse_len + seg.data_len > sizeof(parse_buf)){
            uint16_t drop = parse_len / 2;               
            memmove(parse_buf, parse_buf + drop, parse_len - drop);
            parse_len -= drop;
        }
        if (parse_len + seg.data_len > sizeof(parse_buf)){
            continue;
        }
        for (i = 0; i < seg.data_len && parse_len < sizeof(parse_buf); i++){
            parse_buf[parse_len++] = rxbuf[(seg.head + i) % RX_BUF_MAX];
        }
    }
    //3
    pos = 0;
    dbg_len_before = parse_len;          // ← 加这行
    while (parse_len - pos >= 8){
        uint8_t  dlen;//指令标识数据长度位
        uint16_t flen;//指令长度

        if (parse_buf[pos] != 0x55){ //判断包头
            pos++; 
            continue; 
        }else{
            dlen = parse_buf[pos + 4];
            flen = (dlen == 0) ? 8 : (dlen + 7);
        }
        
        if(flen>CMD_FRAME_MAX){
            pos ++;
            test_len_error += 1;
            continue; 
        }
        
        if (pos + flen > parse_len) break;//如果越界，证明还有半帧在下一个段，先退出
        
        if (parse_buf[pos + flen - 1] != 0xFF){ //判断包尾
            tail_error += 1;
            pos++; 
            continue; 
        }else{
            uint8_t  sum = 0;
            uint16_t k;
            for (k = 0; k < flen - 2; k++) sum += parse_buf[pos + k];
            if (sum != parse_buf[pos + flen - 2]){
                pos++; 
                packet_error += 1;
                continue; 
            }
        }
        
        if(!Cmd_Enqueue(&parse_buf[pos], flen)){
            test_cmd_error += 1; 
        }else dbg_enq_cnt++;                       // ← 加这行
        pos += flen;
        
         dbg_pos_after = pos;                 // ← 加这行
    }

    //4已经切过的部分丢弃，剩下的放前面
    if (pos > 0) {
        uint16_t remain = parse_len - pos;
        if (remain > 0) memmove(parse_buf, parse_buf + pos, remain);
        parse_len = remain;
    }
    
}
/* ==============================================================================
*   取指执行：
*   1.包里面没有指令，返回
*   2.包里面有指令，把指令赋给参数
*   3.读指针前进
*   4.包内指令数量减1
* ============================================================================== */
uint8_t Cmd_Get(Cmd_t *out){
    if (cmd_packet_cnt == 0) return 0;
    *out = cmd_packet[cmd_packet_r];
    cmd_packet_r = (cmd_packet_r + 1) % CMD_QUEUE_MAX;
    cmd_packet_cnt--;
    ok_cnt++; 
    return 1;
}

/* ==============================================================================
*   发送指令：
*   1.设置包长，没数据=8，有数据+7；如果包太长就退出
*   2.初始化临时变量 i,检验和sum
*   3.设置包头、包尾、校验和
*   4.有数据时复制数据到指令
*   5.计算校验和
*   6.赋值包尾，校验和
*   7.DMA转运发送
* ============================================================================== */
uint8_t Send_Cmd(uint8_t main_cmd,uint8_t Sec1,uint8_t Sec2,uint8_t data_len,uint8_t* data){
   
    if(data_len >121){
        return 0;
    }
    
    uint8_t cmd_len = (data_len>0)?data_len+7:8;
    
    uint8_t i=0;
    uint16_t sum=0;
    
    txbuf[0] = 0x55;
    txbuf[1] = main_cmd;
    txbuf[2] = Sec1;
    txbuf[3] = Sec2;
    txbuf[4] = data_len;
    txbuf[5] = 0x00;    //将数据区首地址内容覆写为0；防止有残余数据扰乱
    
    if(data_len > 0 && data != NULL){
        memcpy((void *)&txbuf[5], data, data_len);
    };
    
    for(i = 0;i < cmd_len - 2;i++){
        sum += txbuf[i];
    }
    
    txbuf[cmd_len-2] = sum%256;
    txbuf[cmd_len-1] = 0xFF;
    
    if(MyDma_Work(cmd_len)==0){
        return 0;
    }
    return 1;
}

    
