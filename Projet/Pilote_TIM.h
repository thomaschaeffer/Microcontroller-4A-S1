#ifndef PILOTE_TIM_H
#define PILOTE_TIM_H

#include "stm32f10x.h"


void InitTIM(TIM_TypeDef* tim, uint32_t psc, uint32_t arr);
void TimerStart(TIM_TypeDef* tim);
void TimerStop(TIM_TypeDef* tim);
void activeIT(TIM_TypeDef* tim, uint8_t prio);
void SetDutyCycleTim1CH3(float rapport);
void InitTim1PWMCH3(void);
void InitTim3PWMCH2(void);
void SetDutyCycleTim3CH2(float rapport);
void SetTim1Frequence(uint32_t f); 



#endif