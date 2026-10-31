#ifndef RGB_H
#define RGB_H

#include "stm32f10x.h"

typedef enum {
    noset = 0, red, green, blue, yellow, cyan, purple, white,
    RGB_COLOR_MAX
} rgb_color_t;
/*
noset     0  熄灭
red       1  红色   
green     2  绿色      
blue      3  蓝色
yellow    4  黄色
cyan      5  青蓝色
purple    6  紫色
white     7  白色   
*/
void RGB_Init(void);//RGB初始化函数
void RGB_SetRGB(uint8_t r,uint8_t g,uint8_t b);//RGB 自定义设置颜色
void RGB_Show(rgb_color_t  color);//RGB颜色显示函数
void RGB_Test(void);//RGB颜色切换测试函数

#endif
