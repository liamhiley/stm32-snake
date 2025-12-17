#ifndef STM32_F4XX_UART_H
#define STM32_F4XX_UART_H
#include <stdio.h>
#include "stm32f4xx.h"
#include <stdint.h>

void uart_tx_init();
void uart_rx_init();
char uart_read();
void uart_write(int ch);
#endif //STM32_F4XX_UART_H
