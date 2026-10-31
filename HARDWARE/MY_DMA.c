#include "MY_DMA.h"
#include "usart.h"

#define DMA_ADDR1 ((uint32_t)&USART1->DR) 
#define DMA_ADDR2 (uint32_t)rxbuf
static uint8_t count_size=200;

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
    
    DMA_Init(DMA1_Channel5,&DMA_InitStructure);         //DMA初始化：DMA1通道
    
    DMA_Cmd(DMA1_Channel5,ENABLE);                     //使能DMA
}

//单次搬运使用
//void MyDma_Work(void){
//    DMA_Cmd(DMA1_Channel5,DISABLE);
//    DMA_SetCurrDataCounter(DMA1_Channel5,count_size);
//    DMA_Cmd(DMA1_Channel5,ENABLE);
//    while(DMA_GetFlagStatus(DMA1_FLAG_TC5)==RESET);
//    DMA_ClearFlag(DMA1_FLAG_TC5);
//}
