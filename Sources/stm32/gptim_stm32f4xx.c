#include "gptim_stm32f4xx.h"
#include "stm32f4xx.h"

#define TIM2EN (1U << 0) // Default to TIM2
#define CR1_CEN (1U << 0)
#define OC_TOGGLE (1U << 4) | (1U << 5) // (011)
#define OCEN (1U << 0)

void tim2_init(int freq) {
  /*
   * int arr: The autoreload value (NOT INDEX)
   */
  // Enable clock access to tim2
  RCC->APB1ENR |= TIM2EN;
  // Set prescaler value
  TIM2->PSC = 1600 - 1; // 16 000 000 / 1 600 = 10 000
  // Set autoreload value
  TIM2->ARR = (freq * 10000) - 1; // freq / 10 000 = N Hz
  // Clear timer counter
  TIM2->CNT = 0;
  // Enable timer
  TIM2->CR1 |= CR1_CEN;
}

void tim2_oc(int freq) {
  /*
   * int freq: ARR = freq/10_000
   */
  // Enable clock access to tim2
  RCC->APB1ENR |= TIM2EN;
  // Set prescaler value
  TIM2->PSC = 1600 - 1; // 16 000 000 / 1 600 = 10 000
  // Set autoreload value
  TIM2->ARR = (freq * 10000) - 1; // freq / 10 000 = N Hz
  // Set output compare toggle mode
  TIM2->CCMR1 = OC_TOGGLE;
  TIM2->CCMR1 &= ~(1U << 6);

  // Enable TIM2 CH1 in compare mode
  TIM2->CCER |= OCEN;
  // Clear timer counter
  TIM2->CNT = 0;
  // Enable timer
  TIM2->CR1 |= CR1_CEN;
}
