#include "imu.h"


#define MPU6050_ADDR_BASE 0x68
// HAL requires the 7-bit address to be shifted left by 1 bit
#define MPU6050_I2C_ADDR (MPU6050_ADDR_BASE << 1) 

#define REGISTER_WHO_AM_I 0x75
#define REGISTER_POWER_MANAGEMENT_1 0x6B
#define REGISTER_DATA_START 0x3B

I2C_HandleTypeDef hi2c1;


void HAL_I2C_MspInit(I2C_HandleTypeDef* i2cHandle) { // Called by HAL
  if (i2cHandle->Instance == I2C1) {
    GPIO_InitTypeDef GPIO_InitStruct = {0}; // All to 0

    // Turn on GPIOB and I2C1 clocks
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_I2C1_CLK_ENABLE();

    // Put PB6 on SCL and PB7 on SDA for alternate function with the IMU
    GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7; // hehe 6 7
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH; // I mean, why not
    GPIO_InitStruct.Alternate = GPIO_AF4_I2C1; // From the lovely diagram on RM pg 178
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  }
}


static void I2C_Config(void) {
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000; // 100kHz
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0; // Master
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

  HAL_I2C_Init(&hi2c1); // This calls my HAL_I2C_MspInit inside
}

// 1 = success, 2 = communication error, 3 = wrong ID failure
uint8_t IMU_Init(void) {
  HAL_Delay(100); // Give it time to figure out it's shit
  I2C_Config();

  // Read the who am I register to check status
  uint8_t check_id;
  HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c1, MPU6050_I2C_ADDR, REGISTER_WHO_AM_I, 1, &check_id, I2C_MEMADD_SIZE_8BIT, 100);
  // The I2C_MEMADD_SIZE_8BIT is just 1, but whatever

  if (status != HAL_OK) {
    return 2; // Error 2: The device didn't respond at all (Wiring/Power)
  }

  if (check_id != MPU6050_ADDR_BASE) {
    return 3; // Error 3: Device responded, but WHO_AM_I is wrong
  }

  // Wake it up if working
  uint8_t wake_data = 0x00;
  HAL_I2C_Mem_Write(&hi2c1, MPU6050_I2C_ADDR, REGISTER_POWER_MANAGEMENT_1, 1, &wake_data, 1, 100);

  return 1; // init good
}


// Designed to run at the start to calculate static error
void IMU_Calibrate(IMU_State_t *imu) {
  long ax_sum = 0, ay_sum = 0, az_sum = 0;
  long gx_sum = 0, gy_sum = 0, gz_sum = 0;
  const int samples = 500;

  for (int i = 0; i < samples; i++) {
    IMU_Update(imu); // Pulls raw data into the struct
    ax_sum += imu->accel_x_raw;
    ay_sum += imu->accel_y_raw;
    az_sum += imu->accel_z_raw;
    gx_sum += imu->gyro_x_raw;
    gy_sum += imu->gyro_y_raw;
    gz_sum += imu->gyro_z_raw;
    HAL_Delay(2); 
  }

  imu->ax_offset = ax_sum / samples;
  imu->ay_offset = ay_sum / samples;
  // Z-axis feels 1g (16384) when flat. The offset is the difference from 16384.
  imu->az_offset = (az_sum / samples) - 16384; 

  imu->gx_offset = gx_sum / samples;
  imu->gy_offset = gy_sum / samples;
  imu->gz_offset = gz_sum / samples;
}


void IMU_Update(IMU_State_t *imu) {
  uint8_t buffer[14];
  HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c1, MPU6050_I2C_ADDR, 0x3B, 1, buffer, 14, 100);

  if (status == HAL_OK) {
    // 1. Extract Raw
    imu->accel_x_raw = (buffer[0] << 8) | buffer[1];
    imu->accel_y_raw = (buffer[2] << 8) | buffer[3];
    imu->accel_z_raw = (buffer[4] << 8) | buffer[5];
    imu->gyro_x_raw = (buffer[8] << 8) | buffer[9];
    imu->gyro_y_raw = (buffer[10] << 8) | buffer[11];
    imu->gyro_z_raw = (buffer[12] << 8) | buffer[13];

    // 2. Apply Calibration Offsets and Scale to Physical Units
    imu->accel_x = (float)(imu->accel_x_raw - imu->ax_offset) / 16384.0f;
    imu->accel_y = (float)(imu->accel_y_raw - imu->ay_offset) / 16384.0f;
    imu->accel_z = (float)(imu->accel_z_raw - imu->az_offset) / 16384.0f;

    imu->gyro_x = (float)(imu->gyro_x_raw - imu->gx_offset) / 131.0f;
    imu->gyro_y = (float)(imu->gyro_y_raw - imu->gy_offset) / 131.0f;
    imu->gyro_z = (float)(imu->gyro_z_raw - imu->gz_offset) / 131.0f;
  }
}
