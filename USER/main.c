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
#include "device.h"
#include "task.h"
#include "GY30.h"

int main(void)
{
    //系统
    Delay_Init();                   //系统时间初始化
    
    //基本调试外设驱动
    LED_Init(GPIOC,GPIO_Pin_13);    //LED初始化        PC13
    OLED_Init();                    //OLED初始化       PB8    PB9
    RGB_Init();                     //RGB初始化        PB12   PB13   PB14
    Key_Init();                     //按键初始化       PA1    PA2
    
    //主要功能外设驱动
    Buzzer_Init();                  //蜂鸣器初始化     PB15
    DHT11_Init();
    if(GY30_Init()!=0){
        OLED_ShowString(4,1,"GY30 ERR");
    }
    
    //通信驱动
    USART1_DMA_Init();              //USART1初始化     PA9    PA10
    app.state=COMM_IDLE;
    
    OLED_ShowString(1,3,"temp:");
    OLED_ShowString(3,3,"humi:");
    
    
    

    while(1){
        
        
        Cmd_Poll();
        Background_Task();
        
        
    }      
}





