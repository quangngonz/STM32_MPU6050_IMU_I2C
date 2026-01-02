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
    float accel_x;  // Acceleration in g
    float accel_y;
    float accel_z;
    float gyro_x;   // Angular velocity in °/s
    float gyro_y;
    float gyro_z;
    float temp;     // Temperature in °C
} IMU_Data;

typedef struct {
    float roll;   
    float pitch;
} IMU_Angles;

/* Exported constants --------------------------------------------------------*/
#define MPU6050_ADDR (0x68 << 1) // 1101000 shifted left

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
int IMU_Sensor_Init(void);
void IMU_Sensor_Calibrate(void);
IMU_Data IMU_Sensor_ReadData(void);
void IMU_Sensor_UpdateAngles(void);
float IMU_Sensor_GetRoll(void);
float IMU_Sensor_GetPitch(void);

#ifdef __cplusplus
}
#endif

#endif /* __IMU_SENSOR_H */
