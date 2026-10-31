#include "RGB.h"
#include "Delay.h"
//这里是高电平点亮=共阴极。共阳模块得反过来改这两个宏。
#define RGB_ON    Bit_SET        //开启   
#define RGB_OFF   Bit_RESET      //关闭   
#define RGB_PIN_B GPIO_Pin_12    //引脚设置RGB_PIN_B-->GPIO_Pin_12
#define RGB_PIN_G GPIO_Pin_14    //引脚设置RGB_PIN_G-->GPIO_Pin_14
#define RGB_PIN_R GPIO_Pin_13    //引脚设置RGB_PIN_R-->GPIO_Pin_13
#define RGB_GPIO_PORT      GPIOB          //引脚设置为GPIOB
#define RGB_RCC_APB2_CLK  RCC_APB2Periph_GPIOB  //时钟设置为GPIOB

//颜色设置：灭红绿蓝黄青紫白
static const uint8_t colors[RGB_COLOR_MAX][3] = {
    [noset]     = {0,0,0},
    [red]       = {1,0,0},
    [green]     = {0,1,0},
    [blue]      = {0,0,1},
    [yellow]    = {1,1,0},
    [cyan]      = {0,1,1},
    [purple]    = {1,0,1},
    [white]     = {1,1,1},
};
        
/* ==============================================================================
*   函数名：RGB 初始化
*	上电RGB初始化默认为熄灭状态
* ============================================================================== */
void RGB_Init(void)
{
        //定义GPIO初始化结构体 GPIO_InitStructure
    GPIO_InitTypeDef GPIO_InitStructure;
    
        //高速时钟 RCC APB2外设时钟控制使能
    RCC_APB2PeriphClockCmd(RGB_RCC_APB2_CLK, ENABLE);
    
        //定义需要初始化的引脚 模式设置为推挽输出模式 速度为50mhz
    GPIO_InitStructure.GPIO_Pin   = RGB_PIN_B|RGB_PIN_G|RGB_PIN_R;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        //GPIO真正初始化
    GPIO_Init(RGB_GPIO_PORT , &GPIO_InitStructure);
        //默认熄灭
    RGB_SetRGB(0,0,0);
}

/* ==============================================================================
*   函数名：RGB 自定义设置颜色
*   参数：0=灭，非0=亮。
*	通过给rgb三个值的设置控制颜色
*   颜色配置见上文数组
* ============================================================================== */
void RGB_SetRGB(uint8_t r,uint8_t g,uint8_t b){
    GPIO_WriteBit(RGB_GPIO_PORT , RGB_PIN_R, r?RGB_ON:RGB_OFF);
    GPIO_WriteBit(RGB_GPIO_PORT , RGB_PIN_G, g?RGB_ON:RGB_OFF);
    GPIO_WriteBit(RGB_GPIO_PORT , RGB_PIN_B, b?RGB_ON:RGB_OFF);

}

/* ==============================================================================
*   函数名：RGB 设置颜色
*	通过colors数组的元素控制颜色
*   颜色配置见头文件枚举enum
* ============================================================================== */
void  RGB_Show(rgb_color_t  color){
    if ((unsigned)color >= RGB_COLOR_MAX) return;
    RGB_SetRGB(colors[color][0],colors[color][1],colors[color][2]);
}
/* ==============================================================================
*   函数名：RGB 颜色切换测试函数，用于测试RGB灯能否正常显示
* ============================================================================== */
void RGB_Test(void){
    uint8_t i,flag;
    for(flag=0;flag<5;flag++){
        for(i=noset;i<RGB_COLOR_MAX;i++){
            RGB_Show((rgb_color_t)i);
            Delay_ms(1000);
        }
    }
}
