#include "servo.h"

extern uint32_t SystemCoreClock;

void Servo_Init() {
  // NOTE:
  // This was the first part of the project I made. I wanted to really understand GPIO interaction, so it's
  // made without the HAL. Figured I may as well keep what works.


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

  uint32_t prescaler_value = (SystemCoreClock / 1000000) - 1;

  // Timer setup - Using TIM2
  TIM2->PSC = prescaler_value; // Runs effectively at 1MHz now. 1 million ticks is a second, and 1 tick is a microsecond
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
}


void Servo_SetPulse(uint16_t microseconds) {
  if (microseconds > 2400) microseconds = 2400;
  if (microseconds < 600) microseconds = 600;

  TIM2->CCR1 = microseconds;
}


void Servo_SetAngle(float angle) {
  // Clamp the angle to prevent physical damage (-45 to +45 degrees)
  if (angle > 45.0f)  angle = 45.0f;
  if (angle < -45.0f) angle = -45.0f;

  // Map angle to microseconds
  // 500us deviation / 45 degrees = 11.111us per degree
  float microseconds = 1500.0f + (angle * 11.111f);

  Servo_SetPulse((uint16_t)microseconds);
}
