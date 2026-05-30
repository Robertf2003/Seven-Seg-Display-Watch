/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
extern RTC_HandleTypeDef hrtc;

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Cathode_2_TIME_Pin GPIO_PIN_0
#define Cathode_2_TIME_GPIO_Port GPIOA
#define Cathode_1_YEAR_Pin GPIO_PIN_1
#define Cathode_1_YEAR_GPIO_Port GPIOA
#define VCP_TX_Pin GPIO_PIN_2
#define VCP_TX_GPIO_Port GPIOA
#define Cathode_2_YEAR_Pin GPIO_PIN_3
#define Cathode_2_YEAR_GPIO_Port GPIOA
#define Cathode_3_YEAR_Pin GPIO_PIN_4
#define Cathode_3_YEAR_GPIO_Port GPIOA
#define Cathode_4_YEAR_Pin GPIO_PIN_5
#define Cathode_4_YEAR_GPIO_Port GPIOA
#define Cathode_4_TIME_Pin GPIO_PIN_6
#define Cathode_4_TIME_GPIO_Port GPIOA
#define Cathode_3_TIME_Pin GPIO_PIN_7
#define Cathode_3_TIME_GPIO_Port GPIOA
#define Cathode_4_MMDD_Pin GPIO_PIN_0
#define Cathode_4_MMDD_GPIO_Port GPIOB
#define Cathode_1_MMDD_Pin GPIO_PIN_1
#define Cathode_1_MMDD_GPIO_Port GPIOB
#define MC14511_A_PIN_Pin GPIO_PIN_8
#define MC14511_A_PIN_GPIO_Port GPIOA
#define MC14511_D_PIN_Pin GPIO_PIN_11
#define MC14511_D_PIN_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define VCP_RX_Pin GPIO_PIN_15
#define VCP_RX_GPIO_Port GPIOA
#define Cathode_1_TIME_Pin GPIO_PIN_3
#define Cathode_1_TIME_GPIO_Port GPIOB
#define MC14511_B_PIN_Pin GPIO_PIN_4
#define MC14511_B_PIN_GPIO_Port GPIOB
#define MC14511_C_PIN_Pin GPIO_PIN_5
#define MC14511_C_PIN_GPIO_Port GPIOB
#define Cathode_2_MMDD_Pin GPIO_PIN_6
#define Cathode_2_MMDD_GPIO_Port GPIOB
#define Cathode_3_MMDD_Pin GPIO_PIN_7
#define Cathode_3_MMDD_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
