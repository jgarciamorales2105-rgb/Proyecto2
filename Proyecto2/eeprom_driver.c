#include "eeprom_driver.h"

#include <avr/eeprom.h>

static pose_t EEMEM g_savedPoses[EEPROM_SLOT_COUNT] = {
    {{1500U, 1500U, 1500U, 1500U}},
    {{1500U, 1500U, 1500U, 1500U}},
    {{1500U, 1500U, 1500U, 1500U}},
    {{1500U, 1500U, 1500U, 1500U}}
};

void eeprom_driver_init(void)
{
}

void eeprom_driver_save_pose(uint8_t slotIndex, const pose_t *pose)
{
    if ((slotIndex >= EEPROM_SLOT_COUNT) || (pose == 0))
    {
        return;
    }

    eeprom_update_block(pose, &g_savedPoses[slotIndex], sizeof(pose_t));
}

void eeprom_driver_load_pose(uint8_t slotIndex, pose_t *pose)
{
    if ((slotIndex >= EEPROM_SLOT_COUNT) || (pose == 0))
    {
        return;
    }

    eeprom_read_block(pose, &g_savedPoses[slotIndex], sizeof(pose_t));
}
