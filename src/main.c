#include "stm32f4xx.h"
#include "stm32f446xx.h"

void nop_delay(volatile uint32_t count) { // Why volatile?
  while (count--) {
    __asm("nop"); // Could probably just do an empty while, but don't want compiler to mess it up somehow
  }
}

int main() {
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN; // Enable GPIO A on "Advanced High-Performance Bus 1"
  RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
  // ENR is Enable Register
  // The RCC_AHB1ENR_GPIOAEN is just a value that encodes the bit it needs to set for GPIOA

  // Each register is 2 bits. LED is on pin 5
  GPIOA->MODER &= ~(3U << 10); // Set those two specifically to 0
  GPIOA->MODER |= (1U << 11); // Set those two to 10 (Alternate Function mode) without touching other bits

  GPIOA->AFR[0] &= ~(15U << 20); // Mask those to 0
  GPIOA->AFR[0] |= (1U << 20); // Sets to AF1, I think the 0 specifies that I'm doing AFRL and not AFRH
  // AF1 corresponds to TIM1 and TIM2 (see pg. 178 of the RM)

  // Timer setup - Using TIM2, which (i think) is 84MHz
  TIM2->PSC = 16 - 1; // Runs effectively at 1MHz now. 1 million ticks is a second, and 1 tick is a microsecond
  TIM2->ARR = 20000 - 1; // If I want 50hz, thats 1MHz / 50Hz = 20000
  TIM2->CCR1 = 1500; // 1500 ticks means 1500 microseconds, which is 1.5ms of being pin high, which servo knows is 90 degree (center)

  TIM2->CCMR1 &= ~(7U << 4);
  TIM2->CCMR1 |= (6U << 4); // Make bits 110, which means PWM mode 1
  // PWM mode 1 means do high when counter < CCR, low otherwise
  // At 1500, this would be 1500 ticks high, followed by 18500 ticks low

  // This section enables preload, which makes it so that the CCR is only replaced at the end of each period
  //  (avoids writing in the middle of a high and messing with the servo)
  TIM2->CCMR1 |= TIM_CCMR1_OC1PE;

  // Turn on the timer
  TIM2->CCER |= TIM_CCER_CC1E; // Let timer connect to GPIO pin
  TIM2->CR1 |= TIM_CR1_CEN; // Start counting (CEN = counter enable)

  int pulse_step = 5;

  while (1) {
    TIM2->CCR1 += pulse_step;

    // Switch direction if at limit
    if (TIM2->CCR1 >= 2400 || TIM2->CCR1 <= 600) {
      pulse_step = -pulse_step;
    }

    nop_delay(5000); 
  }
}
