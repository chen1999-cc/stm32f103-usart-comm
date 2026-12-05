#include "stm32f10x.h"
#include "MY_IIC.h"
#include "GY30.h"
#include "Delay.h"

#define GY30_CLK  GPIO_Pin_6  
#define GY30_SDA  GPIO_Pin_7  
#define GY30_PORT GPIOB
uint16_t light = 0;
uint16_t light_max=0;
uint16_t light_min=0;

//GY30 初始化
uint8_t GY30_Init(void){
    My_I2c_Init(GY30_PORT,GY30_CLK,GY30_SDA);
    if(GY30_Get_Power()== 0) return 1; 
    if(GY30_Set()== 0)       return 2;
    return 0;
}
//GY30上电
uint8_t GY30_Get_Power(void){
    GY30_Start();
    GY30_SendByte(0x46);
    if(GY30_ReadACK()!=0){
        GY30_Stop(); 
        return 0;
    }
    GY30_SendByte(0x01);
    if(GY30_ReadACK()!=0){
        GY30_Stop(); 
        return 0;
    }
    GY30_Stop();
    return 1;
}

/* ==============================================================================
*   设置测量模式为连续采集 
*   模式分类	具体模式	      指令 (Hex)	分辨率	    测量时间 (典型)
*   连续测量	连续高分辨率模式	0x10	    1 lx	    120 ms
*               连续高分辨率模式2	0x11	    0.5 lx	    120 ms
*               连续低分辨率模式	0x13	    4 lx	    16 ms
*   单次测量	单次高分辨率模式	0x20	    1 lx	    120 ms
*               单次高分辨率模式2	0x21	    0.5 lx	    120 ms
*               单次低分辨率模式	0x23	    4 lx	    16 ms
*    注意：0x10 模式的测量时间是 120ms。
*    调用 GY30_GetData() 的间隔必须 >= 120ms，否则读到的是重复值。
* ============================================================================== */
uint8_t GY30_Set(void){
    GY30_Start();
    GY30_SendByte(0x46);
    if(GY30_ReadACK()!=0){
        GY30_Stop(); 
        return 0;
    }
    GY30_SendByte(0x10);
    if(GY30_ReadACK()!=0){
        GY30_Stop(); 
        return 0;
    }
    GY30_Stop();
    Delay_ms(200);
    return 1;
}   

/* ==============================================================================
*   GY30 读取数据函数
*   1.定义变量light
*   2.发送字节：设备地址0x46，写模式1-->0x47 如果是非应答状态就停止通信，退出
*   3.读取高八位数据
*   4.左移八位
*   5.读取第八位数据，形成完整数据。
*   6.停止通信
*   7.返回实际光照值light/1.2 （不直接用，原因是浮点数计算耗时长）
* ============================================================================== */
uint16_t GY30_GetData(void){
    uint16_t Light=0;
    
    GY30_Start();
    GY30_SendByte(0x47);
    if(GY30_ReadACK()!=0){
        GY30_Stop(); 
        return 0;
    }
    
    Light |=GY30_ReadByte();
    Light <<=8;
    GY30_SendACK(0);
    
    Light |=GY30_ReadByte();   
    GY30_SendACK(1);
    
    GY30_Stop();    
    Light=(uint16_t)((uint32_t)Light*5/6);
    light=Light;
    return Light;
}


//GY30 起始信号发送
void GY30_Start(void){
    My_I2c_Start(GY30_PORT,GY30_CLK,GY30_SDA);
}
//GY30 结束信号发送
void GY30_Stop(void){
    My_I2c_Stop(GY30_PORT,GY30_CLK,GY30_SDA);
}
//GY30 发送一个字节
void GY30_SendByte(uint8_t byte){
    My_I2c_SendByte(byte,GY30_PORT,GY30_CLK,GY30_SDA);
}
//GY30 读取一个字节
uint8_t GY30_ReadByte(void){
    return My_I2c_ReadByte(GY30_PORT,GY30_CLK,GY30_SDA);
} 
//GY30 发送应答位
void GY30_SendACK(uint8_t ack){
    My_I2c_SendACK(ack,GY30_PORT,GY30_CLK,GY30_SDA);
}
//GY30 读取应答位
uint8_t GY30_ReadACK(void){
    return My_I2c_ReadACK(GY30_PORT,GY30_CLK,GY30_SDA);
}  




