#include "stm32f10x.h"
#include "Delay.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "led.h"
#include "usart.h"
#include "OLED.h"
#include "RGB.h"
#include "Buzzer.h"
#include "key.h"
#include "MY_DMA.h"
#include "cmd.h"
void Cmd_Dispatch(Cmd_t *cmd);
uint8_t make=0x00;


int main(void)
{
    
    LED_Init(GPIOC,GPIO_Pin_13);    //LED初始化        PC13
    MyDma_Init();
    USART1_init();                  //USART1初始化     PA9    PA10
    OLED_Init();                    //OLED初始化       PB8    PB9
    RGB_Init();                     //RGB初始化        PB12   PB13   PB14
    Buzzer_Init();                  //蜂鸣器初始化     PB15
    Key_Init();                     //按键初始化       PA1    PA2
    
    
    
    
    USART1_sprintf("你好\r\n");
    OLED_ShowString(1,1,"rxdata:");
    OLED_ShowString(3,1,"txdata:");
    

    while(1){
        
        
        Cmd_Input();
        Cmd_t cmd;
        if (Cmd_Get(&cmd)) Cmd_Dispatch(&cmd);
        
        
    }   
}

void Cmd_Dispatch(Cmd_t *cmd){
    // 55    01   01   00     00     00   xx     FF
    // head main Sec1 Sec2 data_len data 校验和 tail
    uint8_t  main_cmd = cmd->buf[1];//
    uint8_t  Sec1     = cmd->buf[2];//
    uint8_t  Sec2     = cmd->buf[3];//
    uint8_t  data_len = cmd->buf[4];//
    uint8_t *data     =&cmd->buf[5];//
    
    switch (main_cmd) {
    case 0x01:   /* LED 控制 */
        if(Sec1 == 0x01){
            LED_Turn(GPIOC, GPIO_Pin_13);
        }
        break;
    case 0x02:
        break;
    
    }
    USART1_sprintf("%d\t%d\t%d\t%d\t%d\t\n",main_cmd,Sec1,Sec2,data_len,*data);
}

//make=Key_GetNum();
//        
//        switch (make){
//            case 1:
//                LED_Turn(GPIOC,GPIO_Pin_13);
//                break;
//            case 2:
//                LED_Turn(GPIOC,GPIO_Pin_13);
//                break;
//        }
