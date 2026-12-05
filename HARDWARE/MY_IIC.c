#include "stm32f10x.h"
#include "MY_IIC.h"
#include "Delay.h"

/* ==============================================================================
*  函数名：IIC 初始化
*	因为本文件计划被不同外设引用，所以所有的函数都加了参数来指定引脚
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：CLK_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
*   参数3：SDA_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================== */
void My_I2c_Init(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin){
    //高速时钟 RCC APB2外设时钟控制使能
    if(GPIOx==GPIOA){
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    }else if(GPIOx==GPIOB){
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    }else if(GPIOx==GPIOC){
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    }else if(GPIOx==GPIOD){
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
    }else if(GPIOx==GPIOE){
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
    }
    //定义GPIO初始化结构体 GPIO_InitStructure
    GPIO_InitTypeDef GPIO_InitStructure;
        //定义需要初始化的引脚 模式设置为推挽输出模式 速度为50mhz
    GPIO_InitStructure.GPIO_Pin   = CLK_Pin | SDA_Pin; 
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        //GPIO真正初始化
    GPIO_Init(GPIOx, &GPIO_InitStructure);
        //默认拉高电平-->总线空闲状态
    GPIO_SetBits(GPIOx,CLK_Pin | SDA_Pin);
}

/* ==============================================================================
*  函数名：IIC 起始信号发送
*	时序：SCL/SDA都先拉高保证初始状态，然后发送起始信号
*   起始信号：先拉低SDA，再拉低SCL
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：CLK_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
*   参数3：SDA_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================== */
void My_I2c_Start(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin){
        //确保总线在空闲状态
    GPIO_SetBits(GPIOx,SDA_Pin);
    Delay_us(10);
    GPIO_SetBits(GPIOx,CLK_Pin);
    Delay_us(10);
        //先拉低数据线
    GPIO_ResetBits(GPIOx,SDA_Pin);
    Delay_us(10);
        //在拉低时钟线
    GPIO_ResetBits(GPIOx,CLK_Pin);
    Delay_us(10);   
}

/* ==============================================================================
*  函数名：IIC 结束信号发送
*	时序：SCL/SDA都先拉低保证初始状态，然后发送结束信号
*   结束信号：先释放SCL，再释放SDA
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：CLK_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
*   参数3：SDA_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================== */
void My_I2c_Stop(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin){
    //先拉低数据线保证SDA/SCL都是低电平
    GPIO_ResetBits(GPIOx,SDA_Pin);
    Delay_us(10);
    //再先释放SCL
    GPIO_SetBits(GPIOx,CLK_Pin);
    Delay_us(10);
    //再释放SDA形成终止信号
    GPIO_SetBits(GPIOx,SDA_Pin);
    Delay_us(10);
}

/* ==============================================================================
*  函数名：IIC 发送一个字节
*	时序：写字节->释放SCL->拉低SCL 循环8次
*   
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：CLK_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
*   参数3：SDA_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================= */
void My_I2c_SendByte(uint8_t byte,GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin){
    uint8_t i;
    for(i=0;i<8;i++){
        //最高位
        GPIO_WriteBit(GPIOx,SDA_Pin,(BitAction)(byte & (0x80>>i)));
        Delay_us(10);
        //释放SCL
        GPIO_SetBits(GPIOx,CLK_Pin);
        Delay_us(10);
        //再拉低时钟线
        GPIO_ResetBits(GPIOx,CLK_Pin);
        Delay_us(10);
    }
}

/* ==============================================================================
*  函数名：IIC 读取一个字节
*	先释放SDA->SCL准备读取
*   再定义一个byte存字节数据一个bit存位数据，然后读取。
*   时序：释放SDA->（释放SCL->读取bit->拉低SCL） 循环8次
*   返回值：从机发送的字节
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：CLK_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
*   参数3：SDA_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================= */
uint8_t My_I2c_ReadByte(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin){
    //释放SDA->SCL准备读取
    GPIO_SetBits(GPIOx,SDA_Pin);
    Delay_us(10);
    
    uint8_t byte=0x00;
    uint8_t bit;
    uint8_t i;
    for(i=0;i<8;i++){        
        //释放SCL
        GPIO_SetBits(GPIOx,CLK_Pin);
        Delay_us(10);
        //读bit数据
        bit=GPIO_ReadInputDataBit(GPIOx,SDA_Pin);
        Delay_us(10);
        //组字节
        if(bit)byte=byte | (0x80>>i);
        //再拉低时钟线
        GPIO_ResetBits(GPIOx,CLK_Pin);
        Delay_us(10);
    }
    return byte;
}

/* ==============================================================================
*  函数名：IIC 发送应答位
*	先定义一个ACK来描述应答状态，然后发送。
*   时序：写bit->释放SCL->拉低SCL 
*   参数1：ack        0表示应答，1表示非应答
*	参数2：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数3：CLK_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
*   参数4：SDA_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================= */
void My_I2c_SendACK(uint8_t ack,GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin){
    //ACK
    GPIO_WriteBit(GPIOx,SDA_Pin,(BitAction)ack);
    Delay_us(10);
    //释放SCL
    GPIO_SetBits(GPIOx,CLK_Pin);
    Delay_us(10);
    //再拉低时钟线
    GPIO_ResetBits(GPIOx,CLK_Pin);
    Delay_us(10);    
}
/* ==============================================================================
*  函数名：IIC 读取应答位
*	先释放SDA->SCL准备读取
*   再定义一个ACK来描述应答状态，然后读取。
*   时序：释放SDA->释放SCL->读取bit->拉低SCL
*   返回值：从机应答位
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：CLK_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
*   参数3：SDA_Pin    可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================= */
uint8_t My_I2c_ReadACK(GPIO_TypeDef* GPIOx,uint16_t CLK_Pin,uint16_t SDA_Pin){
    //释放SDA->SCL准备读取
    GPIO_SetBits(GPIOx,SDA_Pin);
    Delay_us(10);
    GPIO_SetBits(GPIOx,CLK_Pin);
    Delay_us(10);
    //读取应答位 
    uint8_t ack;
    ack=GPIO_ReadInputDataBit(GPIOx,SDA_Pin);
    Delay_us(10);
    //再拉低时钟线
    GPIO_ResetBits(GPIOx,CLK_Pin);
    Delay_us(10);  
        
    return ack;
}

