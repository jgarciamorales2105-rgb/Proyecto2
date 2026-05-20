#ifndef BUTTONS_DRIVER_H_
#define BUTTONS_DRIVER_H_

#include <stdbool.h>
#include <stdint.h>

void buttons_init(void);
bool buttons_mode_pressed(uint16_t nowMs);
bool buttons_save_pressed(uint16_t nowMs);
bool buttons_slot_pressed(uint16_t nowMs);
bool buttons_play_pressed(uint16_t nowMs);

#endif
