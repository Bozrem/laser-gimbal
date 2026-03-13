#include "stm32f4xx.h"

void nop_delay(uint32_t count) { // Why volatile?
  while (count--) {
    __asm("nop"); // Could probably just do an empty while, but don't want compiler to mess it up somehow
  }
}

int main() {
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN; // Enable GPIO A on "Advanced High-Performance Bus 1"
  // ENR is Enable Register
  // The RCC_AHB1ENR_GPIOAEN is just a value that encodes the bit it needs to set for GPIOA

  // Each register is 2 bits. LED is on pin 5
  GPIOA->MODER &= ~(3U << 10); // Set those two specifically to 0
  GPIOA->MODER |= (1U << 10); // Set those two to 01 without touching other bits

  while (1) {
    GPIOA->ODR ^= (1U << 5); // XOR flip 5th bit of the output, which is the pin 5 LED
    nop_delay(1000000);
  }
}
