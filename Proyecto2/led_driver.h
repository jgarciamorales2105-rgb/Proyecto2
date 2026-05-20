#ifndef LED_DRIVER_H_
#define LED_DRIVER_H_

#include <stdbool.h>
#include <stdint.h>

void led_init(void);
void led_set_mode_indicator(bool enabled);
void led_show_slot(uint8_t slotIndex, bool visible);

#endif
