#pragma once
#include "stm32f4xx_hal.h"
#include <stdint.h>

typedef struct {
    int16_t accel_x_raw, accel_y_raw, accel_z_raw;
    int16_t gyro_x_raw, gyro_y_raw, gyro_z_raw;

    float accel_x, accel_y, accel_z;
    float gyro_x, gyro_y, gyro_z;

    float pitch;
    float roll;
} IMU_State_t;


// Initializes I2C, checks hardware ID, and wakes the sensor
// Returns 1 if successful, 0 if the sensor is not found
uint8_t IMU_Init(void);

// Pulls new I2C data and updates the struct
void IMU_Update(IMU_State_t *imu_state);
