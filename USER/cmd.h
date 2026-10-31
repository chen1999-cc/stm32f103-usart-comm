#ifndef __CMD_H
#define __CMD_H
#include "stm32f10x.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "usart.h"


#define CMD_QUEUE_MAX   16
#define CMD_FRAME_MAX   128     //此处规定了一个数据帧的极限长度，过长就丢弃

typedef struct {
    uint8_t  buf[CMD_FRAME_MAX];
    uint16_t len;
} Cmd_t;

extern volatile uint16_t test_cmd_error;    //错误次数
extern volatile uint16_t packet_error;      //校验和失败丢包
extern volatile uint16_t tail_error;        //包尾错误数量

uint8_t Cmd_Get(Cmd_t *out);
void Cmd_Input(void);

#endif
