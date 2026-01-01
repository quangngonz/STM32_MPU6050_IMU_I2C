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
    /* Initialize i2c1 */
    if (HAL_I2C_Init(&hi2c1) == HAL_OK)
    {
        return 1;
    }
    return 0;
}
