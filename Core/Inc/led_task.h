/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : led_task.h
  * @brief          : Header for led_task.c file.
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __LED_TASK_H
#define __LED_TASK_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported variables --------------------------------------------------------*/
extern volatile uint32_t inspect_counter;

/* Exported functions prototypes ---------------------------------------------*/
void LED_ON(void);
void LED_OFF(void);
void LED_Task_Run(void);

void LED_Task_Process(void);
void LED_Flash(uint8_t times, uint16_t on_duration_ms, uint16_t off_duration_ms);

#ifdef __cplusplus
}
#endif

#endif /* __LED_TASK_H */
