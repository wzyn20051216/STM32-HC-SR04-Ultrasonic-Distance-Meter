#include "timer.h"
#include "smg.h"
#include "stm32f10x.h"                  // Device header

unsigned long int uwtick = 0;
// È«¾Ö±äÁ¿£º¶¨Ê±¼ÆÊı£¨¿ÉÓÃÓÚÑÓÊ±/ÈÎÎñ´¥·¢£©
volatile uint32_t tim3_count = 0;
// È«¾ÖÏÔÊ¾»º³åÇø£ºsmg_display_buf[0]=×î×óÎ»£¬[3]=×îÓÒÎ»
uint8_t smg_buf[4] = {10, 10, 10, 10};
// É¨ÃèÎ»ÖÃË÷Òı£¨0-3£©
static uint8_t smg_scan_pos = 0;
// TIM3³õÊ¼»¯£¨1msÖĞ¶Ï£¬72MHzÖ÷Æµ£©
void TIM4_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 1. Ê¹ÄÜTIM4Ê±ÖÓ£¨TIM4ÊôÓÚAPB1ÍâÉè£©
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

    // 2. ÅäÖÃTIM4Ê±»ù²ÎÊı£¨¹Ì»¯1msÖĞ¶Ï£º72MHz/(71+1)/(999+1)=1kHz ¡ú 1ms£©
    TIM_TimeBaseStructure.TIM_Period = 999;                  // ×Ô¶¯ÖØ×°Öµ£¨Ìæ´úÔ­TIM3_PERIOD£©
    TIM_TimeBaseStructure.TIM_Prescaler = 71;                // Ô¤·ÖÆµÏµÊı£¨Ìæ´úÔ­TIM3_PRESCALER£©
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;             // Ê±ÖÓ·ÖÆµ
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; // ÏòÉÏ¼ÆÊı
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);

    // 3. ÅäÖÃTIM4ÖĞ¶ÏÓÅÏÈ¼¶£¨ºÍÔ­TIM3Ò»ÖÂ£©
    NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;          // TIM4ÖĞ¶ÏÍ¨µÀ
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; // ÇÀÕ¼ÓÅÏÈ¼¶1
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;        // ×ÓÓÅÏÈ¼¶0
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    TIM_ClearFlag(TIM4, TIM_FLAG_Update); // Çå³ıTIM4¸üĞÂ±êÖ¾

    // 4. ¿ªÆôTIM4¸üĞÂÖĞ¶Ï + Æô¶¯¶¨Ê±Æ÷
    TIM_ITConfig(TIM4, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM4, ENABLE);
}

// TIM4ÖĞ¶Ï·şÎñº¯Êı£¨Âß¼­ºÍÔ­TIM3ÍêÈ«Ò»ÖÂ£¬½öÌæ»»¶¨Ê±Æ÷ºÅ£©
void TIM4_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET)
    {
        uwtick++;      // ÏµÍ³Ê±»ùµİÔö
        SMG_Display_Single(smg_scan_pos, smg_buf[smg_scan_pos], 0);
        
        // ÇĞ»»µ½ÏÂÒ»¸öÊıÂë¹ÜÉ¨ÃèÎ»£¨Ñ­»·0-3£©
        smg_scan_pos = (smg_scan_pos + 1) % 4;
        
        TIM_ClearITPendingBit(TIM4, TIM_IT_Update); // Çå³ıTIM4ÖĞ¶Ï±êÖ¾
    }
}
// TIM2åˆå§‹åŒ–ï¼ˆ10usä¸­æ–­ï¼Œ72MHzåˆ†é¢‘ï¼‰
void TIM2_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 1. ä½¿èƒ½TIM2æ—¶é’Ÿ
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    // 2. é…ç½®TIM2æ—¶åŸºå•å…ƒ
    TIM_TimeBaseStructure.TIM_Period = TIM2_PERIOD;          // è‡ªåŠ¨é‡è£…å€¼
    TIM_TimeBaseStructure.TIM_Prescaler = TIM2_PRESCALER;    // é¢„åˆ†é¢‘ç³»æ•°
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;             // æ—¶é’Ÿåˆ†é¢‘
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; // å‘ä¸Šè®¡æ•°
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);

    // 3. é…ç½®ä¸­æ–­ä¼˜å…ˆçº§
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; // æŠ¢å ä¼˜å…ˆçº§0ï¼ˆæœ€é«˜ï¼‰
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;        // å“åº”ä¼˜å…ˆçº§0
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);

    // 4. å…è®¸æ›´æ–°ä¸­æ–­ + å¯åŠ¨å®šæ—¶å™¨
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM2, ENABLE);
}
