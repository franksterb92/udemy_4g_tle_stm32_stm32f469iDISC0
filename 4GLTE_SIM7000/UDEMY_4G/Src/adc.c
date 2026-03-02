/*
 * adc.c
 *
 *  Created on: Feb 28, 2026
 *      Author: lastk
 */
#include "adc.h"

void pc2_adc_init(void){

	RCC->AHB1ENR |= (1U<<2);

	GPIOC->MODER |= (1U<<5);
	GPIOC->MODER |= (1U<<4);

	RCC->APB2ENR |= (1U<<8);//ADC1

	ADC1->SQR3 &=~(1U<<4);
	ADC1->SQR3 |= (1U<<3);
	ADC1->SQR3 |= (1U<<2);
	ADC1->SQR3 &=~(1U<<1);
	ADC1->SQR3 &=~(1U<<0);


	ADC1->SQR1 = 0x00;

	ADC1->CR2 |= (1U<<0);
}

void start_convertion(void){

	ADC1->CR2 |= (1U<<1);

	ADC1->CR2 |= (1U<<30);

}

uint32_t adc_read(void){


	while(!(ADC1->SR & (1U<<1))){}

	return (ADC1->DR);
}
