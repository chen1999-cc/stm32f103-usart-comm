#include "app.h"

void Cmd_Dispatch(Cmd_t *cmd){
    // 55    01   01   00     00     00   xx     FF
    // head main Sec1 Sec2 data_len data 校验和 tail   
    uint8_t  main_cmd = cmd->buf[1];//主指令
    uint8_t  Sec1     = cmd->buf[2];//副指令1
    uint8_t  Sec2     = cmd->buf[3];//副指令2
    uint8_t  data_len = cmd->buf[4];//数据长度
    uint8_t *data     =&cmd->buf[5];//数据
    cmd->cs           = cmd->buf[cmd->len-2];//校验和
    switch (main_cmd) {
    case 0x01:   /* LED 控制 */
        if(Sec1 == 0x01){
//            LED_Turn(GPIOC, GPIO_Pin_13);
        }
        break;
    case 0x02:
        break;
    
    }
    //下面几行仅测试使用，非测试时请注释
//    USART1_sprintf("%d\t%d\t%d\t%d\t%d\t\n",main_cmd,Sec1,Sec2,data_len,cmd->cs);
//    USART1_sprintf("\r\n");
//    OLED_ShowNum(3,7,cmd->cs,3);
//    OLED_ShowNum(4,7,Send_Cmd( main_cmd, Sec1, Sec2, data_len,data),3);
}

