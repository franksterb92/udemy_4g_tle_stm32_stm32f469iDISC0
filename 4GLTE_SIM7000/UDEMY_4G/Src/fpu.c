/*
 * fpu.c
 *
 *  Created on: Feb 28, 2026
 *      Author: lastk
 */

#include "stm32f469xx.h"


void fpu_enable(void){

	SCB->CPACR |= (1U<<20);
	SCB->CPACR |= (1U<<21);
	SCB->CPACR |= (1U<<22);
	SCB->CPACR |= (1U<<23);
}
