#include "usart.h"
#include "MY_DMA.h"

uint8_t USART1_RX_DATA=0;
uint8_t USART1_RX_FLAG=0;
uint8_t rxdata;                 //接收字节数据
uint8_t volatile rxbuf[200];    //接收缓存区
uint8_t volatile txbuf[200];    //发送缓存区
uint8_t volatile rxbuf_flag;    //接收完成标志位
//弃用，在连续发包时，容易丢失正确的head位置
uint16_t volatile data_len=0;            //数据长度
uint16_t volatile rx_packet_head=0;      //本次中断开始的位置
uint16_t volatile rx_packet_tail=0;      //本次中断结束的位置
//改用模拟队列，记录多个包的头，先入先用，防止丢失包头

queue_t volatile queue[QUEUE_MAX];//创建队列，长度为10
uint8_t volatile queue_w = 0;     //中断写指针 
uint8_t volatile queue_r = 0;     //主循环读指针 
uint8_t volatile queue_cnt = 0;   //当前段数 

void USART1_init(void){
    //开启时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
    
    //定义GPIO初始化结构体 GPIO_InitStructure
    GPIO_InitTypeDef GPIO_InitStructure;
    //定义需要初始化的引脚 模式设置为复用推挽输出模式 速度为50mhz
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    //GPIO真正初始化
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//将PA10引脚初始化为上拉输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
/* ==============================================================================
*   串口初始化函数：
*   1.定义串口结构体
*   2.定义波特率    115200
*   3.设置流控      不启用
*   4.设置模式      发送 | 接收
*   5.设置校验位    不启用
*   6.设置停止位    1位
*   7.设置数据位    8位
*   8.用函数初始化USART
* ============================================================================== */
    USART_InitTypeDef USART_InitStruct;
    USART_InitStruct.USART_BaudRate = 115200;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_Init(USART1,&USART_InitStruct);
/* ==============================================================================
*   串口接收中断初始化函数：
*   1.开启USART1接收字节中断
*   2.设置优先级分组2
*   3.定义NVIC初始化结构体
*   4.结构体变量.NVIC_IRQChannel通道设置为USART1_IRQn中断
*   5.结构体变量.NVIC_IRQChannelCmd设置为使能
*   6.结构体变量.NVIC_IRQChannelPreemptionPriority指定IRQ通道的抢占优先级设置为1
*   7.结构体变量.NVIC_IRQChannelSubPriority通道内子优先级设置为1
*   8.用函数使NVIC初始化
* ============================================================================== */    
//    USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
//    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//    NVIC_InitTypeDef NVIC_InitStruct;
//    NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn;
//    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
//    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
//    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
//    NVIC_Init(&NVIC_InitStruct);
    /* ==============================================================================
*   串口帧传输中断初始化函数（搭配DMA循环转运）：
*   1.开启USART1接收完成后空闲中断
*   2.设置优先级分组2
*   3.定义NVIC初始化结构体
*   4.结构体变量.NVIC_IRQChannel通道设置为USART1_IRQn中断
*   5.结构体变量.NVIC_IRQChannelCmd设置为使能
*   6.结构体变量.NVIC_IRQChannelPreemptionPriority指定IRQ通道的抢占优先级设置为1
*   7.结构体变量.NVIC_IRQChannelSubPriority通道内子优先级设置为1
*   8.用函数使NVIC初始化
* ============================================================================== */ 
    USART_ITConfig(USART1,USART_IT_IDLE,ENABLE);
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVIC_InitStruct);
    //使能USART1的DMA通道
    USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);
    //使能USART1，串口开始运行
    USART_Cmd(USART1,ENABLE);
}

/* ==============================================================================
*   串口发送字节函数：
*   参数:一个字节数据
*   功能:将一个字节数据发送给其他串口RX
*   因为写 DR 时 TXE 由硬件清 0，搬入移位寄存器后自动置 1
*   所以STM32发送数据之后标志位为1，下一次发送时硬件自动置零，不需要if判断清空标志位
* ============================================================================== */
void USART1_send_byte(uint8_t byte){
    while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
    USART_SendData(USART1,byte);
}


