#ifndef SERVO_DRIVER_H_
#define SERVO_DRIVER_H_

#include <stdint.h>

#define SERVO_COUNT 4U

void servo_init(void);
void servo_set_us(uint8_t servoIndex, uint16_t pulseUs);
uint16_t servo_map_adc_to_us(uint16_t adcValue);
uint16_t servo_millis(void);

#endif
