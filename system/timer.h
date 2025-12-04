#ifndef __TIMER_H
#define __TIMER_H
#include "stm32f10x.h"

// �궨�壺��ʱ���ڣ���1msΪ������Ƶ72MHz��
#define TIM3_PERIOD    1000 - 1  // �Զ���װֵ
#define TIM3_PRESCALER 72 - 1    // Ԥ��Ƶϵ����72MHz/72=1MHz

// TIM2�궨�壺������������ʱ��10us�жϣ�
#define TIM2_PERIOD    10 - 1    // �Զ���װֵ
#define TIM2_PRESCALER 72 - 1    // Ԥ��Ƶϵ����72MHz/72=1MHz, 1MHz/10=100kHz(10us)

// ��������
void TIM2_Init(void);            // TIM2��ʼ����10us�жϣ�������������ʱ��
void TIM4_Init(void);            // TIM3��ʼ����1ms�жϣ�
void TIM4_IRQHandler(void);      // TIM3�жϷ�����
extern uint8_t smg_buf[4] ;
// ɨ��λ��������0-3��
extern  uint8_t smg_scan_pos ;
extern unsigned long int uwtick;
#endif
