#ifndef   __LED_H
#define  __LED_H
#include "stm32f10x.h"
void LED_Init(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin);
void LED_ON(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin);
void LED_OFF(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin);
void LED_On(void);
void LED_Off(void);
#endif
