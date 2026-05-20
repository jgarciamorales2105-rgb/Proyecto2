#ifndef ADC_DRIVER_H_
#define ADC_DRIVER_H_

#include <stdint.h>

void adc_init(void);
uint16_t adc_read(uint8_t channel);

#endif
