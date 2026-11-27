#ifndef APP_H
#define APP_H

#include "stm32f10x.h"
#include "cmd.h"
#include "device.h"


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
extern uint32_t copy_cmd_time;

void Cmd_Dispatch(Cmd_t *cmd);  //指令处理函数
void Cmd_Poll(void);            //通用指令获取
uint8_t App_Send(uint8_t *cmd,uint16_t len);//业务层发送指令函数，有超时重传机制，需配合使用
void re_Send(void);             //超时重传处理
CommState_t Get_State(void);    //获取ACK标志位
void Reset_App_State(void);     //重置ACK标志位
void Send_Packet_Cmd(uint8_t *cmd);//发送预置指令包
void APP_Send_Data(uint8_t dev,uint8_t Sec,uint8_t *data);//用户层使用指令函数
void Send_ACK(uint8_t seq);     //根据seq发送回复包




#endif


