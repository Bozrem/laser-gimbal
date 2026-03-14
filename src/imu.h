#pragma once
#include "stm32f4xx_hal.h"
#include <stdint.h>

typedef struct {
    // Raw unscaled data
    int16_t accel_x_raw, accel_y_raw, accel_z_raw;
    int16_t gyro_x_raw, gyro_y_raw, gyro_z_raw;

    // Calibration offsets
    int16_t ax_offset, ay_offset, az_offset;
    int16_t gx_offset, gy_offset, gz_offset;

    // Scaled physical data (G's and Degrees/Sec)
    float accel_x, accel_y, accel_z;
    float gyro_x, gyro_y, gyro_z;

    // Final angles
    float pitch;
    float roll;
} IMU_State_t;

uint8_t IMU_Init(void);
void IMU_Calibrate(IMU_State_t *imu);
void IMU_Update(IMU_State_t *imu);
