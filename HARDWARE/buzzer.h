#ifndef BUZZER_H
#define BUZZER_H

#include "stm32f10x.h"

void Buzzer_Init(void);     //Buzzer 初始化
void Buzzer_On(void);       //Buzzer 开启
void Buzzer_Off(void);      //Buzzer 关闭
void Buzzer_On_ms(uint16_t t);//Buzzer 开启 t 毫秒
void Buzzer_Test(void);     //测试函数

#endif
