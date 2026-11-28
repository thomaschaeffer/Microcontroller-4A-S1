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
}
