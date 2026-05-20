#ifndef UART_DRIVER_H_
#define UART_DRIVER_H_

#include <stdbool.h>
#include <stdint.h>

void uart_init(uint16_t ubrr);
void uart_send_string(const char *text);
bool uart_read_line(char *buffer, uint8_t bufferSize);

#endif
