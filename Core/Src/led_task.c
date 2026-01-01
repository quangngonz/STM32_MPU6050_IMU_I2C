/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : led_task.c
  * @brief          : LED task implementation
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "led_task.h"
#include "gpio.h"

/* Private variables ---------------------------------------------------------*/
/* Variable visible to debugger: increments every second */
volatile uint32_t inspect_counter = 0;

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  LED task main loop
  * @retval None
  */
void LED_Task_Run(void)
{
    HAL_GPIO_TogglePin(LED_PIN_GPIO_Port, LED_PIN_Pin);
    inspect_counter++;
    HAL_Delay(500);
}
