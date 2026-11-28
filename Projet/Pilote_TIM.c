#include "Pilote_TIM.h"
#include <stdio.h>

void InitTIM(TIM_TypeDef* tim, uint32_t psc, uint32_t arr) {
	/*	
	switch(tim) {
			case TIM2:
				RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
				break;
			case TIM3:
				RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
				break;
			case TIM4:
				RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
				break;
		}
*/
	
	if (tim == TIM2) RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	else if (tim == TIM3) RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	else if (tim == TIM4) RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
	
	tim->ARR = arr;
	tim->PSC = psc;
}

void TimerStart(TIM_TypeDef* tim) { 
	tim->CR1 |= TIM_CR1_CEN;
}

void TimerStop(TIM_TypeDef* tim) {
	tim->CR1 &= (~(TIM_CR1_CEN));
}
void activeIT(TIM_TypeDef* tim, uint8_t prio) {
	if (tim == TIM2) {
		__NVIC_SetPriority(TIM2_IRQn, prio);
		__NVIC_EnableIRQ(TIM2_IRQn);
	} else if (tim == TIM3) {
		__NVIC_SetPriority(TIM3_IRQn, prio);
		__NVIC_EnableIRQ(TIM3_IRQn);
	} else if (tim == TIM4) {
		__NVIC_SetPriority(TIM4_IRQn, prio);
		__NVIC_EnableIRQ(TIM4_IRQn);
	}
	tim->DIER |= 0x1;
	
}

void SetDutyCycleTim1CH3(float rapport) {
	int CCRx = (TIM1->ARR * rapport) + 0.5;
	TIM1->CCR3 = CCRx;
}

void SetDutyCycleTim3CH2(float rapport) {
	int CCRx = (TIM3->ARR * rapport) + 0.5;
	TIM3->CCR2 = CCRx;
}

void InitTim1PWMCH3 (void){
	RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;
  InitTIM(TIM1, 599, 249);
	TIM1->CCMR2 |= 0x60;
	TIM1->CCMR2 |= 0x08;
	TIM1->BDTR |= TIM_BDTR_MOE;
	TIM1->CCR3 = 30000;
	TIM1->CCER |= 0x0100;
	TimerStart(TIM1);
}

void InitTim3PWMCH2 (void){
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
  InitTIM(TIM3, 119, 11999);  
	TIM3->CCMR1 |= 0x6000;
	TIM3->CCMR1 |= 0x800;
	TIM3->BDTR |= TIM_BDTR_MOE;
	TIM3->CCR2 = 6000;
	TIM3->CCER |= 0x0010;
	TimerStart(TIM3);
}

void SetTim1Frequence(uint32_t f) {
	int psc = 599;
	int arr = (72000000/((psc + 1) * f));
	TIM1->ARR = arr;
	TIM1->PSC = psc;
}