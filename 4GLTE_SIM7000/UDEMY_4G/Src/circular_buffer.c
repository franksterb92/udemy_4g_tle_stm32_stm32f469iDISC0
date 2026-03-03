/*
 * circular_buffer.c
 *
 *  Created on: Mar 1, 2026
 *      Author: lastk
 */
#include "circular_buffer.h"
#include <string.h>
//portType debug_port = 0;
//portType sim7600_port = 1;

circular_buffer rx_buffer1 = {{INIT_VAL}, INIT_VAL, INIT_VAL};//RX Buffer for sim7600
circular_buffer tx_buffer1 = {{INIT_VAL}, INIT_VAL, INIT_VAL};//TX Buffer for sim7600

circular_buffer rx_buffer2 = {{INIT_VAL}, INIT_VAL, INIT_VAL};//RX Buffer for DEBUG
circular_buffer tx_buffer2 = {{INIT_VAL}, INIT_VAL, INIT_VAL};//TX Buffer for DEBUG

circular_buffer* _rx_buffer1;
circular_buffer* _tx_buffer1;
circular_buffer* _rx_buffer2;
circular_buffer* _tx_buffer2;

void circular_buffer_init(void){

	_rx_buffer1 = &rx_buffer1;
	_rx_buffer2 = &rx_buffer2;

	_tx_buffer1 = &tx_buffer1;
	_tx_buffer2 = &tx_buffer2;

	USART3->CR1 |= (1U<<5);//RXNEIE DEBUG

	USART6->CR1 |= (1U<<5);//RXNEIE SIM7600
}

static void buff_store_char(unsigned char c, circular_buffer* buffer){

	int loc = (uint32_t)(buffer->head + 1 ) % UART_BUFFER_SIZE;

	if(loc != buffer->tail){

		buffer->buffer[buffer->head] = c;

		buffer->head = loc;
	}
}

void buffer_clear(portType uart){

	switch(uart) {

	case DEBUG_PORT:
		memset(_rx_buffer1->buffer,"\0",UART_BUFFER_SIZE);
		_rx_buffer1->head = 0;
		break;

	case SIM7600_PORT:
		memset(_rx_buffer2->buffer,"\0",UART_BUFFER_SIZE);
		_rx_buffer2->head = 0;
		break;
	}
}

int buffer_peek(portType uart){

	switch(uart){
	case DEBUG_PORT:

		if(_rx_buffer1->head == _rx_buffer1->tail){

			return -1;
		}else {

			return _rx_buffer1->buffer[_rx_buffer1->tail];
		}
		break;

	case SIM7600_PORT:

		if(_rx_buffer2->head == _rx_buffer2->tail){

			return -1;
		}else {

			return _rx_buffer2->buffer[_rx_buffer2->tail];
		}
		break;
	default:

		return -1;
	}
}

int buffer_read(portType uart){

	int ret;
	switch(uart){

	case DEBUG_PORT:
		if(_rx_buffer1->head == _rx_buffer1->tail){

			ret = -1;
		}else {

			unsigned char c = _rx_buffer1->buffer[_rx_buffer1->tail];
			_rx_buffer1->tail = (uint32_t)(_rx_buffer1->tail +1) % UART_BUFFER_SIZE;
			ret = c;
		}
		break;

	case SIM7600_PORT:

		if(_rx_buffer2->head == _rx_buffer2->tail){

			ret = -1;
		}else {

			unsigned char c = _rx_buffer2->buffer[_rx_buffer2->tail];
			_rx_buffer2->tail = (uint32_t)(_rx_buffer2->tail +1) % UART_BUFFER_SIZE;
			ret = c;
		}
		break;
	default:

		ret = -1;
		break;
	}

	return ret;


}

