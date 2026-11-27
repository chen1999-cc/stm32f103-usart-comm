#ifndef DHT11_H
#define DHT11_H

#include "stm32f10x.h"
#include "Delay.h"

extern uint8_t DHT11_Raw_Data[5];   //DHT11 生数据，0湿度整，1湿度小，2温度整，3温度小
extern float humi;                  //DHT11 湿度
extern float temp;                  //DHT11 温度

void DHT11_Init(void);              //初始化
uint8_t DHT11_Read_Data(void);      //读取数据
uint8_t DHT11_Start_Async(void);    //DHT11发送起始信号函数（非阻塞状态机模式）
uint8_t DHT11_Read_Data_Sync(void); //DHT11读取数据函数（非阻塞状态机模式）
                                    

#endif 
