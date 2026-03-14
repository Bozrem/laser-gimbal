#include <stdio.h>

#include "stm32f4xx_hal.h"
#include "servo.h"
#include "imu.h"
#include "math_filter.h"

// Open loop (box mounted) is 1, horn mount is 0
#define OPEN_LOOP_MODE 1

IMU_State_t imu;

int main() {
  HAL_Init();

  printf("Initializing Servo...\n");
  Servo_Init();

  printf("Initializing IMU...\n");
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

  printf("Calibrating IMU...\n");
  IMU_Calibrate(&imu);


  printf("All is setup, entering superloop...\n");


  float current_servo_ang = 0.0f;

  while (1) {
    IMU_Update(&imu);
    Math_UpdateAngles(&imu, 0.01f); // 0.01f means 10ms for the dt

    float measured_ang = imu.pitch; // Change based on how IMU is mounted

    if (OPEN_LOOP_MODE == 1) {
      Servo_SetAngle(-measured_ang);
    } else {
      float error = 0.0f - measured_ang; // Target is 0 degrees (level)
      float kP = 0.5f; // Proportional gain (tuning parameter)

      current_servo_ang += (error * kP);
      Servo_SetAngle(current_servo_ang);
    }

    printf("Accel(g): %5.2f %5.2f %5.2f | Pitch: %6.2f deg | Roll: %6.2f deg\r\n", 
           imu.accel_x, imu.accel_y, imu.accel_z,
           imu.pitch, imu.roll);

    HAL_Delay(10); // 100hz superloop
  }
}
