#include "servo_driver.h"

#include <avr/interrupt.h>
#include <avr/io.h>

#define SERVO_MIN_US      1000U
#define SERVO_MAX_US      2000U
#define SERVO_FRAME_US    20000UL
#define SERVO_TICK_US     50U
#define SERVO_FRAME_TICKS (SERVO_FRAME_US / SERVO_TICK_US)

#define SERVO0_DDR        DDRD
#define SERVO0_PORT       PORTD
#define SERVO0_PIN        PD2

#define SERVO1_DDR        DDRD
#define SERVO1_PORT       PORTD
#define SERVO1_PIN        PD3

#define SERVO2_DDR        DDRD
#define SERVO2_PORT       PORTD
#define SERVO2_PIN        PD4

#define SERVO3_DDR        DDRD
#define SERVO3_PORT       PORTD
#define SERVO3_PIN        PD5

static volatile uint16_t g_servoTicks[SERVO_COUNT] = {30U, 30U, 30U, 30U};
static volatile uint16_t g_millis = 0U;

static void apply_servo_outputs_high(void);
static void clear_servo_output(uint8_t servoIndex);

ISR(TIMER0_COMPA_vect)
{
    static uint16_t frameTick = 0U;

    frameTick++;
    if ((frameTick % 20U) == 0U)
    {
        g_millis++;
    }

    if (frameTick >= SERVO_FRAME_TICKS)
    {
        frameTick = 0U;
        apply_servo_outputs_high();
        return;
    }

    for (uint8_t i = 0U; i < SERVO_COUNT; i++)
    {
        if (frameTick == g_servoTicks[i])
        {
            clear_servo_output(i);
        }
    }
}

void servo_init(void)
{
    SERVO0_DDR |= (1U << SERVO0_PIN);
    SERVO1_DDR |= (1U << SERVO1_PIN);
    SERVO2_DDR |= (1U << SERVO2_PIN);
    SERVO3_DDR |= (1U << SERVO3_PIN);

    SERVO0_PORT &= ~(1U << SERVO0_PIN);
    SERVO1_PORT &= ~(1U << SERVO1_PIN);
    SERVO2_PORT &= ~(1U << SERVO2_PIN);
    SERVO3_PORT &= ~(1U << SERVO3_PIN);

    TCCR0A = (1U << WGM01);
    TCCR0B = (1U << CS01);
    OCR0A = 99U;
    TIMSK0 = (1U << OCIE0A);

    for (uint8_t i = 0U; i < SERVO_COUNT; i++)
    {
        servo_set_us(i, 1500U);
    }

    apply_servo_outputs_high();
}

void servo_set_us(uint8_t servoIndex, uint16_t pulseUs)
{
    uint16_t ticks;

    if (servoIndex >= SERVO_COUNT)
    {
        return;
    }

    if (pulseUs < SERVO_MIN_US)
    {
        pulseUs = SERVO_MIN_US;
    }

    if (pulseUs > SERVO_MAX_US)
    {
        pulseUs = SERVO_MAX_US;
    }

    ticks = (uint16_t)(pulseUs / SERVO_TICK_US);
    if (ticks == 0U)
    {
        ticks = 1U;
    }

    if (ticks >= SERVO_FRAME_TICKS)
    {
        ticks = SERVO_FRAME_TICKS - 1U;
    }

    cli();
    g_servoTicks[servoIndex] = ticks;
    sei();
}

uint16_t servo_map_adc_to_us(uint16_t adcValue)
{
    uint32_t span = (uint32_t)(SERVO_MAX_US - SERVO_MIN_US);
    return (uint16_t)(SERVO_MIN_US + ((uint32_t)adcValue * span) / 1023UL);
}

uint16_t servo_millis(void)
{
    uint16_t snapshot;

    cli();
    snapshot = g_millis;
    sei();
    return snapshot;
}

static void apply_servo_outputs_high(void)
{
    SERVO0_PORT |= (1U << SERVO0_PIN);
    SERVO1_PORT |= (1U << SERVO1_PIN);
    SERVO2_PORT |= (1U << SERVO2_PIN);
    SERVO3_PORT |= (1U << SERVO3_PIN);
}

static void clear_servo_output(uint8_t servoIndex)
{
    switch (servoIndex)
    {
        case 0:
            SERVO0_PORT &= ~(1U << SERVO0_PIN);
            break;
        case 1:
            SERVO1_PORT &= ~(1U << SERVO1_PIN);
            break;
        case 2:
            SERVO2_PORT &= ~(1U << SERVO2_PIN);
            break;
        case 3:
            SERVO3_PORT &= ~(1U << SERVO3_PIN);
            break;
        default:
            break;
    }
}
