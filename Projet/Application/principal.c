#include "stm32f10x.h"


/////////////////////////////////
//  fonction 'pas top top'     //
//  d'attente d'environ 250 ms //
/////////////////////////////////
void Attente (void)
{
	for (int i = 0 ; i < 1000000 ; i++){}
}
/////////////////////////////////

int main (void)
{
  RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | (0x01<<3) | (0x01<<4) ; 		
		
		/* Configuration broche pour LED*/
		GPIOA->CRL &= (~(0xF0));
		GPIOA->CRL |= (5<<4) ;
	
		/* Configuration broche boutton*/
		GPIOC->CRL &= (~(0xF));
		GPIOC->CRL |= (0x4);
	
    while (1) {
			if ((GPIOC->IDR & 1))
					GPIOA->ODR |= 0x2;
			else 
					GPIOA->ODR &= (~(0x2));
		}    
}
