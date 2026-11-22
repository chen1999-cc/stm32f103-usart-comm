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
#include "DHT11.h"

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
    DHT11_Init();
    
    //通信驱动
    USART1_DMA_Init();              //USART1初始化     PA9    PA10
    
    OLED_ShowString(1,3,"temp:");
    OLED_ShowString(3,3,"humi:");
    USART1_sprintf("你好\r\n");
    
    uint32_t lost_tick=my_system_tick;
    uint32_t sprintf_tick=my_system_tick;
    Send_Packet_Cmd(DHT11_GET_DATA);

    while(1){
        
        
        Cmd_Poll();
//        if(my_system_tick-sprintf_tick>500){
//            APP_Send_Data(DEV_OLED,0x04,(uint8_t*)"114514");
//            sprintf_tick=my_system_tick;
//        }
        if(my_system_tick-lost_tick>1500){
            lost_tick=my_system_tick;
            DHT11_Read_Data();
            OLED_ShowNum(1,10,DHT11_Raw_Data[2],2);
            OLED_ShowNum(1,13,DHT11_Raw_Data[3],2);
            OLED_ShowNum(3,10,DHT11_Raw_Data[0],2);
            OLED_ShowNum(3,13,DHT11_Raw_Data[1],2);
//            APP_Send_Data(DEV_DHT11,UPL_DHT11_DATA,DHT11_Raw_Data);
        }
        
        
      }    
}





