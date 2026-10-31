#include "led.h"

/* ==============================================================================
*  函数名：LED 初始化
*	因为测试时使用PC13，STM32片上LED只能低电平点亮，所以函数默认低电平
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：GPIO_Pin   可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================== */
void LED_Init(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin)
{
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
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        //GPIO真正初始化
    GPIO_Init(GPIOx, &GPIO_InitStructure);
        //默认熄灭
    GPIO_SetBits(GPIOx, GPIO_Pin);
}

/* ==============================================================================
*  函数名：LED 点亮（给低电平）
*	因为测试时使用PC13，STM32片上LED只能低电平点亮，所以函数默认低电平
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：GPIO_Pin   可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================== */
void LED_ON(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin){
    GPIO_WriteBit(GPIOx,GPIO_Pin,Bit_RESET);
}
/* ==============================================================================
*  函数名：LED 熄灭（给高电平）
*	因为测试时使用PC13，STM32片上LED只能低电平点亮，所以函数默认低电平
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：GPIO_Pin   可选项：GPIO_Pin_0~GPIO_Pin_15
* ============================================================================== */
void LED_OFF(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin){
    GPIO_WriteBit(GPIOx,GPIO_Pin,Bit_SET);
}
/* ==============================================================================
*  函数名：LED 引脚电平翻转
*	参数1：GPIO_X     可选项：GPIO_A GPIO_B GPIO_C 
*	参数2：GPIO_Pin   可选项：GPIO_Pin_0~GPIO_Pin_15
*   功能：配合按键检测函数测试使用；每按一下就翻转电平
*         如果读取引脚数据寄存器为0，引脚便置1输出高电平。否则输出低电平。
* ============================================================================== */
void LED_Turn(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin){
    if(GPIO_ReadOutputDataBit(GPIOx,GPIO_Pin)==0){
        GPIO_WriteBit(GPIOx,GPIO_Pin,Bit_SET);
    }else{
        GPIO_WriteBit(GPIOx,GPIO_Pin,Bit_RESET);
    }
    
}
/* ============================================================
*  LED 对外控制接口（供 esp8266.c 调用）
* ============================================================ */
void LED_On(void)
{
GPIO_ResetBits(GPIOC, GPIO_Pin_13);      /* 低电平点亮 */
}

void LED_Off(void)
{
GPIO_SetBits(GPIOC, GPIO_Pin_13);        /* 高电平熄灭 */
}
/*
RCC AHB 外设时钟控制 ——      void RCC_AHBPeriphclockcmd (uint32_t RCC_AHBPeriph, Functionalstate NewState);
APB2 外设时钟外设时钟控制 ——      void RCC_APB2Periphclockcmd(uint32_t RCC_APB2Periph, Functionalstate NewState);
APB1 外设时钟外设时钟控制 ——      void RCC_APB1Periphclockcmd (uint32_t RCC_APB1Periph,Functionalstate NewState);
复位GPIO外设 ——       void GPIO_DeInit(GPIO_TypeDef* GPIOx);
GPIO初始化函数——     void  GPIO_Init  (GPIO_TypeDef* GPIOx，GPIO_InitTypeDef* GPIO_InitStruct);
读取IO输入管脚的值——uint8_t  GPIO_ReadInputDataBit  (GPIO_TypeDef* GPIOx , uint16_t GPIO_Pin);
读取一个IO分组输入的所有数据——uint16_t  GPIO_ReadInputData (GPIO_TypeDef* GPIOx );
读取IO输出管脚的值——uint8_t  GPIO_ReadOutputDataBit  (GPIO_TypeDef* GPIOx , uint16_t GPIO_Pin);
读取一个IO分组输出的所有数据——uint16_t  GPIO_ReadOutputData (GPIO_TypeDef* GPIOx );
对io管脚进行置位（输出高电平）——void  GPIO_SetBits(GPIO_TypeDef* GPIOx，uint16_t  GPIO_Pin);
对io管脚进行复位（输出低电平）——void  GPIO_ResetBits(GPIO_TypeDef* GPIOx，uint16_t  GPIO_Pin);
对某一位进行写入操作——void  GPIO_WriteBit(GPIO_TypeDef* GPIOx，uint16_t  GPIO_Pin，BitActionBitVal);
对GPIO端口进行写入操作——void  GPIO_Write(GPIO_TypeDef* GPIOx，uint16_t  PortVal);
翻转指定的GPIO口电平——void  GPIO_ToggleBits(GPIO_TypeDef* GPIOx，uint16_t  GPIO_Pin);
如果当前io是高电平，则变为低电平。如果当前io是低电平，则变为高电平。
锁定gpio配置——void GPIO_PinLockConfig(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);//防止意外更改
引脚重映射——void GPIO_PinRemapConfig(uint32_t GPIO_Remap, FunctionalState NewState);//参数1映射方式参数2新的状态
以太网相关——void GPIO_ETH_MediaInterfaceConfig(uint32_t GPIO_ETH_MediaInterface);
*/