/* ==============================================================================
*   串口发送数组函数：
*   参数1:一个数组数据
*   参数2:数组长度
*   功能:将一个数组发送给其他串口RX
* ============================================================================== */
void USART1_send_array(uint8_t *array,uint16_t len){
    uint16_t i;
    if(array == 0 || len == 0) return;   // 防空指针 / 空发送
    for(i=0;i<len;i++){
        USART1_send_byte(array[i]);
    }
    while(USART_GetFlagStatus(USART1,USART_FLAG_TC) == RESET);//保证数据发完
}


/* ==============================================================================
*   串口发送字符串函数：
*   参数1:一个字符串数据
*   功能:将一个字符串发送给其他串口RX
* ============================================================================== */
void USART1_send_string(char *string){
    uint16_t i;
    for(i=0;string[i]!='\0';i++){
        USART1_send_byte((uint8_t)string[i]);
    }
    while(USART_GetFlagStatus(USART1,USART_FLAG_TC) == RESET);//保证数据发完
}


/* ==============================================================================
*   求幂函数：计算 x 的 y 次方（y 为非负整数）
*   参数1: 底数 x
*   参数2: 指数 y
*   返回值: x^y
*   说明: 只用于小指数场景（这里最多算 10^9 或 10^10），用循环累乘即可，
*         不引入 <math.h> 的 pow()，避免浮点误差和额外库开销。
*
*   举例: num_pow(10, 3) -> 10*10*10 = 1000
*        num_pow(10, 0) -> 循环不执行，返回初始值 1（任何数的 0 次方为 1）
* ============================================================================== */
uint32_t num_pow(uint32_t x,uint32_t y){
    uint32_t result=1;
    while(y--){
        result *= x; // 循环 y 次，每次把 result 乘一次 x
    }
    return result;
}
/* ==============================================================================
*   串口发送数字函数：把一个整数按"十进制每一位"逐个字符发出去
*   参数1: num  要发送的整数（如 114514）
*   参数2: len  要发送的位数（总位数，含前导 0）
*   功能: 从最高位到最低位，每一位转成 ASCII 字符后通过串口发出
*   【原理——如何"按位"取出每一位】
*   设 num = 114514，len = 6（6 位），第 i 位（i 从 0 开始，0 是最高位）：
*       位数位次    i=0      i=1      i=2      i=3      i=4      i=5
*       权值        10^5     10^4     10^3     10^2     10^1     10^0
*       权值大小     100000   10000    1000     100      10       1
*       要取的位     万位     千位     百位     十位     个位      ...
*   公式：num / 10^(len-i-1) % 10
*         ↑                  ↑
*        先整除，把目标位"推到个位"     再对 10 取余，把个位"截出来"
*   具体演示 num=114514，len=6：
*   ┌─────┬──────────────┬───────────────┬──────────┬────────┬─────────┐
*   │  i  │  len-i-1     │ 10^(len-i-1)  │ num/权值 │ %10    │ +0x30   │
*   ├─────┼──────────────┼───────────────┼──────────┼────────┼─────────┤
*   │  0  │  5           │ 100000        │ 1        │ 1      │ 0x31 '1'│
*   │  1  │  4           │ 10000         │ 11       │ 1      │ 0x31 '1'│
*   │  2  │  3           │ 1000          │ 114      │ 4      │ 0x34 '4'│
*   │  3  │  2           │ 100          │ 1145     │ 5      │ 0x35 '5'│
*   │  4  │  1           │ 10            │ 11451    │ 1      │ 0x31 '1'│
*   │  5  │  0           │ 1             │ 114514   │ 4      │ 0x34 '4'│
*   └─────┴──────────────┴───────────────┴──────────┴────────┴─────────┘
*   最终串口依次发出字符：'1' '1' '4' '5' '1' '4'  —— 即 "114514"
*   【为什么最后要 +0x30】
*   数字 0~9 的数值和字符 '0'~'9' 的 ASCII 码相差 0x30
*   所以 num%10 得到的是 0~9 的数值，+0x30 后才是可以在串口助手显示的字符。
*   len 决定输出多少位：
*   - len 比实际位数大 -> 高位补 '0'（如 num=5, len=3 输出 "005"）
*   - len 比实际位数小 -> 高位被丢弃（如 num=114514, len=3 输出 "514"）
*   所以调用时要保证 len >= num 的十进制位数，否则会丢失高位。
*   调用示例: USART1_send_num(114514, 6);   // 串口输出 "114514"
* ============================================================================== */
void USART1_send_num(uint32_t num,uint8_t len){
    uint8_t i;
    
    if(len > 9) len = 9;
    for(i=0;i<len;i++){
         USART1_send_byte(num/num_pow(10,len-i-1)%10+0x30);
    }
}


