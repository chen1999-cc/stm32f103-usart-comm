#include "DHT11.h"

#define DHT11_RCC_APB2_CLK RCC_APB2Periph_GPIOA  //DHT11 APB2外设时钟
#define DHT11_GPIO_PORT    GPIOA                 //DHT11 GPIOx
#define DHT11_GPIO_PIN     GPIO_Pin_8            //DHT11 GPIO_Pin_X
#define DHT11_Mode_OUT_PP  GPIO_Mode_Out_PP      //DHT11 总线推挽输出
#define DHT11_Mode_IPU     GPIO_Mode_IPU         //DHT11 总线上拉输入
#define TIMEOUT_MAX        150                   //DHT11 总线超时时间

uint8_t DHT11_Raw_Data[5];  //DHT11 生数据，0湿度整，1湿度小，2温度整，3温度小
float humi=0;               //DHT11 湿度
float temp=0;               //DHT11 温度
static uint8_t dht11_is_reading = 0; // 状态标志：是否正在读取,服务于后台函数，dht11驱动改为状态机模式

/* ==============================================================================
*   DHT11初始化函数
* ============================================================================== */
void DHT11_Init(void){
    //高速时钟 RCC APB2外设时钟控制使能
    RCC_APB2PeriphClockCmd(DHT11_RCC_APB2_CLK, ENABLE);
    
    //定义GPIO初始化结构体 GPIO_InitStructure
    GPIO_InitTypeDef GPIO_InitStructure;
    //定义需要初始化的引脚 模式设置为推挽输出模式 速度为50mhz
    GPIO_InitStructure.GPIO_Pin   = DHT11_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    //GPIO真正初始化
    GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);
    //默认拉高总线
    GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
}

/* ==============================================================================
*   DHT11总线模式切换函数：
*   参数：DHT11_Mode_OUT_PP || DHT11_Mode_IPU
* ============================================================================== */
static void DHT11_Set_GPIO_Mode(GPIOMode_TypeDef mode){
    //定义GPIO初始化结构体 GPIO_InitStructure
    GPIO_InitTypeDef GPIO_InitStructure;
    //定义需要初始化的引脚 模式设置为mode 速度为50mhz
    GPIO_InitStructure.GPIO_Pin   = DHT11_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = mode;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    //GPIO真正初始化
    GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);
}

/* ==============================================================================
*   DHT11发送起始信号函数：
*   1.定义超时时间变量time_out，重置总线后拉低总线20毫秒
*   2.恢复高电平，延时20微秒
*   3.将GPIO模式改为上拉输入模式
*   4.等待总线被拉低，超时时间TIMEOUT_MAX微秒
*   5.总线拉低后等待被拉高，超时时间TIMEOUT_MAX微秒
*   6.总线拉高后等待拉高结束，超时时间TIMEOUT_MAX微秒
* ============================================================================== */
uint8_t DHT11_Start(void){
    //1
    uint16_t time_out;
    DHT11_Set_GPIO_Mode(DHT11_Mode_OUT_PP);
    
    GPIO_ResetBits(DHT11_GPIO_PORT,DHT11_GPIO_PIN);
    Delay_ms(20);
    //2
    GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
    Delay_us(20);
    //3
    DHT11_Set_GPIO_Mode(DHT11_Mode_IPU);
    //4
    time_out=0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT,DHT11_GPIO_PIN)==Bit_SET){
        time_out++;
        if(time_out>TIMEOUT_MAX){
            return 0;
        }
        Delay_us(1);
    }
    //5
    time_out=0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT,DHT11_GPIO_PIN)==Bit_RESET){
        time_out++;
        if(time_out>TIMEOUT_MAX){
            return 0;
        }
        Delay_us(1);
    }
    //6
    time_out=0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT,DHT11_GPIO_PIN)==Bit_SET){
        time_out++;
        if(time_out>TIMEOUT_MAX){
            return 0;
        }
        Delay_us(1);
    }
    
    return 1;
}

/* ==============================================================================
*   DHT11读bit函数：总线高电平持续28微秒为0，持续70微秒为1
*   1.定义超时时间变量time_out，总线数据bit
*   2.等待数据开始传输
*   3.等待35微秒，读取总线电平，赋值bit
*   4.等待总线从拉高放手（如果数据为1）
*   5.返回bit
* ============================================================================== */
uint8_t DHT11_Read_Bit(void){
    //1
    uint8_t time_out=0;
    uint8_t bit=0;
    //2
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT,DHT11_GPIO_PIN)==Bit_RESET){
        time_out++;
        if(time_out>TIMEOUT_MAX){
            return 0;
        }
        Delay_us(1);
    }
    //3
    Delay_us(35);
    
    bit=(GPIO_ReadInputDataBit(DHT11_GPIO_PORT,DHT11_GPIO_PIN)==Bit_SET)?1:0;
    //4
    time_out=0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT,DHT11_GPIO_PIN)==Bit_SET){
        time_out++;
        if(time_out>TIMEOUT_MAX){
            return 0;
        }
        Delay_us(1);
    }
    //5
    return bit;
}

