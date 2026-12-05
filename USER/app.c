#include "app.h"
#include "Delay.h"
#include "led.h"
#include "usart.h"
#include "OLED.h"
#include "RGB.h"
#include "MY_DMA.h"
#include "DHT11.h"
#include "GY30.h"

CommManager_t app;//定义APP_Send需要的数据结构体，保存现场数据         
uint32_t copy_cmd_time = 0;//记录接到指令时间
/* ==============================================================================
*   指令处理函数：（需要回复）
*   参数1：指令
*   1.将指令解析
*   2.如果收到回复将指令状态设置为 收到应答，通信成功
*   3.根据主指令进入Switch分支
*   4.0x00是握手指令回复
*   5.其他有定义数据进入不同分支
*   6.默认状态为收到没有定义的指令，视为错误，发送指令错误包，请求重发。
* ============================================================================== */
void Cmd_Dispatch(Cmd_t *cmd){
    // 55    01   01     00         00      00       xx         FF
    // head main Sec    Seq     data_len   data     校验和     tail   
    uint8_t  main_cmd = cmd->buf[1];//主指令
    uint8_t  Sec      = cmd->buf[2];//副指令
    uint8_t  Seq      = cmd->buf[3];//seq
    uint8_t  data_len = cmd->buf[4];//数据长度
    uint8_t *data     =&cmd->buf[5];//数据
    cmd->cs           = cmd->buf[cmd->len-2];//校验和
    copy_cmd_time     = my_system_tick;
    if(main_cmd==0xFC){
        if(app.state == COMM_WAIT_ACK){
            app.state = COMM_SUCCESS; 
        }
        return;
    }
    
    switch (main_cmd) {
    case 0x00:
        if(Sec == 0x01){
            //Send_ACK(Seq);
        }else if(Sec == 0x02){
            //Send_ACK(Seq);
        }else if(Sec == 0x03){
            //Send_ACK(Seq);
            Send_Packet_Cmd(REQ1);
        }
        break;
    case 0x01:  // LED 控制 
        if(Sec == 0x01){
            LED_Turn(GPIOC, GPIO_Pin_13);
        }else if(Sec == 0x02){
            LED_ON(GPIOC,GPIO_Pin_13);
        }else if(Sec == 0x03){
            LED_OFF(GPIOC,GPIO_Pin_13);
        }
        break;
    case 0x02:
        if(Sec == 0x00){
            RGB_Show(noset);
        }else if(Sec == 0x01){
            RGB_Show(blue);     
        }else if(Sec == 0x02){    //[noset]  = {0,0,0}灭
            RGB_Show(green);       //[blue]   = {0,0,1}蓝
        }else if(Sec == 0x03){    //[green]  = {0,1,0}绿
            RGB_Show(cyan);        //[cyan]   = {0,1,1}青
        }else if(Sec == 0x04){    //[red]    = {1,0,0}红
            RGB_Show(red);         //[purple] = {1,0,1}紫
        }else if(Sec == 0x05){    //[yellow] = {1,1,0}黄
            RGB_Show(purple);      //[white]  = {1,1,1}白
        }else if(Sec == 0x06){
            RGB_Show(yellow);
        }else if(Sec == 0x07){
            RGB_Show(white);
        }
        break;
    case 0x03:
        if(Sec == 0x00){
            
        }else if(Sec >= 0x01 && Sec <= 0x04){
            // 防御性处理：限制最大长度，并手动补 '\0'，但绝不能越界
            if (data_len > 16) data_len = 16; // OLED 一行最多显示 16 个字符
            char temp_str[17];                // 在栈上开一个临时安全区
            memcpy(temp_str, data, data_len);
            temp_str[data_len] = '\0';
            
            OLED_ShowString(Sec, 1, temp_str);
        }
        break;
    case DEV_DHT11:
        if(Sec == 0x00){
            
        }else if(Sec == GET_DHT11_TEMP){
            APP_Send_Data(DEV_DHT11,UPL_DHT11_TEMP,&DHT11_Raw_Data[2]);   
        }else if(Sec == GET_DHT11_HUMI){
            APP_Send_Data(DEV_DHT11,UPL_DHT11_HUMI,&DHT11_Raw_Data[0]);    
        }else if(Sec == GET_DHT11_DATA){
            APP_Send_Data(DEV_DHT11,UPL_DHT11_DATA,DHT11_Raw_Data); 
        }
        break;
    case 0x05:
        if(Sec == 0x00){
            
        }else if(Sec == SET_GY30_MAX){
            if(data_len >= 2){
                light_max = ((uint16_t)data[0] << 8) | data[1];
            }
        }else if(Sec == SET_GY30_MIN){      
            if(data_len >= 2){
                light_min = ((uint16_t)data[0] << 8) | data[1];
            }
        }else if(Sec == GET_GY30_DATA){
            uint8_t lux[2]; 
            lux[0]=(uint8_t)(light>>8);
            lux[1]=(uint8_t)(light&0x00FF);
            APP_Send_Data(DEV_GY30,UPL_GY30_DATA,lux); 
        }
        break;
    case 0x06:
        break;
    case 0x07://占位，等待业务填入
        break;
    case 0x08:
        break;
    case 0x09:
        break;
    case 0x0A:
        break;
    case 0x0B:
        break;
    case 0x0C:
        break;
    case 0x0D:
        break;
    case 0x10:
        break;
    default :
        Send_Cmd(0xFF,0xFF,0xFF,0,NULL);
        return;
    }
    Send_ACK(Seq);
    //下面几行仅测试使用，非测试时请注释
//    USART1_sprintf("%d\t%d\t%d\t%d\t%d\t\n",main_cmd,Sec,Seq,data_len,cmd->cs);
//    USART1_sprintf("\r\n");
//    OLED_ShowNum(3,7,cmd->cs,3);
//    OLED_ShowNum(4,7,Send_Cmd( main_cmd, Sec, Seq, data_len,data),3);
}
/* ==============================================================================
*   指令接受函数：接收指令做出反应
* ============================================================================== */
void Cmd_Poll(void){
    Cmd_Input();
    Cmd_t cmd;
    if (Cmd_Get(&cmd)) Cmd_Dispatch(&cmd);
}