/* ==============================================================================
*   重定向输出printf到USART1
* ============================================================================== */
int fputc(int ch ,FILE *f){
    USART1_send_byte(ch);
    return ch;
}


/* ==============================================================================
*   重定向输出sprintf到USART1
* ============================================================================== */
void USART1_sprintf(char* format, ...){
    char str[100];
    va_list arg;
    va_start(arg,format);
    vsnprintf(str,sizeof(str),format,arg);
    va_end(arg);
    USART1_send_string(str);
}
/* ==============================================================================
*   usart1的接收中断函数
*   包头55 包尾FF 最大数据量200字节
* ============================================================================== */
/*
void USART1_IRQHandler(void){
    static uint8_t RX_OK=0;
    static uint16_t RX_BUF_CNT=0;
    // ORE 溢出处理：必须读 SR + DR 才能清，否则接收可能永久卡死 
    if(USART_GetFlagStatus(USART1, USART_FLAG_ORE) != RESET){
        (void)USART1->SR;
        (void)USART1->DR;
    }
    //接收数据检测
    if(USART_GetFlagStatus(USART1,USART_FLAG_RXNE)==SET){
        rxdata=USART_ReceiveData(USART1);
        if(RX_OK==0){
            if(rxdata==0x55){
                RX_BUF_CNT=0;
                RX_OK=1;
            }
        }else if(RX_OK==1){
            if(rxdata==0xFF){
                rxbuf_flag=1;
                RX_BUF_CNT=0;
                RX_OK=0;
            }else{
                if(RX_BUF_CNT<200){
                    rxbuf[RX_BUF_CNT]=rxdata;
                    RX_BUF_CNT++;
                }else{
                    RX_BUF_CNT=0;
                    RX_OK=0;
                }
            }
            
        }
        USART_ClearITPendingBit(USART1,USART_IT_RXNE);
    }
}
*/
/* ==============================================================================
*   usart1的空闲中断函数
*   功能： MDA自动转运USART1->DR的字节数据到缓存区rxbuf[200]
*          放弃上版本CPU自主搬运数据判断指令结构
*          数据由DMA自动转存，本文件为驱动层，不负责指令解析
*          接受的数据在CMD.C中专门循环遍历，拆成多个指令，丢弃垃圾数据
*   实现方法：
*           1.判断是不是IDLE空闲中断
*           2.定义中断内临时变量
*                CNDTR:DMA循环模式CNDTR到200重置；此处为循环中剩余CNDTR数，表示还能搬几个字节到rxbuf，CNDTR=DMA_GetCurrDataCounter(DMA1_Channel5);
*                POS:  本次写入位置，表示DMA已经写到第几个格子    POS= (200 - CNDTR) % 200;
*           3.读取CNDTR剩余计数，用200-CNDTR判断写到哪里了
*                CNDTR: 200 → 0 递减，0 时硬件自动重装回 200
*                POS = 200 - CNDTR，落在 0~199
*                (200 - CNDTR) % 200：CNDTR=0 时 POS 归 0，不越界 
*           4.算本帧长度 = 本次位置 - 上次位置
*                (1)没有绕圈：POS >= rx_packet_tail，直接相减  --> data_len = POS - rx_packet_tail;
*                (2)绕圈了：  POS <= rx_packet_tail，加200再减 --> data_len = POS + 200 - rx_packet_tail;
*           5.弃用    本帧首尾在环形缓冲区里的下标
*                            head = 上次结束位置 = 本帧起点                 --> head=rx_packet_tail;
*                            tail = 起点 + 长度 - 1，绕圈时 %200 归到 0~199 --> tail=(rx_packet_tail + data_len - 1) % 200;
*           6.弃用    粗校验：至少 2 字节（包头+包尾），且首尾对得上。具体检验放在cmd.c中处理，这里只是保证收到至少完整的1帧
*           6.现版本  不检验：记录本帧开始位置方便解析指令 --> rx_packet_head = rx_packet_tail;
*                             缓存区接收完成标志位置1，只报告“有新数据”，不判断协议 --> rxbuf_flag = 1;          
*           7.记录本帧结束位置成为下一帧的起点 --> rx_packet_tail = POS;
*           8.清除IDLE标志位
* ============================================================================== */
//void USART1_IRQHandler(void){
//    //1
//    if(USART_GetFlagStatus(USART1, USART_FLAG_IDLE) == RESET){
//        return;
//    }
//    //2
//    uint16_t CNDTR,POS;
//    //3
//    CNDTR=DMA_GetCurrDataCounter(DMA1_Channel5);
//    POS= (200 - CNDTR) % 200;
//    //4
//    if (POS >= rx_packet_tail) {
//        data_len = POS - rx_packet_tail;
//    } else {
//        data_len = POS + 200 - rx_packet_tail;
//    }
//    //6
//    if (data_len > 0) {
//        rx_packet_head = rx_packet_tail;
//        rxbuf_flag = 1;          /* 只报告“有新数据”，不判断协议 */
//    }
//    //7 
//    rx_packet_tail = POS;
//    //8  清除IDLE标志位
//    (void)USART1->SR;
//    (void)USART1->DR;
//}

