#include "led_driver.h"
#include "eeprom_driver.h"

#include <avr/io.h>

#define MODE_LED_DDR      DDRB
#define MODE_LED_PORT     PORTB
#define MODE_LED_PIN      PB2

#define POS_LED_A_DDR     DDRB
#define POS_LED_A_PORT    PORTB
#define POS_LED_A_PIN     PB3

#define POS_LED_B_DDR     DDRB
#define POS_LED_B_PORT    PORTB
#define POS_LED_B_PIN     PB4

static const uint8_t kSlotLedMap[EEPROM_SLOT_COUNT] = {
    0x01U, /* Slot 1 */
    0x02U, /* Slot 2 */
    0x03U, /* Slot 3 */
    0x00U  /* Slot 4 */
};

void led_init(void)
{
    MODE_LED_DDR |= (1U << MODE_LED_PIN);
    MODE_LED_PORT &= ~(1U << MODE_LED_PIN);

    POS_LED_A_DDR |= (1U << POS_LED_A_PIN);
    POS_LED_A_PORT &= ~(1U << POS_LED_A_PIN);

    POS_LED_B_DDR |= (1U << POS_LED_B_PIN);
    POS_LED_B_PORT &= ~(1U << POS_LED_B_PIN);
}

void led_set_mode_indicator(bool enabled)
{
    if (enabled)
    {
        MODE_LED_PORT |= (1U << MODE_LED_PIN);
    }
    else
    {
        MODE_LED_PORT &= ~(1U << MODE_LED_PIN);
    }
}

void led_show_slot(uint8_t slotIndex, bool visible)
{
    uint8_t pattern = 0U;

    if (!visible)
    {
        POS_LED_A_PORT &= ~(1U << POS_LED_A_PIN);
        POS_LED_B_PORT &= ~(1U << POS_LED_B_PIN);
        return;
    }

    if (slotIndex < EEPROM_SLOT_COUNT)
    {
        pattern = kSlotLedMap[slotIndex];
    }

    if ((pattern & 0x02U) != 0U)
    {
        POS_LED_A_PORT |= (1U << POS_LED_A_PIN);
    }
    else
    {
        POS_LED_A_PORT &= ~(1U << POS_LED_A_PIN);
    }

    if ((pattern & 0x01U) != 0U)
    {
        POS_LED_B_PORT |= (1U << POS_LED_B_PIN);
    }
    else
    {
        POS_LED_B_PORT &= ~(1U << POS_LED_B_PIN);
    }
}