/* ==============================================================================
*   DHT11读取字节函数：
*   1.定义变量
*   2.循环接收字节每一位bit，每次取之前都让byte左移一位，然后和bit按位或
*   3.返回byte
* ============================================================================== */
uint8_t DHT11_Read_Byte(void){
    uint8_t i;
    uint8_t byte=0x00;
    
    for(i=0;i<8;i++){
        byte=byte<<1|DHT11_Read_Bit();
    }
    return byte;
}
/* ==============================================================================
*   DHT11读取温湿度数据函数：总线高电平持续28微秒为0，持续70微秒为1
*   1.定义变量
*   2.如果总线没有正常发送起始信号就把温湿度设为负数退出；
*   3.循环接收数据
*   4.比较实际校验和和总线记录校验和。不同则把温湿度设为负数退出；
*   5.相同就把结果组合成浮点数赋给温湿度变量。
*   tips:实际上DHT11的小数部分都是0，可以直接把数组0号2号元素赋给变量，但我这个DHT11，温度居然可以显示小数。
* ============================================================================== */
uint8_t DHT11_Read_Data(void){
    //1
    uint8_t i;
    uint8_t sc;
    //2
    if(DHT11_Start()!=1){
        humi = -1.0f; 
        temp = -1.0f;
        return 0;
    }
    //3
    for(i=0;i<5;i++){
        DHT11_Raw_Data[i]=DHT11_Read_Byte();
    }
    //4
    sc=(DHT11_Raw_Data[0]+DHT11_Raw_Data[1]+DHT11_Raw_Data[2]+DHT11_Raw_Data[3])%256;
    if(DHT11_Raw_Data[4]!=sc){
        humi = -1.0f;
        temp = -1.0f;
        return 0;
    }
    //5
    humi = DHT11_Raw_Data[0] + DHT11_Raw_Data[1] * 0.1f;  // %RH
    temp = DHT11_Raw_Data[2] + DHT11_Raw_Data[3] * 0.1f;  // ℃
    
    return 1;
}


/* ==============================================================================
*   DHT11发送起始信号函数（非阻塞状态机模式）：
*   1.本函数服务于task的后台任务，只负责拉低总线，起始信号的后半部分在别的函数
*   2.return 1 = 启动成功，0 = 正在忙
*   3.如果总线已经被拉低：退出
*   4.拉低总线
*   5.标志位置1
*   6.退出
* ============================================================================== */
uint8_t DHT11_Start_Async(void) {
    if (dht11_is_reading) return 0; // 防止重入
    
    DHT11_Set_GPIO_Mode(DHT11_Mode_OUT_PP);
    GPIO_ResetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN); // 拉低总线
    dht11_is_reading = 1;
    return 1;
}

/* ==============================================================================
*   DHT11读取数据函数（非阻塞状态机模式）：
*   1.本函数服务于task的后台任务，微秒级读取数据（必须在 Start_Async 之后 20ms 左右调用）
*       注意：这个函数内部会有约 4ms 的微秒级死等，切勿在中断里调用！
*   2.接上起始信号后半部分，如果总线没有正常发送起始信号就把温湿度设为负数退出；goto err
*   3.循环接收数据
*   4.比较实际校验和和总线记录校验和。不同则把温湿度设为负数退出；goto err;
*   5.相同就把结果组合成浮点数赋给温湿度变量。
*   tips:实际上DHT11的小数部分都是0，可以直接把数组0号2号元素赋给变量，但我这个DHT11，温度居然可以显示小数。
* ============================================================================== */
uint8_t DHT11_Read_Data_Sync(void) {
    uint16_t time_out;
    uint8_t i, sc;

    // 1. 释放总线，拉高
    GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
    Delay_us(20); 
    DHT11_Set_GPIO_Mode(DHT11_Mode_IPU); // 切换为输入

    // 2. 等待 DHT11 响应（约 83us）
    time_out = 0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == Bit_SET) {
        if(++time_out > TIMEOUT_MAX) goto err;
        Delay_us(1);
    }
    time_out = 0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == Bit_RESET) {
        if(++time_out > TIMEOUT_MAX) goto err;
        Delay_us(1);
    }
    time_out = 0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == Bit_SET) {
        if(++time_out > TIMEOUT_MAX) goto err;
        Delay_us(1);
    }

    // 3. 循环读取 40 个 bit（约 3.2ms）
    for(i = 0; i < 5; i++) {
        DHT11_Raw_Data[i] = DHT11_Read_Byte();
    }

    // 4. 校验
    sc = (DHT11_Raw_Data[0] + DHT11_Raw_Data[1] + DHT11_Raw_Data[2] + DHT11_Raw_Data[3]) % 256;
    if(DHT11_Raw_Data[4] != sc) goto err;

    // 5. 计算温湿度
    humi = DHT11_Raw_Data[0] + DHT11_Raw_Data[1] * 0.1f;
    temp = DHT11_Raw_Data[2] + DHT11_Raw_Data[3] * 0.1f;
    
    dht11_is_reading = 0; // 释放状态
    return 1;

err:
    humi = -1.0f;
    temp = -1.0f;
    dht11_is_reading = 0;
    return 0;
}
