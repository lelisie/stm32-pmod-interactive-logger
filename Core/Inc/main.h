/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "pmod_button.h"
#include "pmod_led.h"
#include "pmod_sd.h"
#include "pmod_ble.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
typedef enum {
  LED_PATTERN_OFF = 0,
  LED_PATTERN_ALL_ON,
  LED_PATTERN_BINARY_COUNT,
  LED_PATTERN_KNIGHT_RIDER,
  LED_PATTERN_BLINK_ALL,
  LED_PATTERN_COUNT
} LED_PatternTypeDef;

typedef enum {
  SYSTEM_STATE_NORMAL = 0,
  SYSTEM_STATE_LOGGING_DISABLED,
  SYSTEM_STATE_SD_ERROR,
  SYSTEM_STATE_BLE_ERROR
} System_StateTypeDef;
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
#define BUTTON_POLL_INTERVAL_MS  50
#define LED_UPDATE_INTERVAL_MS   100
#define BLE_CHECK_INTERVAL_MS    20
/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
void SystemClock_Config(void);
void MX_GPIO_Init(void);
void MX_SPI1_Init(void);
void MX_USART2_Init(void);
void MX_RTC_Init(void);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

