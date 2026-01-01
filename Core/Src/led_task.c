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
static volatile uint32_t prev_led_time = 0;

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

/**
  * @brief  LED task process - checks timing and runs task if needed
  * @retval None
  */
void LED_Task_Process(void)
{
    if ((HAL_GetTick() - prev_led_time) >= 500)
    {
        prev_led_time = HAL_GetTick();
        LED_Task_Run();
    }
}
