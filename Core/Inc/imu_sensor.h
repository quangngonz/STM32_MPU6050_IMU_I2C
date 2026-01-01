/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : imu_sensor.h
  * @brief          : Header for imu_sensor.c file.
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __IMU_SENSOR_H
#define __IMU_SENSOR_H

#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported types ------------------------------------------------------------*/
typedef struct {
    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
    int16_t temp;
} IMU_Data;

/* Exported constants --------------------------------------------------------*/
#define MPU6050_ADDR (0x68 << 1) // 1101000 shifted left

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
int IMU_Sensor_Init(void);
IMU_Data IMU_Sensor_ReadData();

#ifdef __cplusplus
}
#endif

#endif /* __IMU_SENSOR_H */
