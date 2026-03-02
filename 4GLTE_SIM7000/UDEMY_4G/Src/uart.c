/*
 * uart.c
 *
 *  Created on: Feb 28, 2026
 *      Author: lastk
 */
#include <stdint.h>
#include "uart.h"

#define DEBUG_115200  115200
#define SYSTEM_CLOCK_16MHZ  16000000

static void uart_write(int ch);
static uint16_t compute_baud(uint32_t periphclk,uint32_t bauderate);
static void set_baud(USART_TypeDef* UARTx,uint32_t periphclk,uint32_t bauderate);

int __io_putchar(int ch){

	uart_write(ch);

	return ch;
}

void debug_uart_init(void){

	//USB Vitrual COM = USART3 PB10= TX PB11= RX AF= 7

	RCC->AHB1ENR |=   (1U<<1);//Enable Clock FOR GPIOB

	GPIOB->MODER |=   (1U<<21);//Config PB10 For AF Mode
	GPIOB->MODER &=  ~(1U<<20);

	GPIOB->MODER |=   (1U<<23);//Config PB11 For AF Mode
	GPIOB->MODER &=  ~(1U<<22);

	GPIOB->AFR[1] &= ~(1U<<11);//set the AF mode to AF7 for UART3
	GPIOB->AFR[1] |=  (1U<<10);
	GPIOB->AFR[1] |=  (1U<<9);
	GPIOB->AFR[1] |=  (1U<<8);

	GPIOB->AFR[1] &= ~(1U<<15);//set the AF mode to AF7 for UART3
	GPIOB->AFR[1] |=  (1U<<14);
	GPIOB->AFR[1] |=  (1U<<13);
	GPIOB->AFR[1] |=  (1U<<12);

	RCC->APB1ENR |= (1U<<18);//enable clock for UART3

	USART3->CR1 &=~(1U<<13);//Disable Usart3 Module

	set_baud(USART3,SYSTEM_CLOCK_16MHZ,DEBUG_115200);//config buadrate for usart3

	USART3->CR1 |= (1U<<3);//enable transmitter for usart3

	USART3->CR1 |= (1U<<2);

	NVIC_EnableIRQ(USART3_IRQn);

	USART3->CR1 |= (1U<<13);//enable UART3
}

void sim7600_uart_init(void){

	//UART 6 PC6 TX PC7 RX AF8
	RCC->AHB1ENR |= (1U<<2);//PC

	GPIOC->MODER |= (1U<<13);//PC6 AF Mode
	GPIOC->MODER &=~(1U<<12);

	GPIOC->MODER |= (1U<<15);//PC7 AF Mode
	GPIOC->MODER &=~(1U<<14);

	GPIOC->AFR[0] |= (1U<<27);//PC6 AF8 usart6
	GPIOC->AFR[0] &=~(1U<<26);
	GPIOC->AFR[0] &=~(1U<<25);
	GPIOC->AFR[0] &=~(1U<<24);

	GPIOC->AFR[0] |= (1U<<31);//PC7 AF8 usart6
	GPIOC->AFR[0] &=~(1U<<30);
	GPIOC->AFR[0] &=~(1U<<29);
	GPIOC->AFR[0] &=~(1U<<28);

	RCC->APB2ENR |= (1U<<5);//clock for uart6

	USART6->CR1 &=~(1U<<13);//Disable Usart6 Module

	set_baud(USART6,SYSTEM_CLOCK_16MHZ,DEBUG_115200);//config buadrate for usart6

	USART6->CR1 |= (1U<<3);//enable transmitter for usart6

	USART6->CR1 |= (1U<<2);//enable receiver for usart6

	NVIC_EnableIRQ(USART6_IRQn);

	USART6->CR1 |= (1U<<13);//enable UART6

}

static void uart_write(int ch){

	while(!(USART3->SR & (1U<<7))){}//wait till transmit regiter is empty

	USART3->DR = (ch & 0xFF);//write 8bits to data register

}

static uint16_t compute_baud(uint32_t periphclk,uint32_t bauderate){

	return((periphclk +(bauderate/2U))/bauderate);
}

static void set_baud(USART_TypeDef* UARTx,uint32_t periphclk,uint32_t bauderate){

	UARTx->BRR = compute_baud(periphclk,bauderate);
}
