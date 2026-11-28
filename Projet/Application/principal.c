#include "stm32f10x.h"
#include "Pilote_TIM.h"
#include "Pilote_GPIO.h"

void SetDutyCycleTim1CH3(float rapport);
void InitTim1PWMCH3(void);
void InitTim3PWMCH2(void);
void SetDutyCycleTim3CH2(float rapport); 
void SetTim1Frequence(uint32_t f); 

int rising = 1;
float intensity = 0.1;


///////////////////////////// PROJET 
// POUR LE BUZZER
void TIM1_IRQHandler(void)
{
    if (TIM1->SR & 0x1)
    {
        TIM1->SR &= (~(0x1));;

       // Changer l'état de la LED
			ToggleBroche(GPIOA, 10);
    }
}

// POUR LE LED
void TIM2_IRQHandler(void) {
	if (TIM2->SR & 0x1) {
		if (rising) {
			intensity += 0.1;
		} else {
			intensity -= 0.1;
		}
		SetDutyCycleTim3CH2(intensity);		
		if (intensity >= 0.95) {
			rising = 0;
		} else if (intensity <= 0.1) {
			rising = 1;
		}
		TIM2->SR &= (~(0x1));
	}
}

void TIM3_IRQHandler(void) {
    if (TIM3->SR & 0x1)
    {
        TIM3->SR &= (~(0x1));;

        // Changer l'état de la LED
			ToggleBroche(GPIOB, 5);
    }
}

void TIM2_interrupt(){
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	InitTIM(TIM2, 599, 59999);
	activeIT(TIM2, 1);
	TimerStart(TIM2);
}


///PILOTE TIM
void LED(void){
	
	//ENABLING CLOCK AFIO
	RCC->APB2ENR |=RCC_APB2ENR_AFIOEN ;
	//REMAPING PB 5
	AFIO->MAPR |= AFIO_MAPR_TIM3_REMAP_1;    /*!< Bit 1 */
	//Init Tim 3 CH2
	InitTim3PWMCH2();	
	activeIT(TIM3, 1);

}

void BUZZER(){
	InitTim1PWMCH3();
	SetDutyCycleTim1CH3(0.10);
	activeIT(TIM1, 1);
}

int main (void)
{
	//POUR LED
	InitGPIO(GPIOB,5,OUTPUTPUSHPULL);
	TIM2_interrupt();
	LED();

	
	//POUR BUZZER
	//RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	//InitGPIO(GPIOA, 10, OUTPUTALTERNATEPUSHPULL);
	//BUZZER();
	while (1) {

	}


}