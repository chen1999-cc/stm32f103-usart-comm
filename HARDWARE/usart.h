#ifndef __USART_H
#define __USART_H
#include "stm32f10x.h"
#include <stdio.h>
#include <stdarg.h>

extern volatile uint8_t txbuf[];//发送缓存区
extern volatile uint8_t rxbuf[];//接收缓存区
extern uint8_t volatile rxbuf_flag;//接收完成标志位
extern uint8_t rxdata;//接收字节数据

void USART1_init(void);//usart1初始化
void USART1_send_byte(uint8_t byte);//usart1发送一个字节
void USART1_send_array(uint8_t *array,uint16_t len);//usart1发送一个数组
void USART1_send_string(char *string);//usart1发送一个字符串
void USART1_send_num(uint32_t num,uint8_t len);//发送一个数字
void USART1_sprintf(char* format, ...);//重定向sprintf
uint8_t USART1_getrxdata(void);//获取usart1数据
uint8_t USART1_getrxflag(void);//获取usart1的RXNE标志位

void USART1_sendpacket(void);//发送指令数据包
    
#endif
