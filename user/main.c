#include "stm32f10x.h"                  // Device header
#include "led.h"
#include "delay.h"
#include "usart.h"
#include "key.h"
#include "smg.h"
#include "beep.h"
#include "timer.h"
#include "HCSR04.h"

// ========== 宏定义 ==========
// 默认阈值 (单位：厘米)
#define DEFAULT_DISTANCE_HIGH    100
#define DEFAULT_DISTANCE_LOW     10

// ========== 全局变量 ==========
// 系统参数
unsigned char menu = 0;                // 当前菜单状态（0=距离显示 1=阈值设置 2=距离上限 3=距离下限）
unsigned int distance = 0;             // 当前距离值（单位：厘米）
unsigned int distance_high = DEFAULT_DISTANCE_HIGH;  // 距离上限阈值
unsigned int distance_low = DEFAULT_DISTANCE_LOW;    // 距离下限阈值

// 系统时基
extern unsigned long int uwtick;



// ========== 任务调度器 ==========
// 任务结构体
typedef struct
{
    void (*func_task)(void);     // 任务函数指针
    unsigned long int rate_ms;   // 任务执行周期(ms)
    unsigned long int last_run;  // 上次运行时间
} task_t;

// 任务函数声明
void ultrasonic_task(void);  // 超声波采集任务
void uart_proc(void);        // 串口回显任务

// 任务列表
task_t sch_task[] = {
    {key_proc,        10,  0},   // 按键扫描 - 10ms
    {seg_proc,        20,  0},   // 数码管显示 - 20ms
    {led_proc,        100, 0},   // LED指示 - 100ms
    {ultrasonic_task, 300, 0},   // 超声波采集 - 300ms
    {alarm_proc,      100, 0},   // 报警检测 - 500ms
    {uart_proc,       500, 0}    // 串口回显 - 500ms
};

unsigned char task_num;

// 调度器初始化
void sch_init(void)
{
    task_num = sizeof(sch_task) / sizeof(task_t);
}

// 调度器运行
void sch_run(void)
{
    unsigned char i;
    for(i = 0; i < task_num; i++)
    {
        unsigned long int now_time = uwtick;
        if(now_time >= sch_task[i].rate_ms + sch_task[i].last_run)
        {
            sch_task[i].last_run = now_time;
            sch_task[i].func_task();
        }
    }
}



// ========== 任务函数实现 ==========
// 超声波采集任务
void ultrasonic_task(void)
{
    int16_t dist_mm = sonar_mm();  // 获取距离（毫米）
    distance = dist_mm / 10;       // 转换为厘米
    if(distance > 400) distance = 400;  // 超出量程限制为400cm
}

// 串口回显任务
void uart_proc(void)
{
    printf("Distance: %d cm, Menu: %d, LED1: %d, LED2: %d, Alarm: %s\r\n",
           distance, menu,
           GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_6),   // LED1引脚
           GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_7),   // LED2引脚
           (menu == 0 && (distance > distance_high || distance < distance_low)) ? "ON" : "OFF");
}

// ========== 主函数 ==========
int main(void)
{
    // 硬件初始化
    led_init();
    USART1_Init();
    Key_init();
    SMG_Init();
    HC_SR04_Init();    // 超声波模块初始化
    TIM2_Init();       // TIM2初始化（超声波计时）
    TIM4_Init();       // TIM3初始化（系统时基）
    Init_timer3();     // 蜂鸣器PWM初始化

    printf(" ========== 超声波测距系统 ==========\r\n");
    printf("         ==== 距离监测 =====\r\n");
    printf("             == YYDS ==\r\n");
    sch_init();

    // 蜂鸣器测试：响1秒，停1秒，循环
    while(1)
    {
        sch_run();
    }
}
