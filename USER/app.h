#ifndef APP_H
#define APP_H

#include "stm32f10x.h"
#include "Delay.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "led.h"
#include "usart.h"
#include "OLED.h"
#include "RGB.h"
#include "Buzzer.h"
#include "key.h"
#include "MY_DMA.h"
#include "cmd.h"
#include "DHT11.h"

typedef enum {
    COMM_IDLE = 0,      // 空闲，没有指令在等待
    COMM_WAIT_ACK,      // 已发送，正在等待应答
    COMM_SUCCESS,       // 收到应答，通信成功
    COMM_FAILED         // 重试次数耗尽，彻底失败
} CommState_t;

typedef struct {
    CommState_t state;          // 当前状态
    uint8_t     tx_buf[128];    // 暂存发送的指令（重传时要用）
    uint8_t     tx_len;         // 发送长度
    uint32_t    send_time;      // 上次发送的时间戳
    uint8_t     retry_count;    // 已重传次数
    uint8_t     max_retry;      // 最大重传次数（如 3 次）
    uint32_t    timeout_ms;     // 超时时间（如 100ms）
} CommManager_t;

extern CommManager_t app;

#define DEV_LED   0x01
#define DEV_RGB   0x02
#define DEV_OLED  0x03
#define DEV_DHT11 0x04

#define GET_DHT11_TEMP  0x01
#define GET_DHT11_HUMI  0x02
#define GET_DHT11_DATA  0x03
#define UPL_DHT11_TEMP  0x04
#define UPL_DHT11_HUMI  0x05
#define UPL_DHT11_DATA  0x06

void Cmd_Dispatch(Cmd_t *cmd);  //指令处理函数
void Cmd_Poll(void);            //通用指令获取
uint8_t App_Send(uint8_t *cmd,uint16_t len);//业务层发送指令函数，有超时重传机制，需配合使用
void re_Send(void);             //超时重传处理
CommState_t Get_State(void);    //获取ACK标志位
void Reset_App_State(void);     //重置ACK标志位
void Send_Packet_Cmd(uint8_t *cmd);//发送预置指令包
void APP_Send_Data(uint8_t dev,uint8_t Sec,uint8_t *data);//用户层使用指令函数



//指令包数组
extern uint8_t retransmission[8];//指令错误，请求重发
extern uint8_t ACK[8] ;          //回复指令
extern uint8_t REQ1[8];          //握手1
extern uint8_t REQ2[8];          //握手2
extern uint8_t REQ3[8];          //握手3

extern uint8_t PC13_LED_ON[8];   //LED翻转
extern uint8_t PC13_LED_OFF[8];  //LED亮  
extern uint8_t PC13_LED_TURN[8]; //LED灭  

extern uint8_t RGB_SHOW_NOSET[8]; //RGB灭
extern uint8_t RGB_SHOW_BLUE[8];  //RGB蓝
extern uint8_t RGB_SHOW_GREEN[8]; //RGB绿
extern uint8_t RGB_SHOW_CYAN[8];  //RGB青
extern uint8_t RGB_SHOW_RED[8];   //RGB红
extern uint8_t RGB_SHOW_PURPLE[8];//RGB紫
extern uint8_t RGB_SHOW_YELLOW[8];//RGB黄
extern uint8_t RGB_SHOW_WHITE[8]; //RGB白

extern uint8_t DHT11_GET_TEMP[8]; //获取DHT11温度数据
extern uint8_t DHT11_GET_HUMI[8]; //获取DHT11湿度数据
extern uint8_t DHT11_GET_DATA[8]; //获取DHT11所有数据

#endif


