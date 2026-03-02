/*
 * adc.h
 *
 *  Created on: Feb 28, 2026
 *      Author: lastk
 */

#ifndef ADC_H_
#define ADC_H_

#include <stdint.h>
#include "stm32f469xx.h"

void pc2_adc_init(void);
void start_convertion(void);
uint32_t adc_read(void);

#endif /* ADC_H_ */
