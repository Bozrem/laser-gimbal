#pragma once
#include "imu.h"

// Applies trigonometry and the Complementary Filter to calculate exact angles
void Math_UpdateAngles(IMU_State_t *imu, float dt);
