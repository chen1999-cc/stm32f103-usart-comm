#include "task.h"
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
#include "app.h"
#include "device.h"
#include "GY30.h"

//任务计时
uint32_t dht11_time= 0;
uint32_t gy30_time = 0;
uint8_t  gy30_cnt  = 0;

uint8_t  dht11_state = 0; // 0: 空闲，1: 已拉低，等待 20ms 结束

void Background_Task(void){
    
    if(my_system_tick-copy_cmd_time<30){//阻断后台任务
        return;
    }
    //gy30
    if(my_system_tick-gy30_time >= 500){// 每500毫秒读取一次光照值
        light=GY30_GetData();
        OLED_ShowString(2,1," lux:");
        OLED_ShowNum(2,7,light,3);
        gy30_time = my_system_tick;
        
        if(++gy30_cnt>=3){// 每1.5秒上传一次光照值
            gy30_cnt=0;
            uint8_t lux[2] = { light >> 8, light & 0xFF };
            APP_Send_Data(DEV_GY30,UPL_GY30_DATA,lux);
        }
        
    }
    
    
    
    //dht11
    if (dht11_state == 0) {
        if (my_system_tick - dht11_time >= 1500) {// 每1.5秒启动一次读取
            dht11_time = my_system_tick;
            if (DHT11_Start_Async()) {
                dht11_state = 1; // 进入等待释放状态
            }
        }
    }else if(dht11_state == 1) {
        if (my_system_tick - dht11_time >= 20) {// 拉低 20ms 的时间到了吗？
            
            DHT11_Read_Data_Sync();// 时间到，立刻执行微秒级读取（耗时约 4ms）
            
            APP_Send_Data(DEV_DHT11,UPL_DHT11_DATA,DHT11_Raw_Data);// 上传数据
            
            dht11_state = 0; // 读取完毕，回到空闲
            OLED_ShowNum(1,8,temp,2);
            OLED_ShowNum(3,8,humi,2);
        }
    }
    
}
