#include "stm32f4xx.h"
#include "adc_stm32f4xx.h"

#define ADC1EN	    (1U<<8)
#define GPIOAEN	    (1U<<0)
#define TSVREFE	    (1U<<23)
#define ADC_CH1	    (1U<<0)
#define CR2_ADON    (1U<<0)
#define CR2_SWSTART (1U<<30)
#define CR2_CONT    (1U<<1)


void pa1_adc_init(void)
{
    // Configure ADC GPIO pin
    // Enable clock access to GPIOA
    RCC->AHB1ENR |= GPIOAEN;
    // Set PA1 mode to Analogue mode
    GPIOA->MODER |= (1U<<2);
    GPIOA->MODER |= (1U<<3);


    // Configure ADC peripheral
    // Enable clock access to ADC
    RCC->APB2ENR |= ADC1EN;

    // Configure ADC parameters
    // Conversion sequence start (1st channel we use)
    ADC1->SQR3 = ADC_CH1; // 1st of sequence to sample from so SQ1, enable first channel, bit 0
    // ADC1->SQR3 |= (1U<<5); // If for instance we wanted to enable the first channel for the second sequence, SQ2
    // Conversion sequence length (how many channels we use)
    ADC1->SQR1 = 0; // we only want one channel in the sequence (lowest option possible)
    // Enable ADC module
    ADC1->CR2 |= CR2_ADON;
}

void start_conversion(int continuous)
{
    if (continuous) {
	ADC1->CR2 |= CR2_CONT;
    }
    // Start conversion
    ADC1->CR2 |= CR2_SWSTART;
}

uint32_t adc_read(void)
{
    // Wait for conversion to complete
    while ( !(ADC1->SR & (1U<<1)) ) {}
    // Read converted result
    return ADC1->DR;
}