/* ==============================================================================
*   usart1的空闲中断函数
*   功能： MDA自动转运USART1->DR的字节数据到缓存区rxbuf[200]
*          放弃上版本单个头下标结构，改为用队列存取多个头，防止连续发包丢失头
*          数据由DMA自动转存，本文件为驱动层，不负责指令解析
*          接受的数据在CMD.C中专门循环遍历，拆成多个指令，丢弃垃圾数据
*   实现方法：
*           1.定义中断内临时变量
*                CNDTR:DMA循环模式CNDTR到200重置；此处为循环中剩余CNDTR数，表示还能搬几个字节到rxbuf，CNDTR=DMA_GetCurrDataCounter(DMA1_Channel5);
*                POS:  本次写入位置，表示DMA已经写到第几个格子    POS= (200 - CNDTR) % 200;
*                len:   数据包长度
*                           绕圈：  本次位置+200-上次结尾 --> len = POS + 200 - rx_packet_tail;
*                           不绕圈：本次位置-上次结尾    ---> len = POS - rx_packet_tail;
*           2.判断是不是IDLE空闲中断
*           3.读取CNDTR剩余计数，用200-CNDTR判断写到哪里了
*                CNDTR: 200 → 0 递减，0 时硬件自动重装回 200
*                POS = 200 - CNDTR，落在 0~199
*                (200 - CNDTR) % 200：CNDTR=0 时 POS 归 0，不越界 
*           4.算本帧长度 = 本次位置 - 上次位置
*                (1)没有绕圈：POS >= rx_packet_tail，直接相减  --> data_len = POS - rx_packet_tail;
*                (2)绕圈了：  POS <= rx_packet_tail，加200再减 --> data_len = POS + 200 - rx_packet_tail;
*           5.不检验数据包只记录位置   
*                if(当有数据时)：
*                    if(储存头下标的数量 < MAX):
*                       当前队列的头 = rx_packet_tail;
*                       当前队列的数据长度  = len;
*                       切换到队列的下一个 --> queue_w = (queue_w + 1) % QUEUE_MAX;
*                       储存头下标的数量++ --> queue_cnt++;
*           6.记录本帧结束位置成为下一帧的起点 --> rx_packet_tail = POS;
*           7.清除IDLE标志位
*
*   注意：在中断中使得变量++，主循环再直接读取并不安全
*         最好在主循环函数要访问队列时，先关闭中断功能，读取完成后再开启
          编译器指令：__disable_irq(); -->关闭MCU的中断功能
          编译器指令：__enable_irq();  -->开启MCU的中断功能
* ============================================================================== */
void USART1_IRQHandler(void)
{
    //1
    uint16_t CNDTR, POS, len;
    //2
    if (USART_GetFlagStatus(USART1, USART_FLAG_IDLE) == RESET) return;
    //3
    CNDTR = DMA_GetCurrDataCounter(DMA1_Channel5);
    POS   = (200 - CNDTR) % 200;
    //4
    if (POS >= rx_packet_tail){
        len = POS - rx_packet_tail;
    }else{
        len = POS + 200 - rx_packet_tail;
    }
    //5
    if (len > 0) {
        if (queue_cnt<QUEUE_MAX) {
            queue[queue_w].head = rx_packet_tail;
            queue[queue_w].data_len  = len;
            queue_w = (queue_w + 1) % QUEUE_MAX;
            queue_cnt++;
        }
        /* 队列满：丢弃本段，不覆盖旧段 */
    }
    //6
    rx_packet_tail = POS;
    //7
    (void)USART1->SR;
    (void)USART1->DR;
}
/* ==============================================================================
*   获取usart1的RXNE标志位
*   获取后清空标志位，方便做判断
* ============================================================================== */
uint8_t USART1_getrxflag(void){
    if(USART1_RX_FLAG==1){
        USART1_RX_FLAG=0;
        return 1;
    }
    return 0;
}

