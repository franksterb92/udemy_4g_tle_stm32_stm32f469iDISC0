/*
 * bsp.c
 *
 *  Created on: Feb 28, 2026
 *      Author: lastk
 */
#include "bsp.h"
#include "stm32f469xx.h"

void green_led_init(void){

	RCC->AHB1ENR |= (1U<<6);

	GPIOG->MODER &=~(1U<<13);
	GPIOG->MODER |= (1U<<12);
}

void orange_led_init(void){

	RCC->AHB1ENR |= (1U<<3);

	GPIOD->MODER &=~(1U<<9);
	GPIOD->MODER |= (1U<<8);
}

void green_led_on(void){

    GPIOG->ODR &=~(1U<<6);
}

void green_led_off(void){

	GPIOG->ODR |= (1U<<6);
}

void orange_led_on(void){

    GPIOD->ODR &=~(1U<<4);
}

void orange_led_off(void){

	GPIOD->ODR |= (1U<<4);
}

void button_init(void){

	RCC->AHB1ENR |= (1U<<0);

	GPIOC->MODER &=~(1U<<1);
	GPIOC->MODER &=~(1U<<0);
}

bool get_btn_state(void){

	if(GPIOA->IDR & (1U<<0)){

		return true;

	} else {

		return false;
	}

}
