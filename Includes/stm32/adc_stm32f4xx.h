#ifndef ADC_H
#define ADC_H
#include <stdint.h>
void start_conversion(int);
uint32_t adc_read(void);
void pa1_adc_init(void);
#endif // ADC_H
