#include "uart_driver.h"

#include <avr/interrupt.h>
#include <avr/io.h>

#define UART_BUFFER_SIZE 64U

static volatile char g_uartBuffer[UART_BUFFER_SIZE];
static volatile uint8_t g_uartIndex = 0U;
static volatile bool g_uartLineReady = false;

ISR(USART_RX_vect)
{
    char rx = UDR0;

    if (g_uartLineReady)
    {
        return;
    }

    if (rx == '\r')
    {
        return;
    }

    if (rx == '\n')
    {
        g_uartBuffer[g_uartIndex] = '\0';
        g_uartIndex = 0U;
        g_uartLineReady = true;
        return;
    }

    if (g_uartIndex < (UART_BUFFER_SIZE - 1U))
    {
        g_uartBuffer[g_uartIndex++] = rx;
    }
    else
    {
        g_uartIndex = 0U;
    }
}

void uart_init(uint16_t ubrr)
{
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr & 0xFFU);
    UCSR0B = (1U << RXEN0) | (1U << TXEN0) | (1U << RXCIE0);
    UCSR0C = (1U << UCSZ01) | (1U << UCSZ00);
}

void uart_send_string(const char *text)
{
    while (*text != '\0')
    {
        while ((UCSR0A & (1U << UDRE0)) == 0U)
        {
        }

        UDR0 = *text;
        text++;
    }
}

bool uart_read_line(char *buffer, uint8_t bufferSize)
{
    bool ready = false;

    if (!g_uartLineReady || (bufferSize == 0U))
    {
        return false;
    }

    cli();
    for (uint8_t i = 0U; i < bufferSize; i++)
    {
        buffer[i] = (char)g_uartBuffer[i];
        if (g_uartBuffer[i] == '\0')
        {
            break;
        }
    }
    g_uartLineReady = false;
    ready = true;
    sei();

    buffer[bufferSize - 1U] = '\0';
    return ready;
}
