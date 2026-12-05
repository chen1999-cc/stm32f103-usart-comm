#ifndef DEVICE_H
#define DEVICE_H


#include "stm32f10x.h"


//驱动编号表
#define DEV_LED   0x01        //LED
#define DEV_RGB   0x02        //RGB
#define DEV_OLED  0x03        //OLED
#define DEV_DHT11 0x04        //DHT11
#define DEV_GY30  0x05        //GY30
//驱动指令表
//DHT11
#define GET_DHT11_TEMP  0x01  //获取下位机温度
#define GET_DHT11_HUMI  0x02  //获取下位机湿度
#define GET_DHT11_DATA  0x03  //获取下位机温湿度数据
#define UPL_DHT11_TEMP  0x04  //向上位机上传温度数据
#define UPL_DHT11_HUMI  0x05  //向上位机上传湿度数据
#define UPL_DHT11_DATA  0x06  //向上位机上传温湿度数据
//GY30
#define SET_GY30_MAX    0x01  //设置下位机最大光照值
#define SET_GY30_MIN    0x02  //设置下位机最小光照值
#define GET_GY30_DATA   0x03  //获取下位机光照值数据
#define UPL_GY30_DATA   0x04  //向上位机上传光照值数据

//指令包数组
extern uint8_t retransmission[8];//指令错误，请求重发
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

extern uint8_t GY30_GET_DATA[8];  //获取GY30数据

#endif
