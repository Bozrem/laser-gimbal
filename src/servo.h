#pragma once

#include "stm32f4xx.h"
#include <stdint.h>

// Initialize the timer and GPIO for the servo
void Servo_Init(void);

// Directly set the raw pulse width in microseconds (1000 to 2000)
void Servo_SetPulse(uint16_t microseconds);

// Map an angle (e.g., -45 to +45 degrees) to the correct pulse width
void Servo_SetAngle(float angle);
