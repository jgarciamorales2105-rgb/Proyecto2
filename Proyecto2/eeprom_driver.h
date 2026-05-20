#ifndef EEPROM_DRIVER_H_
#define EEPROM_DRIVER_H_

#include <stdint.h>

#include "servo_driver.h"

#define EEPROM_SLOT_COUNT 4U

typedef struct
{
    uint16_t servo_us[SERVO_COUNT];
} pose_t;

void eeprom_driver_init(void);
void eeprom_driver_save_pose(uint8_t slotIndex, const pose_t *pose);
void eeprom_driver_load_pose(uint8_t slotIndex, pose_t *pose);

#endif
