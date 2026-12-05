#ifndef MY_IIC_H
#define MY_IIC_H

#include "stm32f10x.h"

void My_I2c_Init(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin);    //IIC 初始化
void My_I2c_Start(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin);   //IIC 起始信号发送
void My_I2c_Stop(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin);    //IIC 结束信号发送
void My_I2c_SendByte(uint8_t byte,GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin);//IIC 发送一个字节
uint8_t My_I2c_ReadByte(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin);          //IIC 读取一个字节
void My_I2c_SendACK(uint8_t ack,GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin);  //IIC 发送应答位
uint8_t My_I2c_ReadACK(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin);           //IIC 读取应答位

#endif