/* ==============================================================================
*   获取usart1数据
* ============================================================================== */
uint8_t USART1_getrxdata(void){
    return USART1_RX_DATA;
}
/* ==============================================================================
*   发送指令数据包
*   参数:指令包（4个字节，可以随时修改）
*   包头55，包尾FF
* ============================================================================== */
void USART1_sendpacket(void){
    USART1_send_byte(0x55);
    USART1_send_array((uint8_t *)txbuf,4);
    USART1_send_byte(0xFF);
}

/*
恢复默认配置——void USART_DeInit(USART_TypeDef* USARTx);
USART初始化——void USART_Init(USART_TypeDef* USARTx, USART_InitTypeDef* USART_InitStruct);
StructInit初始化——void USART_StructInit(USART_InitTypeDef* USART_InitStruct);
开启USART——void USART_Cmd(USART_TypeDef* USARTx, FunctionalState NewState);
配置USART中断——void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState);
开启USART到DMA的触发通道——void USART_DMACmd(USART_TypeDef* USARTx, uint16_t USART_DMAReq, FunctionalState NewState);
发送数据——void USART_SendData(USART_TypeDef* USARTx, uint16_t Data);
接受数据——uint16_t USART_ReceiveData(USART_TypeDef* USARTx);
获取标志位状态——FlagStatus USART_GetFlagStatus(USART_TypeDef* USARTx, uint16_t USART_FLAG);
清除标志位——void USART_ClearFlag(USART_TypeDef* USARTx, uint16_t USART_FLAG);
获取中断状态——ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT);
清除中断挂起位——void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT);
*/
