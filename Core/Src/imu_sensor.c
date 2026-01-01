/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : imu_sensor.c
  * @brief          : IMU sensor implementation
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "imu_sensor.h"
#include "i2c.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initialize the IMU sensor
  * @retval 1 on success, 0 on failure
  */
int IMU_Sensor_Init(void)
{
    uint8_t data;

   // 1. Check if device is ready
    if (HAL_I2C_IsDeviceReady(&hi2c1, MPU6050_ADDR, 1, 100) != HAL_OK)
    {
        return 0;
    }

    // 2. Wake the sensor up (Write 0 to Power Management 1 register 107)
    data = 0;
    if (HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 107, 1, &data, 1, 100) != HAL_OK)
    {
        return 0;
    }

    // 3. Set Gyroscope configuration (Register 27)
    // Writing 0x08 (00001000) sets range to +/- 500 degrees/s
    data = 0x08;
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 27, 1, &data, 1, 100);

    // 4. Set Accelerometer configuration (Register 28)
    // Writing 0x08 (00001000) sets range to +/- 4g
    data = 0x08;
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 28, 1, &data, 1, 100);

    return 1;
}

/**
  * @brief  Read Accel, Gyro, and Temp data
  * @retval IMU_Data structure containing raw values
  */
IMU_Data IMU_Sensor_ReadData(void)
{
    IMU_Data imu_raw;
    uint8_t data[14];

    // Read 14 bytes starting from ACCEL_XOUT_H (Register 59)
    // Register 59 to 64: Accel X, Y, Z
    // Register 65 to 66: Temp
    // Register 67 to 72: Gyro X, Y, Z
    if (HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, 59, 1, data, 14, 100) == HAL_OK)
    {
        // Combine High and Low bytes
        imu_raw.accel_x = (int16_t)((data[0] << 8) | data[1]);
        imu_raw.accel_y = (int16_t)((data[2] << 8) | data[3]);
        imu_raw.accel_z = (int16_t)((data[4] << 8) | data[5]);
        
        imu_raw.temp    = (int16_t)((data[6] << 8) | data[7]);
        
        imu_raw.gyro_x  = (int16_t)((data[8] << 8) | data[9]);
        imu_raw.gyro_y  = (int16_t)((data[10] << 8) | data[11]);
        imu_raw.gyro_z  = (int16_t)((data[12] << 8) | data[13]);
    }
    else
    {
        // Reset structure to 0 if read fails
        imu_raw = (IMU_Data){0};
    }

    return imu_raw;
}
