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
 * @brief LED ON
 * @retval None
 */
void LED_ON(void)
{
    HAL_GPIO_WritePin(LED_PIN_GPIO_Port, LED_PIN_Pin, GPIO_PIN_SET);
}

/**
  * @brief  LED OFF
  * @retval None
  */
void LED_OFF(void){
    HAL_GPIO_WritePin(LED_PIN_GPIO_Port, LED_PIN_Pin, GPIO_PIN_RESET);
}

/**
  * @brief  LED task main loop
  * @retval None
  */
void LED_Task_Run(void)
{
    HAL_GPIO_TogglePin(LED_PIN_GPIO_Port, LED_PIN_Pin);
    inspect_counter++;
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

/**
  * @brief  Flash LED a specified number of times
  * @param  times: Number of flashes
  * @param  on_duration_ms: Duration LED stays ON in milliseconds
  * @param  off_duration_ms: Duration LED stays OFF in milliseconds
  * @retval None
  */
void LED_Flash(uint8_t times, uint16_t on_duration_ms, uint16_t off_duration_ms)
{
    for (uint8_t i = 0; i < times; i++)
    {
        HAL_GPIO_WritePin(LED_PIN_GPIO_Port, LED_PIN_Pin, GPIO_PIN_SET);
        HAL_Delay(on_duration_ms);
        HAL_GPIO_WritePin(LED_PIN_GPIO_Port, LED_PIN_Pin, GPIO_PIN_RESET);
        HAL_Delay(off_duration_ms);
    }
}
