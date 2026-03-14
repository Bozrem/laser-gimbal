#include <stdio.h>

#include "stm32f4xx_hal.h"
#include "servo.h"
#include "imu.h"

IMU_State_t imu;

int main() {
  HAL_Init();

  Servo_Init();

  uint8_t imu_status = IMU_Init();

  if (imu_status == 2) {
    // ERROR 2: Rapid stutter (10Hz) -> Check VCC, GND, SCL, SDA wiring.
    while (1) {
      Servo_SetPulse(2000); HAL_Delay(500);
      Servo_SetPulse(1000); HAL_Delay(500);
    }
  } else if (imu_status == 3) {
    // ERROR 3: Slow, wide sweep (1Hz) -> Wiring is perfect, but AD0/Address is wrong.
    while (1) {
      Servo_SetPulse(2000); HAL_Delay(2000);
      Servo_SetPulse(1000); HAL_Delay(2000);
    }
  }

  // If IMU stuff works, do a little laser sweep to show everything is working
  uint16_t current_pulse = 1500;
  int16_t step = 15; // Kinda abritrary, but it works.

  printf("All is setup, entering superloop...\n");

  while (1) {
    current_pulse += step;

    // Reverse direction when at mechanical limits
    if (current_pulse >= 2400 || current_pulse <= 600) {
      step = -step;
    }

    IMU_Update(&imu);

    printf("Accel: %6d %6d %6d | Gyro: %6d %6d %6d\r\n", 
          imu.accel_x_raw, imu.accel_y_raw, imu.accel_z_raw,
          imu.gyro_x_raw, imu.gyro_y_raw, imu.gyro_z_raw);

    Servo_SetPulse(current_pulse);

    HAL_Delay(10); // 100hz superloop
  }
}
