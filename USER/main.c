#include "stm32f10x.h"
#include <string.h>
#include <stdio.h>
#include "led.h"
#include "usart.h"
#include "OLED.h"
#include "Delay.h"
int main(void)
{
    
    LED_Init(GPIOC,GPIO_Pin_13);    //LED初始化        PC13
    USART1_init();                  //USART1初始化     PA9    PA10
    OLED_Init();                    //OLED初始化       PB8    PB9
    
    
    USART1_sprintf("你好\r\n");
    
    OLED_ShowString(1,1,"rxdata:");
    OLED_ShowString(3,1,"txdata:");

    while(1){
        
        OLED_ShowHexNum(2,1,rxbuf[0],2);
        OLED_ShowHexNum(2,4,rxbuf[1],2);
        OLED_ShowHexNum(2,7,rxbuf[2],2);
        OLED_ShowHexNum(2,10,rxbuf[3],2);
        if(rxbuf_flag==1){
            if(rxbuf[0]==0x00){
                if(rxbuf[1]==0x01&&rxbuf[2]==0x00&&rxbuf[3]==0x00){
                    LED_ON(GPIOC,GPIO_Pin_13);
                    printf("LED_ON\r\n");
                    rxbuf_flag=0;
                }else if(rxbuf[1]==0x00&&rxbuf[2]==0x00&&rxbuf[3]==0x00){
                    LED_OFF(GPIOC,GPIO_Pin_13);
                    printf("LED_OFF\r\n");
                    rxbuf_flag=0;
                }else{
                    printf("cmd error\r\n");
                    rxbuf_flag=0;
                }
            }else{
                printf("cmd error\r\n");
                rxbuf_flag=0;
            }
        }
        Delay_ms(200);
        
        
    }    
}
