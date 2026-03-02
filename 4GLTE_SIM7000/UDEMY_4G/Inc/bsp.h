/*
 * bsp.h
 *
 *  Created on: Feb 28, 2026
 *      Author: lastk
 */

#ifndef BSP_H_
#define BSP_H_

#include <stdint.h>
#include <stdbool.h>

void green_led_init(void);
void orange_led_init(void);
void green_led_on(void);
void green_led_off(void);
void orange_led_on(void);
void orange_led_off(void);
void button_init(void);
bool get_btn_state(void);

#endif /* BSP_H_ */