/* ==============================================================================
*   设置发送指令函数：（需要回复）
*   参数1：指令  参数2：指令长度
*   1.如果指令发送状态是等待回复，直接退出
*   2.将指令存入缓存，设置结构体长度
*   3.将指令存入发送缓冲区
*   4.设置重发次数，最大次数为3，最大等待时间为50ms
*   5.使用最底层DMA直接发送指令，保证不会出错
*   6.设置当场发送时间为当前系统时间
*   7.设置指令状态为等待回复
* ============================================================================== */
uint8_t App_Send(uint8_t *cmd,uint16_t len){
    
    if(app.state==COMM_WAIT_ACK)return 0;
    
    memcpy(app.tx_buf, cmd, len);
    app.tx_len=len;
    
    memcpy((void*)txbuf, cmd, len);
    
    app.retry_count=0;
    app.max_retry=3;
    app.timeout_ms=50;
    
    
    MyDma_Work(app.tx_len);
    app.send_time=my_system_tick;
    app.state=COMM_WAIT_ACK;
    
    return 1;
}

/* ==============================================================================
*   超时重传处理函数：（需要回复）
*   1.如果指令发送状态是等待回复，检查是否超时
*   2.如果超时，判断到没到最大重发次数
*   3.没到，次数加1，重发指令，记录发送时间
*   4.如果到了最大次数，状态为发送失败
*   5.保留错误日志位
* ============================================================================== */
void re_Send(void){
    if(app.state==COMM_WAIT_ACK){
        if(my_system_tick - app.send_time >= app.timeout_ms){// 检查是否超时
            if(app.retry_count < app.max_retry){// 还没到最大重试次数，重传
                app.retry_count++;
                memcpy((void*)txbuf,app.tx_buf,app.tx_len);
                MyDma_Work(app.tx_len);
                app.send_time=my_system_tick;
                
            }else{
                app.state = COMM_FAILED;
                //保留，可升级报错日志
            }
        }
    }
}

/* ==============================================================================
*   获取当前指令状态函数：获取当前指令状态
* ============================================================================== */
CommState_t Get_State(void){
    return app.state;
}

/* ==============================================================================
*   重置当前指令状态函数：重置当前指令状态
* ============================================================================== */
void Reset_App_State(void){
    if(app.state == COMM_SUCCESS || app.state == COMM_FAILED){
        app.state = COMM_IDLE;
    }
}

/* ==============================================================================
*   预指令发送函数：发送预置指令包
* ============================================================================== */
void Send_Packet_Cmd(uint8_t *cmd){
    Send_Cmd(cmd[1],cmd[2],cmd[3],cmd[4],&cmd[5]);
}

/* ==============================================================================
*   用户层数据指令发送函数，所有数字在头文件都有定义，不会出现魔数和让用户难理解的情况
*       使用场景：发送的指令或者接收的指令带有数据时使用该函数APP_Send_Data
*                 发送|接收不带有数据的指令使用预置指令包Send_Packet_Cmd
* ============================================================================== */
void APP_Send_Data(uint8_t dev,uint8_t Sec,uint8_t *data){
    
    
    if(dev==DEV_OLED){
        uint8_t len=0;
        // 手动计算长度，最多只数 16 个字符
        while (data[len] != '\0' && len < 16) {
            len++;
        }
        uint8_t line=Sec;
        if(line>4)return;
        if(len>16)len=16;
        Send_Cmd(dev,line,0x00,len,data);
    }else if(dev==DEV_DHT11){
        switch(Sec){
            case UPL_DHT11_TEMP:
                Send_Cmd(dev,UPL_DHT11_TEMP,0x00,1,data);
                break;
            case UPL_DHT11_HUMI:
                Send_Cmd(dev,UPL_DHT11_HUMI,0x00,1,data);
                break;
            case UPL_DHT11_DATA:
                Send_Cmd(dev,UPL_DHT11_DATA,0x00,5,data);
                break;
            default :
                break;
        }
    }else if(dev==DEV_GY30){
        switch(Sec){
            case UPL_GY30_DATA:
                Send_Cmd(dev,UPL_GY30_DATA,0x00,2,data);
                break;
            default :
                break;
        }
    }
    
    return;
}

/* ==============================================================================
*   根据seq发送回复包函数：
*       参数：上位机指令的seq值
* ============================================================================== */
void Send_ACK(uint8_t seq){
    uint8_t ACK[8] ={0x55,0xFC,0x00,0x00,0x00,0x00,0x51,0xFF};          //回复指令
    ACK[3] = seq;
    ACK[6] = (ACK[0]+ACK[1]+ACK[2]+ACK[3]+ACK[4]+ACK[5])%256;
    Send_Packet_Cmd(ACK);
}


