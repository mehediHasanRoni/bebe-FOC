#include "generate3Phase.h"

void PinInit(void){
	/** TIM1_CHN1**/
	RCC->AHB2ENR	|=	RCC_AHB2ENR_GPIOAEN;
	RCC->AHB2ENR	|=	RCC_AHB2ENR_GPIOCEN;
	RCC->AHB2ENR	|=	RCC_AHB2ENR_GPIOBEN;
	RCC->APB2ENR	|=	RCC_APB2ENR_TIM1EN;
	
	/** mode**/
	GPIOA->MODER	|=	 (1U<<((8*2)+1));
	GPIOA->MODER	&=	~(1U<<(8*2));
	
	GPIOA->MODER	|=	 (1U<<((9*2)+1));
	GPIOA->MODER	&=	~(1U<<(9*2));
	
	GPIOA->MODER	|=	 (1U<<((10*2)+1));
	GPIOA->MODER	&=	~(1U<<(10*2));
	
	GPIOA->MODER	|=	 (1U<<((12*2)+1));
	GPIOA->MODER	&=	~(1U<<(12*2));
	
	GPIOB->MODER	|=	 (1U<<((15*2)+1));
	GPIOB->MODER	&=	~(1U<<(15*2));
	
	GPIOC->MODER	|=	 (1U<<((13*2)+1));
	GPIOC->MODER	&=	~(1U<<(13*2));
	
	/*Alternate function*/
	
	/*positive*/
	GPIOA->AFR[1]	|=	(6<<0);
	GPIOA->AFR[1]	|=	(6<<4);
	GPIOA->AFR[1]	|=	(6<<8);
	
	/*complementery*/
	GPIOA->AFR[1]	|=	(6<<16);
	GPIOB->AFR[1]	|=	(4<<28);
	GPIOC->AFR[1]	|=	(4<<20);
	
}
 
void TimerInit(void){
	/*tim config*/
	TIM1->PSC =0;
	TIM1->ARR =399;
	
	/*centre align mode activate*/
	TIM1->CR1	|=	 (1<<6);
	TIM1->CR1	&=	~(1U<<5);
	
	/*pwm mode -> 1 */
	TIM1->CCMR1	|=	 (6<<4);
	TIM1->CCMR1	&=	~(1U<<16);
	
	/*pwm mode enable */
	TIM1->CCMR1	|=	(1<<3);
	
	/*polarity*/
	TIM1->CCER	|=	TIM_CCER_CC1E;
	TIM1->CCER	&=	~TIM_CCER_CC1P;
	
	TIM1->CCER	|=	TIM_CCER_CC1NE;
	TIM1->CCER	&=	~TIM_CCER_CC1NP;
	
	/*duty cycle*/
	TIM1->CCR1 = sin(1)*400;
	
	
	/*BDTR config for dead time*/
	TIM1->BDTR	|= 8;
	TIM1->BDTR	|= TIM_BDTR_MOE;
	/*enable*/
	TIM1->CR1		|=	TIM_CR1_ARPE;
	TIM1->EGR		|=	TIM_EGR_UG;
	TIM1->CR1		|=	TIM_CR1_CEN;
	
}

void PWMInit(void){
	PinInit();
	TimerInit();
}



