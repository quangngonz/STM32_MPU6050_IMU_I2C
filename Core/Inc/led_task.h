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
void LED_Task_Run(void);
void LED_Task_Process(void);

#ifdef __cplusplus
}
#endif

#endif /* __LED_TASK_H */
