#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include "adc_driver.h"
#include "buttons_driver.h"
#include "eeprom_driver.h"
#include "led_driver.h"
#include "servo_driver.h"
#include "uart_driver.h"

#include <avr/interrupt.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLINK_INTERVAL_MS 500U
#define UART_LINE_BUFFER_SIZE 48U

typedef enum
{
    MODE_MANUAL = 0,
    MODE_UART = 1,
    MODE_EEPROM = 2
} system_mode_t;

static void update_manual_servos(void);
static void update_leds(void);
static void handle_buttons(void);
static void handle_uart(void);
static void save_selected_slot(void);
static void load_selected_slot(void);
static void apply_pose(const pose_t *pose);
static bool parse_pose_command(const char *line, pose_t *pose);

static system_mode_t g_mode = MODE_MANUAL;
static uint8_t g_selectedSlot = 0U;
static bool g_blinkState = true;
static uint16_t g_lastBlinkMs = 0U;
static pose_t g_currentPose = {{1500U, 1500U, 1500U, 1500U}};

int main(void)
{
    adc_init();
    buttons_init();
    eeprom_driver_init();
    led_init();
    servo_init();
    uart_init(103U);

    sei();

    while (1)
    {
        handle_buttons();
        handle_uart();
        update_leds();

        if (g_mode == MODE_MANUAL)
        {
            update_manual_servos();
        }
    }
}

static void handle_uart(void)
{
    char line[UART_LINE_BUFFER_SIZE];
    pose_t pose;

    if (!uart_read_line(line, sizeof(line)))
    {
        return;
    }

    if (g_mode != MODE_UART)
    {
        uart_send_string("IGNORED\r\n");
        return;
    }

    if (!parse_pose_command(line, &pose))
    {
        uart_send_string("ERR\r\n");
        return;
    }

    apply_pose(&pose);
    uart_send_string("OK\r\n");
}

static void update_manual_servos(void)
{
    g_currentPose.servo_us[3] = servo_map_adc_to_us(adc_read(0U));
    servo_set_us(3U, g_currentPose.servo_us[3]);

    g_currentPose.servo_us[2] = servo_map_adc_to_us(adc_read(1U));
    servo_set_us(2U, g_currentPose.servo_us[2]);

    g_currentPose.servo_us[1] = servo_map_adc_to_us(adc_read(2U));
    servo_set_us(1U, g_currentPose.servo_us[1]);

    g_currentPose.servo_us[0] = servo_map_adc_to_us(adc_read(3U));
    servo_set_us(0U, g_currentPose.servo_us[0]);
}

static void update_leds(void)
{
    const uint16_t now = servo_millis();
    bool showSlot = true;

    if ((uint16_t)(now - g_lastBlinkMs) >= BLINK_INTERVAL_MS)
    {
        g_lastBlinkMs = now;
        g_blinkState = !g_blinkState;
    }

    if (g_mode == MODE_MANUAL)
    {
        led_set_mode_indicator(false);
        showSlot = g_blinkState;
    }
    else if (g_mode == MODE_UART)
    {
        led_set_mode_indicator(true);
        showSlot = g_blinkState;
    }
    else
    {
        led_set_mode_indicator(true);
        showSlot = true;
    }

    led_show_slot(g_selectedSlot, showSlot);
}

static void handle_buttons(void)
{
    const uint16_t now = servo_millis();

    if (buttons_mode_pressed(now))
    {
        g_mode = (system_mode_t)(((uint8_t)g_mode + 1U) % 3U);
    }

    if (buttons_slot_pressed(now))
    {
        g_selectedSlot = (uint8_t)((g_selectedSlot + 1U) % EEPROM_SLOT_COUNT);
    }

    if (buttons_save_pressed(now) && (g_mode != MODE_EEPROM))
    {
        save_selected_slot();
    }

    if (buttons_play_pressed(now) && (g_mode == MODE_EEPROM))
    {
        load_selected_slot();
    }
}

static void save_selected_slot(void)
{
    eeprom_driver_save_pose(g_selectedSlot, &g_currentPose);
}

static void load_selected_slot(void)
{
    pose_t pose;

    eeprom_driver_load_pose(g_selectedSlot, &pose);
    apply_pose(&pose);
}

static void apply_pose(const pose_t *pose)
{
    for (uint8_t i = 0U; i < SERVO_COUNT; i++)
    {
        g_currentPose.servo_us[i] = pose->servo_us[i];
        servo_set_us(i, g_currentPose.servo_us[i]);
    }
}

static bool parse_pose_command(const char *line, pose_t *pose)
{
    char buffer[UART_LINE_BUFFER_SIZE];
    char *values;
    char *token;
    char *context;
    uint8_t index = 0U;

    if ((pose == 0) || (strncmp(line, "POSE ", 5U) != 0))
    {
        return false;
    }

    strncpy(buffer, line, sizeof(buffer));
    buffer[sizeof(buffer) - 1U] = '\0';
    values = &buffer[5];

    token = strtok_r(values, ",", &context);
    while ((token != 0) && (index < SERVO_COUNT))
    {
        pose->servo_us[index] = (uint16_t)atoi(token);
        index++;
        token = strtok_r(0, ",", &context);
    }

    if ((index != SERVO_COUNT) || (token != 0))
    {
        return false;
    }

    return true;
}
