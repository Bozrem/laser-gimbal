# STM32 Active Stabilizaiton Laser Gimbal
![Project Working Gif](./openLoopMountWorking.gif)

## Overview
This project was built to help me learn embedded C, bare-metal microcontroller interaction, and I2C. It actively stabilizes a single-axis gimbal, automatically counteracting physical tilt to maintain a (mostly) perfectly level target. The system operates in a continuous loop by polling raw I2C sensor data, fusing it through a complementary filter to calculate absolute orientation, and driving a servo motor via bare-metal PWM timers to cancel out the error.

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

## Hardware Information
- Microcontroller - NUCLEO-F446RE
- Chip - STM32
- IMU - MPU6050
- Servo - SG90 micro servo
- 5V Laser diode
