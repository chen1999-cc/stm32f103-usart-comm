#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"

// 导出全局毫秒时基，供超时机制使用
extern volatile uint32_t my_system_tick;

void Delay_Init(void);    // 必须调用一次初始化！
void Delay_us(uint32_t xus);
void Delay_ms(uint32_t xms);
void Delay_s(uint32_t xs);

#endif
