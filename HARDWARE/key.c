#include "key.h"
#include "Delay.h"

#define KEY_GPIO_PORT GPIOA                  //引脚设置为GPIOA
#define KEY_RCC_APB2_CLK RCC_APB2Periph_GPIOA//时钟设置为GPIOA
#define KEY_GPIO_PIN1 GPIO_Pin_1             //引脚设置KEY_GPIO_PIN1-->GPIO_Pin_1
#define KEY_GPIO_PIN2 GPIO_Pin_2             //引脚设置KEY_GPIO_PIN2-->GPIO_Pin_2
/* ==============================================================================
*   函数名：按键 初始化
* ============================================================================== */
void Key_Init(void){
    GPIO_InitTypeDef GPIO_Initstructure;
    
    RCC_APB2PeriphClockCmd(KEY_RCC_APB2_CLK,ENABLE);
    GPIO_Initstructure.GPIO_Mode=GPIO_Mode_IPU;
    GPIO_Initstructure.GPIO_Pin=KEY_GPIO_PIN1|KEY_GPIO_PIN2;
    GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
    
    GPIO_Init(KEY_GPIO_PORT,&GPIO_Initstructure);
}
/* ==============================================================================
*   函数名：按键 检测函数
*   功能：将读取的引脚寄存器值返回。消抖20ms
*   隐患: 按下多长时间就延时多长时间
*   升级方向：状态机
* ============================================================================== */
uint8_t Key_GetNum(void){
    uint8_t keynum=0;
    if((GPIO_ReadInputDataBit(KEY_GPIO_PORT,KEY_GPIO_PIN1))==0){
        Delay_ms(20);
        
        if((GPIO_ReadInputDataBit(KEY_GPIO_PORT,KEY_GPIO_PIN1))==0){
            uint32_t start = my_system_tick;
            while((GPIO_ReadInputDataBit(KEY_GPIO_PORT,KEY_GPIO_PIN1))==0){
                if(my_system_tick-start>=300)return 255;
            }
        }
        
        Delay_ms(20);
        keynum=1;
    }
    if((GPIO_ReadInputDataBit(KEY_GPIO_PORT,KEY_GPIO_PIN2))==0){
        Delay_ms(20);
        
        if((GPIO_ReadInputDataBit(KEY_GPIO_PORT,KEY_GPIO_PIN2))==0){
            uint32_t start_2 = my_system_tick;
            while((GPIO_ReadInputDataBit(KEY_GPIO_PORT,KEY_GPIO_PIN2))==0){
                if(my_system_tick-start_2>=300)return 255;
            }
        }
        
        Delay_ms(20);
        keynum=2;
    }
    
    return keynum;
}
/*
//读取引脚所代表的输入寄存器的那一位的值（0或1）；
uint8_t GPIO_ReadInputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

//读取GPIOX的输入寄存器的值（16个引脚的值或）；
uint16_t GPIO_ReadInputData(GPIO_TypeDef* GPIOx);

//读取引脚所代表的输出寄存器的那一位的值（0或1）；
uint8_t GPIO_ReadOutputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

//读取GPIOX的输出寄存器的值（16个引脚的值或）；
uint16_t GPIO_ReadOutputData(GPIO_TypeDef* GPIOx);
*/
