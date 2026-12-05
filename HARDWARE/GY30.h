#ifndef GY30_H
#define GY30_H

extern uint16_t light;
extern uint16_t light_max;
extern uint16_t light_min;
    
void GY30_Start(void);           //GY30 起始信号发送
void GY30_Stop(void);            //GY30 结束信号发送
void GY30_SendByte(uint8_t byte);//GY30 发送一个字节
uint8_t GY30_ReadByte(void);     //GY30 读取一个字节
void GY30_SendACK(uint8_t ack);  //GY30 发送应答位
uint8_t GY30_ReadACK(void);      //GY30 读取应答位
uint8_t GY30_Init(void);            //GY30 初始化
uint8_t GY30_Get_Power(void);       //GY30 上电
uint8_t GY30_Set(void);             //设置连续采集
uint16_t GY30_GetData(void);      //GY30 读取数据



#endif



