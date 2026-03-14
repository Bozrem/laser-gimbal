#include "math_filter.h"
#include <math.h>

#define RAD_TO_DEG 57.2957795131f
#define ALPHA 0.60f

void Math_UpdateAngles(IMU_State_t *imu, float dt) {
    // 1. Calculate absolute angles from the Accelerometer
    // atan2 outputs radians, convert to degrees immediately
    float accel_pitch = atan2f(-imu->accel_x, sqrtf(imu->accel_y * imu->accel_y + imu->accel_z * imu->accel_z)) * RAD_TO_DEG;
    float accel_roll  = atan2f(imu->accel_y, imu->accel_z) * RAD_TO_DEG;

    // 2. Apply Complementary Filter
    // Filtered Angle = 98% (Current Angle + Gyro Rate * dt) + 2% (Accel Angle)
    // Note: The gyro axes map differently depending on physical board orientation. 
    // Usually, Gyro_Y maps to Pitch, and Gyro_X maps to Roll.
    imu->pitch = ALPHA * (imu->pitch + (imu->gyro_y * dt)) + (1.0f - ALPHA) * accel_pitch;
    imu->roll  = ALPHA * (imu->roll  + (imu->gyro_x * dt)) + (1.0f - ALPHA) * accel_roll;
}
