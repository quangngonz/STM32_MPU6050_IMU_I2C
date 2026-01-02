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
#include <math.h>

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/
#define RAD_TO_DEG 57.2957795f

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static float angle_roll = 0.0f;   // Roll angle (rotation around X-axis)
static float angle_pitch = 0.0f;  // Pitch angle (rotation around Y-axis)
static uint32_t last_tick = 0;    // For dt calculation

// Gyroscope calibration offsets
static float gyro_x_offset = 0.0f;
static float gyro_y_offset = 0.0f;
static float gyro_z_offset = 0.0f;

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
    // Writing 0x00 sets range to +/- 250 degrees/s
    data = 0x00;
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 27, 1, &data, 1, 100);

    // 4. Set Accelerometer configuration (Register 28)
    // Writing 0x00 sets range to +/- 2g
    data = 0x00;
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 28, 1, &data, 1, 100);

    // Initialize timer for complementary filter
    last_tick = HAL_GetTick();

    return 1;
}

/**
  * @brief  Calibrate gyroscope by measuring offsets while sensor is still
  * @note   Sensor must be completely stationary during calibration
  * @retval None
  */
void IMU_Sensor_Calibrate(void)
{   
    // TODO: Fix calibration method
    const int num_samples = 1000;  // Number of samples for calibration
    float gyro_x_sum = 0.0f;
    float gyro_y_sum = 0.0f;
    float gyro_z_sum = 0.0f;
    
    // Collect samples
    for (int i = 0; i < num_samples; i++)
    {
        uint8_t data[14];
        
        // Read sensor data
        if (HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, 59, 1, data, 14, 100) == HAL_OK)
        {
            // Extract raw gyro values
            int16_t gyro_x_raw = (int16_t)((data[8] << 8) | data[9]);
            int16_t gyro_y_raw = (int16_t)((data[10] << 8) | data[11]);
            int16_t gyro_z_raw = (int16_t)((data[12] << 8) | data[13]);
            
            // Convert to °/s and accumulate
            gyro_x_sum += gyro_x_raw / 131.0f;
            gyro_y_sum += gyro_y_raw / 131.0f;
            gyro_z_sum += gyro_z_raw / 131.0f;
        }
        
        HAL_Delay(5);  // Small delay between samples
    }
    
    // Calculate average offsets
    gyro_x_offset = gyro_x_sum / num_samples;
    gyro_y_offset = gyro_y_sum / num_samples;
    gyro_z_offset = gyro_z_sum / num_samples;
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

        // Convert to proper units
        // Temperature in °C
        imu_raw.temp = ((int16_t) imu_raw.temp / 340.0f) + 36.53f;
        
        // Acceleration in g (range ±2g, sensitivity 16384 LSB/g)
        imu_raw.accel_x = imu_raw.accel_x / 16384.0f;
        imu_raw.accel_y = imu_raw.accel_y / 16384.0f;
        imu_raw.accel_z = imu_raw.accel_z / 16384.0f;

        // Angular velocity in °/s (range ±250°/s, sensitivity 131 LSB/(°/s))
        imu_raw.gyro_x = (imu_raw.gyro_x / 131.0f) - gyro_x_offset;
        imu_raw.gyro_y = (imu_raw.gyro_y / 131.0f) - gyro_y_offset;
        imu_raw.gyro_z = (imu_raw.gyro_z / 131.0f) - gyro_z_offset;
    }
    else
    {
        // Reset structure to 0 if read fails
        imu_raw = (IMU_Data){0};
    }

    return imu_raw;
}

/**
  * @brief  Update roll and pitch angles using complementary filter
  * @retval None
  */
void IMU_Sensor_UpdateAngles(void)
{
    IMU_Data imu_data = IMU_Sensor_ReadData();
    
    // Check if reading was successful
    if (imu_data.accel_x == 0 && imu_data.accel_y == 0 && 
        imu_data.accel_z == 0 && imu_data.gyro_x == 0 && 
        imu_data.gyro_y == 0 && imu_data.gyro_z == 0)
    {
        return; // Skip update on error
    }
    
    // Calculate dt in seconds
    uint32_t current_tick = HAL_GetTick();
    float dt = (current_tick - last_tick) / 1000.0f;
    last_tick = current_tick;
    
    // Calculate angles from accelerometer (in degrees)
    float accel_angle_roll = atan2f(imu_data.accel_y, 
                                    sqrtf(imu_data.accel_x * imu_data.accel_x + 
                                          imu_data.accel_z * imu_data.accel_z)) * RAD_TO_DEG;
    float accel_angle_pitch = atan2f(-imu_data.accel_x, 
                                     sqrtf(imu_data.accel_y * imu_data.accel_y + 
                                           imu_data.accel_z * imu_data.accel_z)) * RAD_TO_DEG;
    
    // Complementary filter: 98% gyro, 2% accel
    angle_roll = 0.98f * (angle_roll + imu_data.gyro_x * dt) + 0.02f * accel_angle_roll;
    angle_pitch = 0.98f * (angle_pitch + imu_data.gyro_y * dt) + 0.02f * accel_angle_pitch;
}

/**
  * @brief  Get current roll angle
  * @retval Roll angle in degrees
  */
float IMU_Sensor_GetRoll(void)
{
    return angle_roll;
}

/**
  * @brief  Get current pitch angle
  * @retval Pitch angle in degrees
  */
float IMU_Sensor_GetPitch(void)
{
    return angle_pitch;
}
