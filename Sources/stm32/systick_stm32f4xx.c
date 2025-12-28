#include "stm32f4xx.h"

#ifndef SYSTICK_LOAD_VAL
#define SYSTICK_LOAD_VAL    16000 // Processor clock is 16 MHz by default so this is one miu
#endif // SYSTICK_LOAD_VAL
#define CTRL_ENABLE	    (1U<<0)
#define CTRL_CLKSRC	    (1U<<2) //Use processor clock
#define CTRL_COUNTFLAG	    (1U<<16)


void systick_delay_ms(int delay)
{
    // Reload with number of clocks per ms
    SysTick->LOAD = SYSTICK_LOAD_VAL;
    
    // Clear systick current value register
    SysTick->VAL = 0;
    
    SysTick->CTRL = CTRL_ENABLE | CTRL_CLKSRC;
    
    // Wait (delay) ms
    for (int i=0; i<delay; i++)
    {
	// Wait a millisecond
	while((SysTick->CTRL & CTRL_COUNTFLAG)==0)
	{
	}
    }

    SysTick->CTRL = 0;

}
