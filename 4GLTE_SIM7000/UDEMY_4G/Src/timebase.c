/*
 * timebase.c
 *
 *  Created on: Feb 28, 2026
 *      Author: lastk
 */
#include "timebase.h"
#include "stm32f469xx.h"

#define TICK_FREQ     1
#define MAX_DELAY     0xFFFFFFFF

volatile uint32_t g_curr_tick;
volatile uint32_t g_curr_tick_p;

void delay(uint32_t delay){

	uint32_t tickstart = get_tick();
	uint32_t wait = delay;

	if(wait < MAX_DELAY){

		wait += (uint32_t)TICK_FREQ;
	}

	while((get_tick() - tickstart) < wait){}
}

uint32_t get_tick(void){

	__disable_irq();
	g_curr_tick_p = g_curr_tick;
	__enable_irq();

	return g_curr_tick_p;
}

static void tick_inc(void){

	g_curr_tick += TICK_FREQ;
}

void timebase_init(void){


	__disable_irq();//disable global interrupts

	SysTick->LOAD = 16000000 - 1;//load timer with number of clock cycles per 1 sec

	SysTick->VAL = 0;//clear systick current value

	SysTick->CTRL = (1U<<2);//select internal clock source

	SysTick->CTRL |= (1U<<1);//enable interrupt

	SysTick->CTRL |= (1U<<0);//enable systick

	__enable_irq();//enable global interrupts
}

void SysTick_Handler(void){

	tick_inc();

}
