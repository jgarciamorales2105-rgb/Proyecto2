#include "buttons_driver.h"

#include <avr/io.h>

#define BUTTON_DEBOUNCE_MS   180U

#define MODE_BUTTON_DDR      DDRD
#define MODE_BUTTON_PORT     PORTD
#define MODE_BUTTON_PINREG   PIND
#define MODE_BUTTON_PIN      PD6

#define SAVE_BUTTON_DDR      DDRB
#define SAVE_BUTTON_PORT     PORTB
#define SAVE_BUTTON_PINREG   PINB
#define SAVE_BUTTON_PIN      PB0

#define SLOT_BUTTON_DDR      DDRD
#define SLOT_BUTTON_PORT     PORTD
#define SLOT_BUTTON_PINREG   PIND
#define SLOT_BUTTON_PIN      PD7

#define PLAY_BUTTON_DDR      DDRB
#define PLAY_BUTTON_PORT     PORTB
#define PLAY_BUTTON_PINREG   PINB
#define PLAY_BUTTON_PIN      PB1

static uint16_t g_lastModeMs = 0U;
static uint16_t g_lastSaveMs = 0U;
static uint16_t g_lastSlotMs = 0U;
static uint16_t g_lastPlayMs = 0U;

static bool button_pressed(volatile uint8_t *pinReg, uint8_t pinMask, uint16_t nowMs, uint16_t *lastMs);

void buttons_init(void)
{
    MODE_BUTTON_DDR &= ~(1U << MODE_BUTTON_PIN);
    MODE_BUTTON_PORT |= (1U << MODE_BUTTON_PIN);

    SAVE_BUTTON_DDR &= ~(1U << SAVE_BUTTON_PIN);
    SAVE_BUTTON_PORT |= (1U << SAVE_BUTTON_PIN);

    SLOT_BUTTON_DDR &= ~(1U << SLOT_BUTTON_PIN);
    SLOT_BUTTON_PORT |= (1U << SLOT_BUTTON_PIN);

    PLAY_BUTTON_DDR &= ~(1U << PLAY_BUTTON_PIN);
    PLAY_BUTTON_PORT |= (1U << PLAY_BUTTON_PIN);
}

bool buttons_mode_pressed(uint16_t nowMs)
{
    return button_pressed(&MODE_BUTTON_PINREG, (1U << MODE_BUTTON_PIN), nowMs, &g_lastModeMs);
}

bool buttons_save_pressed(uint16_t nowMs)
{
    return button_pressed(&SAVE_BUTTON_PINREG, (1U << SAVE_BUTTON_PIN), nowMs, &g_lastSaveMs);
}

bool buttons_slot_pressed(uint16_t nowMs)
{
    return button_pressed(&SLOT_BUTTON_PINREG, (1U << SLOT_BUTTON_PIN), nowMs, &g_lastSlotMs);
}

bool buttons_play_pressed(uint16_t nowMs)
{
    return button_pressed(&PLAY_BUTTON_PINREG, (1U << PLAY_BUTTON_PIN), nowMs, &g_lastPlayMs);
}

static bool button_pressed(volatile uint8_t *pinReg, uint8_t pinMask, uint16_t nowMs, uint16_t *lastMs)
{
    if (((*pinReg & pinMask) != 0U) || ((uint16_t)(nowMs - *lastMs) < BUTTON_DEBOUNCE_MS))
    {
        return false;
    }

    *lastMs = nowMs;
    return true;
}
