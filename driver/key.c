#include "key.h"
#include "delay.h"
#include "led.h"
extern unsigned char menu;
extern unsigned int distance_high;
extern unsigned int distance_low;

// ˫���߼���صı���
uint8_t k1_click_cnt = 0;   // Key1 �������
uint16_t k1_timer = 0;      // Key1 ��ʱ��
uint8_t k2_click_cnt = 0;   // Key2 �������
uint16_t k2_timer = 0;      // Key2 ��ʱ��

// ˫���ж�ʱ����ֵ (���������key_proc��Ƶ�ʵ���)
// ����ÿ10ms-20ms����һ�Σ�30�δ�Լ��300ms-600ms���ʺ�˫�����
#define DOUBLE_CLICK_TIME  30
unsigned int Key_Val, Key_Down, Key_Up, Key_Old;
void Key_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

uint8_t key_read(void)
{
    uint8_t temp = 0;
    
    // ע�⣺Ӳ���ǡ�����Ϊ0����Ϊ���������㷨ϰ�ߣ�����Ϊ1���������ж� == 0 ���� 1
    if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0) temp |= 0x01; // K1
    if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0) temp |= 0x02; // K2
    if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0) temp |= 0x04; // K3
    if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0) temp |= 0x08; // K4
    
    return temp;
}

void key_proc(void)
{
    Key_Val  = key_read();                 // ��ȡ��ǰӲ��״̬
    Key_Down = Key_Val & (Key_Val ^ Key_Old);  // ��ⰴ��˲�� (�½���)
    Key_Up   = ~Key_Val & (Key_Val ^ Key_Old); // ���̧��˲�� (������)
    Key_Old  = Key_Val;                    // ���¾�״̬

    if (Key_Down) // ����������������
    {
        switch (Key_Down)
        {
            // ---------------- KEY 1 (PB12): ����ģʽ�л� ----------------
            case 0x01:
                k1_click_cnt++; // ��¼�������
                k1_timer = 0;   // ���ü�ʱ��

                if (k1_click_cnt == 2) // ������˫����
                {
                    // ˫���߼����л��Ž��޸� (Menu 2 <-> 3)
                    if(menu == 2) menu = 3;
                    else if(menu == 3) menu = 2;
                    else menu = 2; // ����������ֱ�ӽ����޸�ģʽ

                    k1_click_cnt = 0; // ����������������
                }
                break;

            // ---------------- KEY 2 (PB13): ����KEY1���� ----------------
            case 0x02:
                // ����Ϊ�뵱ǰ����������������Ҳ�����ð�������KEY1
                break;

            // ---------------- KEY 3 (PB14): ��ֵ���� (+) ----------------
            case 0x04:
                // ֻ��������ģʽ�²���Ч
                if (menu == 2 && distance_high < 400) distance_high++;
                else if (menu == 3 && distance_low < 400) distance_low++;
                break;

            // ---------------- KEY 4 (PB15): ��ֵ���� (-) ----------------
            case 0x08:
                // ֻ��������ģʽ�²���Ч
                if (menu == 2 && distance_high > 0) distance_high--;
                else if (menu == 3 && distance_low > 0) distance_low--;
                break;
        }
    }

    // ============================================================
    // 3. ��ʱ���� (���������߼�)
    // ============================================================
    
    // --- ���� Key1 �ĵ��� (��ʱδ�����ڶ��ε��) ---
    if (k1_click_cnt == 1)
    {
        k1_timer++;
        if (k1_timer > DOUBLE_CLICK_TIME) // ��ʱ�ˣ�˵���ǵ���
        {
            // �����߼����л����볢ʾ/���޸�ģʽ (Menu 0 <-> 2)
            if(menu == 0) menu = 2;        // ���볢ʾ���뵽����޸�ģʽ������ʾ����
            else menu = 0;                 // ����޸�ģʽ��������볢ʾ

            k1_click_cnt = 0; // ״̬����
            k1_timer = 0;
        }
    }

    // --- Key2����ʱ���� ---
    if (k2_click_cnt == 1)
    {
        k2_timer++;
        if (k2_timer > DOUBLE_CLICK_TIME)
        {
            k2_click_cnt = 0;
            k2_timer = 0;
        }
    }
}