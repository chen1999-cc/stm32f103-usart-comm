#ifndef __USART_H
#define __USART_H
#include "stm32f10x.h"
#include <stdio.h>
#include <stdarg.h>
//变量声明
extern volatile uint8_t txbuf[];//发送缓存区
extern volatile uint8_t rxbuf[];//接收缓存区
extern uint8_t volatile rxbuf_flag;//接收完成标志位
extern uint8_t rxdata;//接收字节数据
extern uint16_t volatile data_len;            //数据长度
extern uint16_t volatile rx_packet_tail;      //本次中断结束的位置
extern uint16_t volatile rx_packet_head;      //本次中断开始的位置

#define QUEUE_MAX 16
typedef struct{
    uint16_t head;
    uint16_t data_len;
}queue_t;
extern queue_t volatile queue[QUEUE_MAX];//创建队列，长度为10
extern uint8_t volatile queue_w;     //中断写指针 
extern uint8_t volatile queue_r;     //主循环读指针 
extern uint8_t volatile queue_cnt;   //当前段数 

//函数定义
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
