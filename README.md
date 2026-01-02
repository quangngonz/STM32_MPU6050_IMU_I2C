# STM32 MPU6050 IMU Interface

A simple project to interface an STM32F1 microcontroller with an MPU6050 6-axis Accelerometer/Gyroscope using I2C.

## Features

- **I2C Communication**: Reads raw sensor data via I2C1.
- **Sensor Calibration**: automatically calibrates gyroscope offsets on startup (approx. 5 seconds).
- **Angle Estimation**: Uses a Complementary Filter (98% Gyro, 2% Accel) to calculate Roll and Pitch angles.
- **Status LED**:
  - **On**: Initialization successful / Running.
  - **Off**: Initialization failed.
  - **Flash (3x)**: Calibration complete.

## How it Works

1. **Init**: Initializes HAL, GPIO, and I2C.
2. **Setup**: Wakes up MPU6050 and configures ranges (Gyro ±250°/s, Accel ±2g).
3. **Calibrate**: Samples gyroscope 1000 times to determine zero-offset.
4. **Loop**: Continuously reads sensor data, calculates `dt`, and updates roll/pitch angles.

## Hardware Required

- STM32F103 Development Board
- MPU6050 Module
- I2C connections (SCL/SDA)

## Pinout Configuration - MPU6050 to STM32F1

- **I2C1_SCL**: PB6
- **I2C1_SDA**: PB7
- **AD0**: GND (I2C Address 0x68)
- **VCC**: 3.3V
- **GND**: GND

## Dependencies

- STM32Cube HAL
