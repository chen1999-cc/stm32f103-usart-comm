#include "MY_DMA.h"
#include "usart.h"

#define DMA_ADDR1 ((uint32_t)&USART1->DR) 
#define DMA_ADDR2 (uint32_t)rxbuf
#define DMA_ADDR3 ((uint32_t)&USART1->DR) 
#define DMA_ADDR4 (uint32_t)txbuf

static uint8_t count_size=RX_BUF_MAX;

void MyDma_Init(void){
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
    
    DMA_InitTypeDef DMA_InitStructure;
    
    DMA_InitStructure.DMA_PeripheralBaseAddr=DMA_ADDR1;
    DMA_InitStructure.DMA_PeripheralDataSize=DMA_PeripheralDataSize_Byte;
    DMA_InitStructure.DMA_PeripheralInc=DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryBaseAddr=DMA_ADDR2;
    DMA_InitStructure.DMA_MemoryDataSize=DMA_MemoryDataSize_Byte;
    DMA_InitStructure.DMA_MemoryInc=DMA_MemoryInc_Enable;
    
    DMA_InitStructure.DMA_DIR=DMA_DIR_PeripheralSRC;    //转运方向：DMA_ADDR1 --> DMA_ADDR2
    DMA_InitStructure.DMA_BufferSize=count_size;        //自动重装器次数设置：count_size
    DMA_InitStructure.DMA_Mode=DMA_Mode_Circular;       //转运模式：循环转运
    DMA_InitStructure.DMA_M2M=DMA_M2M_Disable;          //触发方式：硬件触发
    DMA_InitStructure.DMA_Priority=DMA_Priority_High;   //优先级：高
    
    DMA_Init(DMA1_Channel5,&DMA_InitStructure);         //DMA初始化：DMA1-5通道
    DMA_Cmd(DMA1_Channel5,ENABLE);                      //使能DMA1-5
    
    DMA_InitTypeDef DMA_InitStructure_t;
    DMA_InitStructure_t.DMA_PeripheralBaseAddr=DMA_ADDR3;
    DMA_InitStructure_t.DMA_PeripheralDataSize=DMA_PeripheralDataSize_Byte;
    DMA_InitStructure_t.DMA_PeripheralInc=DMA_PeripheralInc_Disable;
    DMA_InitStructure_t.DMA_MemoryBaseAddr=DMA_ADDR4;
    DMA_InitStructure_t.DMA_MemoryDataSize=DMA_MemoryDataSize_Byte;
    DMA_InitStructure_t.DMA_MemoryInc=DMA_MemoryInc_Enable;
    
    DMA_InitStructure_t.DMA_DIR=DMA_DIR_PeripheralDST;    //转运方向：DMA_ADD4 --> DMA_ADDR3
    DMA_InitStructure_t.DMA_BufferSize=count_size;        //自动重装器次数设置：等实际发送时再设置
    DMA_InitStructure_t.DMA_Mode=DMA_Mode_Normal;         //转运模式：单次转运
    DMA_InitStructure_t.DMA_M2M=DMA_M2M_Disable;          //触发方式：硬件触发
    DMA_InitStructure_t.DMA_Priority=DMA_Priority_High;   //优先级：高
    
    DMA_Init(DMA1_Channel4,&DMA_InitStructure_t);         //DMA初始化：DMA1-4通道
    DMA_Cmd(DMA1_Channel4,DISABLE);                       //失能DMA1-4
}

//单次搬运使用
void MyDma_Work(uint8_t cnt){
    DMA_Cmd(DMA1_Channel4,DISABLE);
    DMA_SetCurrDataCounter(DMA1_Channel4,cnt);
    DMA_Cmd(DMA1_Channel4,ENABLE);
    while(DMA_GetFlagStatus(DMA1_FLAG_TC4)==RESET);
    DMA_ClearFlag(DMA1_FLAG_TC4);
}
