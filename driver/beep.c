#include "beep.h"
#include "stm32f10x.h"

extern unsigned char menu;
extern unsigned int distance;
extern unsigned int distance_high;
extern unsigned int distance_low;


void Init_timer3(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	
  /* TIM3 clock enable  PB5 TIM3CH2*/
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
	
	/* 进行TIM3部分重映射：CH2 -> PB5 */
	GPIO_PinRemapConfig(GPIO_PartialRemap_TIM3, ENABLE);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	//复位定时器
	TIM_DeInit(TIM3);
	
	/* Time base configuration */
  TIM_TimeBaseStructure.TIM_Period = 369; //370 - 1 
  TIM_TimeBaseStructure.TIM_Prescaler = 71; //72MHZ /72 1000 000 
  TIM_TimeBaseStructure.TIM_ClockDivision = 0;
  TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;

  TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
	
	//配置PWM
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
  TIM_OCInitStructure.TIM_Pulse = 0;
  TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	
	//通道2初始化
	TIM_OC2Init(TIM3, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
	
	TIM_ARRPreloadConfig(TIM3, ENABLE);
	TIM_Cmd(TIM3, ENABLE);
}

void Open_Beep(void)
{
	//TIM3 CH2 
	TIM_SetCompare2(TIM3,180); // 0-369  越高越响 
}

void Close_Beep(void)
{
	//TIM3 CH2 
	TIM_SetCompare2(TIM3,0); //0 就是不响 
}


void alarm_proc(void)
{
    // 只在距离显示模式(menu=0)下检测报警
    if(menu == 0)
    {
        // 当距离超出上限或低于下限时报警
        if(distance > distance_high || distance < distance_low)
            Open_Beep();
        else
            Close_Beep();
    }
    else
    {
        // 非距离显示模式，关闭报警
        Close_Beep();
    }
}
