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
#include "app.h"


int main(void)
{
    //系统
    Delay_Init();                   //系统时间初始化
    
    //基本调试外设驱动
    LED_Init(GPIOC,GPIO_Pin_13);    //LED初始化        PC13
    OLED_Init();                    //OLED初始化       PB8    PB9
    RGB_Init();                     //RGB初始化        PB12   PB13   PB14
    //Key_Init();                     //按键初始化       PA1    PA2
    
    //主要功能外设驱动
    Buzzer_Init();                  //蜂鸣器初始化     PB15
    
    //通信驱动
    USART1_DMA_Init();              //USART1初始化     PA9    PA10
    
    
    USART1_sprintf("你好\r\n");
    OLED_ShowString(1,1,"error:");
    OLED_ShowString(3,1,"rx_xx:");
    OLED_ShowString(4,1,"tx_xx:");

    while(1){
        
        
        Cmd_Input();
        Cmd_t cmd;
        if (Cmd_Get(&cmd)) Cmd_Dispatch(&cmd);
        OLED_ShowNum(1,7,test_cmd_error,2);//指令包满错误次数
        OLED_ShowNum(1,10,test_len_error,2);//长度错误次数
        OLED_ShowNum(2,7,packet_error,2);//校验和失败丢包
        OLED_ShowNum(2,10,tail_error,2);//包尾错误数量
        OLED_ShowNum(3,10,ok_cnt,4);//成功解出的帧数
        
        
        
      }    
    
}





