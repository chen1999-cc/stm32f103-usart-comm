#ifndef   __LED_H
#define  __LED_H
#include "stm32f10x.h"
void LED_Init(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin);//LED 初始化
void LED_ON(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin);//LED 点亮（给低电平）
void LED_OFF(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin);//LED 熄灭（给高电平）
void LED_Turn(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin);//LED 引脚电平翻转
void LED_On(void);
void LED_Off(void);
#endif
