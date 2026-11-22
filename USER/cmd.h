#ifndef __CMD_H
#define __CMD_H
#include "stm32f10x.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "usart.h"
#include "MY_DMA.h"

#define CMD_QUEUE_MAX   16      //指令队列最大数量
#define CMD_FRAME_MAX   128     //此处规定了一个数据帧的极限长度，过长就丢弃

typedef struct {
    uint8_t  buf[CMD_FRAME_MAX];//数据缓存
    uint16_t len;               //指令长度
    uint8_t  cs;                //帧内校验和，cmd.c 验证通过时存
} Cmd_t;

extern volatile uint16_t test_cmd_error;    //错误次数
extern volatile uint16_t packet_error;      //校验和失败丢包
extern volatile uint16_t tail_error;        //包尾错误数量
extern volatile uint16_t test_len_error;    //长度错误次数
extern volatile uint16_t ok_cnt;            //指令成功接收计数
uint8_t Cmd_Get(Cmd_t *out);                //指令获取函数
void Cmd_Input(void);                       //切帧函数
uint8_t Send_Cmd(uint8_t main_cmd,uint8_t Sec1,uint8_t Sec2,uint8_t data_len,uint8_t* data);//发送指令


//测试参数
extern volatile uint16_t dbg_len_before; 
extern volatile uint16_t dbg_pos_after ; 
extern volatile uint8_t  dbg_enq_cnt   ; 
    

#endif