void buffer_write(unsigned char c,portType uart){

	int loc;
	switch(uart){
	case DEBUG_PORT:

		loc = (uint32_t)(_tx_buffer1->head + 1) % UART_BUFFER_SIZE;

		while(loc == _tx_buffer1->tail){}
		_tx_buffer1->buffer[_tx_buffer1->head] = c;
		_tx_buffer1->head = loc;

		USART3->CR1 |= (1U<<7);//TXE DEBUG
	break;

	case SIM7600_PORT:

			loc = (uint32_t)(_tx_buffer2->head + 1) % UART_BUFFER_SIZE;

			while(loc == _tx_buffer2->tail){}
			_tx_buffer2->buffer[_tx_buffer2->head] = c;
			_tx_buffer2->head = loc;

			USART6->CR1 |= (1U<<7);//TXE DEBUG
		break;

	default:
		break;
}
}

int is_data(portType uart){

	int ret;
	switch(uart){

	case DEBUG_PORT:

	  ret = (uint32_t)(UART_BUFFER_SIZE + _rx_buffer1->head - _rx_buffer1->tail) % UART_BUFFER_SIZE;
	  break;

	case SIM7600_PORT:

		ret = (uint32_t)(UART_BUFFER_SIZE + _rx_buffer2->head - _rx_buffer2->tail) % UART_BUFFER_SIZE;
		break;

	default:
		break;
	}

	return ret;
}

static void get_fist_char(char* str){

	while(!(is_data(SIM7600_PORT))){}

	while(buffer_peek(SIM7600_PORT) != str[0]){

		_rx_buffer2->tail = (uint16_t)(_rx_buffer2->tail + 1) % UART_BUFFER_SIZE;

		while(!(is_data(SIM7600_PORT))){}
	}

}

int is_response(char* str){

	int curr_pos = 0;
	int len = strlen(str);

	while(curr_pos != len){

		curr_pos = 0;
		get_fist_char(str);

		while(buffer_peek(SIM7600_PORT) == str[curr_pos]){
			curr_pos++;
			buffer_read(SIM7600_PORT);
			if(curr_pos == len){

				return 1;
			}

			while(!(is_data(SIM7600_PORT))){}
		}
	}

	return -1;
}

void get_str(uint8_t num_of_chars,char*dest_buffer){

	for(int index = 0; index < num_of_chars;index++){

		for(int i = 0; i < 9000; i++){}
		dest_buffer[index] = buffer_read(SIM7600_PORT);
	}
}

void buffer_send_string(const char* s,portType uart){

	while(*s != '\0'){

		buffer_write(*s++,uart);
	}
}

void sim7600_uart_callback(void){

	if(((USART6->SR & (1U<<5)) != 0)   && ((USART6->CR1 & (1U<<5)) != 0)){

		unsigned char c = USART6->DR;
		buff_store_char(c,_rx_buffer2);
	}

	if(((USART6->SR & (1U<<7)) != 0)   && ((USART6->CR1 & (1U<<7)) != 0)){

		if(tx_buffer2.head == tx_buffer2.tail){

			USART6->CR1 &=~(1U<<7);
		} else {

			unsigned char c = tx_buffer2.buffer[tx_buffer2.tail];

			tx_buffer2.tail = (uint32_t)(tx_buffer2.tail + 1) % UART_BUFFER_SIZE;

			USART6->DR = c;
		}
	}
}


void debug_uart_callback(void){

	if(((USART3->SR & (1U<<5)) != 0)   && ((USART3->CR1 & (1U<<5)) != 0)){

		unsigned char c = USART3->DR;
		buff_store_char(c,_rx_buffer1);
	}

	if(((USART3->SR & (1U<<7)) != 0)   && ((USART3->CR1 & (1U<<7)) != 0)){

		if(tx_buffer1.head == tx_buffer1.tail){

			USART3->CR1 &=~(1U<<7);
		} else {

			unsigned char c = tx_buffer1.buffer[tx_buffer1.tail];

			tx_buffer1.tail = (uint32_t)(tx_buffer1.tail + 1) % UART_BUFFER_SIZE;

			USART3->DR = c;
		}
	}
}

void USART3_IRQHandler(void){

	debug_uart_callback();
}

void USART6_IRQHandler(void){

	sim7600_uart_callback();
}

