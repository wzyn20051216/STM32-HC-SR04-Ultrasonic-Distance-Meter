#include "led.h"

// 从main.c引入的全局参数
extern unsigned char menu;

// LED初始化
void led_init()
{
    // 定义结构体
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 1. 使能时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    // 2. 配置引脚 - 推挽输出
    GPIO_InitStructure.GPIO_Pin = LED0_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_GROUP1, &GPIO_InitStructure);
    
    GPIO_InitStructure.GPIO_Pin = LED1_PIN | LED2_PIN;
    GPIO_Init(LED_GROUP2, &GPIO_InitStructure);
    
    // 3. 默认熄灭
    LED0(0);
    LED1(0);
    LED2(0);
}

// LED处理函数 - 根据菜单状态指示当前模式
void led_proc(void)
{
    // LED1表示距离显示模式，LED2表示阈值设置模式
    if(menu == 0)  // 距离显示模式
    {
        LED1(1);  // 距离模式LED1亮
        LED2(0);  // LED2灭
    }
    else if(menu == 2 || menu == 3)  // 阈值设置模式（上限/下限）
    {
        LED1(0);  // LED1灭
        LED2(1);  // 阈值模式LED2亮
    }
}
