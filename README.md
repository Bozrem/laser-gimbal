# STM32 Active Stabilizaiton Laser Gimbal
![Project Working Gif](./openLoopMountWorking.gif)

## Overview
I did this project to acquaint myself with embedded C and device interaction. This project uses I2C to connect and read data from an MPU6050 IMU. This data is processed, and the resulting angle change is sent over to a servo to keep the laser attached trained on the same position.

## Architecture
For effective abstraction, the project is separated into three distinct modules
### Hardware Layer
- Bare metal configuration of hardware timers for servo PWM
- HAL I2C Initialization and reading
### Data Layer
- Bit shifting of IMU data
- Scaling into G forces and degrees per second
### Math Layer
- Hardware agnostic
- Trigonometry to calculate pitch and roll from IMU data
- Complementary filter to determine needed change
