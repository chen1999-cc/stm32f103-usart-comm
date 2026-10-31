#include "buzzer.h"
#include "Delay.h"

#define Buzzer_RCC_APB2_CLK  RCC_APB2Periph_GPIOB//设置时钟为GPIOB
#define Buzzer_PIN           GPIO_Pin_15         //设置引脚为GPIO_Pin_15
#define Buzzer_GPIO_PORT     GPIOB               //设置引脚为GPIOB

#define Buzzer_ON            Bit_RESET           //设置Bit_RESET低电平开启为Buzzer_ON
#define Buzzer_OFF           Bit_SET             //设置Bit_SET关闭为Buzzer_OFF

/* ==============================================================================
*  函数名：Buzzer 初始化
*	使用的是5V有源蜂鸣器（低电平触发）
* ============================================================================== */
void Buzzer_Init(void){
        //定义GPIO初始化结构体 GPIO_InitStructure
    GPIO_InitTypeDef GPIO_InitStructure;
    
        //高速时钟 RCC APB2外设时钟控制使能
    RCC_APB2PeriphClockCmd(Buzzer_RCC_APB2_CLK, ENABLE);
    
        //定义需要初始化的引脚 模式设置为推挽输出模式 速度为50mhz
    GPIO_InitStructure.GPIO_Pin   = Buzzer_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        //GPIO真正初始化
    GPIO_Init(Buzzer_GPIO_PORT , &GPIO_InitStructure);
        //默认关闭
    GPIO_WriteBit(Buzzer_GPIO_PORT,Buzzer_PIN,Buzzer_OFF);
}
/* ==============================================================================
*  函数名：Buzzer 开启
* ============================================================================== */
void Buzzer_On(void){
    GPIO_WriteBit(Buzzer_GPIO_PORT,Buzzer_PIN,Buzzer_ON);
}
/* ==============================================================================
*  函数名：Buzzer 关闭
* ============================================================================== */
void Buzzer_Off(void){
    GPIO_WriteBit(Buzzer_GPIO_PORT,Buzzer_PIN,Buzzer_OFF);
}
/* ==============================================================================
*  函数名：Buzzer 开启（一定时长）
* ============================================================================== */
void Buzzer_On_ms(uint16_t t){
    Buzzer_On();
    Delay_ms(t);
    Buzzer_Off();
}
/* ==============================================================================
*  函数名：有源蜂鸣器测试函数（仅调试用，勿放进正式 main）
*  依次演示：单响 / 短鸣 / 长鸣 / 断续报警
* ============================================================================== */
void Buzzer_Test(void)
{
    uint8_t i;
    //单响一声，确认能出声、极性对不对
    Buzzer_On();
    Delay_ms(500);
    Buzzer_Off();
    Delay_ms(500);
    //短鸣三下（滴-滴-滴），像按键提示音
    for (i = 0; i < 3; i++) {
        Buzzer_On();
        Delay_ms(300);
        Buzzer_Off();
        Delay_ms(300);
    }
    //长鸣一下，确认持续发声不断音
    Buzzer_On();
    Delay_ms(1000);
    Buzzer_Off();
    Delay_ms(500);
    //断续报警（快节奏），模拟告警音
    for (i = 0; i < 5; i++) {
        Buzzer_On();
        Delay_ms(100);
        Buzzer_Off();
        Delay_ms(100);
    }

    Buzzer_Off(); //收尾确保熄灭，别停在响的状态
}
