#include "Pilote_GPIO.h"
#include <stdio.h>

void InitGPIO(GPIO_TypeDef *PORT, char BROCHE, char CONFIG) {
	// A changer
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | (0x01<<3) | (0x01<<4) ; 		
	if (BROCHE <= 7)
	{	
		PORT->CRL &= (~(0xF<<(BROCHE*4)));
		PORT->CRL |= CONFIG<<(BROCHE*4);
	}	
	else
	{
		PORT->CRH &= (~(0xF<<((BROCHE-8)*4)));
		PORT->CRH |= CONFIG<<((BROCHE-8)*4);
	}
}

char LireBroche(GPIO_TypeDef *PORT, char BROCHE) {
	return PORT->IDR & 1<<BROCHE;
}

void SetBroche(GPIO_TypeDef *PORT, char BROCHE) {
	PORT->ODR |= 1<<BROCHE;
}

void ResetBroche(GPIO_TypeDef *PORT, char BROCHE) {
	PORT->ODR &= (~(1<<BROCHE));
}

void ToggleBroche(GPIO_TypeDef *PORT, char BROCHE) {
	char state = LireBroche(PORT, BROCHE);
	if (state) {
		ResetBroche(PORT, BROCHE);
	} else {
		SetBroche(PORT, BROCHE);
	}
}
