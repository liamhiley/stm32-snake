#define GPIOAEN		(1U<<0)

#define USART2EN	(1U<<17)

#define CR1_RE		(1U<<2)
#define CR1_TE		(1U<<3)
#define CR1_UE		(1U<<13)
#define SR_TXE		(1U<<7)
#define SR_RXNE		(1U<<5)

#ifndef SYS_FREQ
#define SYS_FREQ	16000000 // STM32 uses HSI as sys clk by default

#ifndef APB1_CLK
#define APB1_CLK	SYS_FREQ
#endif //APB1_CLK
//
#endif //SYS_FREQ
 
#ifndef UART_BAUDRATE
#define UART_BAUDRATE	115200
#endif //UART_BAUDRATE

#include "uart_stm32f4xx.h"

static uint16_t compute_uart_bd(uint32_t pclk, uint32_t baudrate);
static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t pclk, uint32_t baudrate);

int __io_putchar(int ch)
{
    uart_write(ch);
    return ch;
}

void uart_write(int ch)
{
    while (!( USART2->SR & SR_TXE)){}
    USART2->DR = ( ch & 0xFF ); // convert ch to 8 bit
}

char uart_read(void)
{
    if(!( USART2->SR & SR_RXNE )) 
	return 0;
    return USART2->DR;
}

void uart_tx_init(void)
{
    // Clock access to GPIOA
    RCC->AHB1ENR |= GPIOAEN;
    // Set PA2 mode to AF
    GPIOA->MODER &=~ (1U<<4);
    GPIOA->MODER |= (1U<<5);

    // Set PA2 AF to AF07 UART_TX
    GPIOA->AFR[0] |= (1U<<8);
    GPIOA->AFR[0] |= (1U<<9);
    GPIOA->AFR[0] |= (1U<<10);
    GPIOA->AFR[0] &= ~(1U<<11);


    // Clock access to uart module
    RCC->APB1ENR |= USART2EN;
    // Configure baudrate
    uart_set_baudrate(USART2, APB1_CLK, UART_BAUDRATE);

    //Configure direction TX
    USART2->CR1 |= CR1_TE;

    //Enable uart module
    USART2->CR1 |= CR1_UE;

}

void uart_rx_init(void)
{
    // Clock access to GPIOA
    RCC->AHB1ENR |= (1U<<0);
    // Set PA3 mode to AF
    GPIOA->MODER &=~ (1U<<6);
    GPIOA->MODER |= (1U<<7);

    // Set PA3 AF to 7
    GPIOA->AFR[0] |= (1U<<12);
    GPIOA->AFR[0] |= (1U<<13);
    GPIOA->AFR[0] |= (1U<<14);
    GPIOA->AFR[0] &= ~(1U<<15);


    // Clock access to uart module
    RCC->APB1ENR |= USART2EN;
    // Configure baudrate
    uart_set_baudrate(USART2, APB1_CLK, UART_BAUDRATE);

    //Configure direction RX
    USART2->CR1 |= CR1_RE;

    //Enable uart module
    USART2->CR1 |= CR1_UE;

}

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t pclk, uint32_t baudrate)
{
    USARTx->BRR = compute_uart_bd(pclk, baudrate);
}

static uint16_t compute_uart_bd(uint32_t pclk, uint32_t baudrate)
{
    return (pclk+(baudrate/2U))/baudrate;
}
