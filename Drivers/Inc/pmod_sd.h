/**
  ******************************************************************************
  * @file    pmod_sd.h
  * @brief   PMOD micro-SD Card Driver Header File
  *          Basic file operations for SD card logging
  ******************************************************************************
  */

#ifndef __PMOD_SD_H
#define __PMOD_SD_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Exported types ------------------------------------------------------------*/
typedef enum {
  SD_STATUS_OK = 0,
  SD_STATUS_ERROR,
  SD_STATUS_NOT_PRESENT,
  SD_STATUS_INIT_FAILED
} SD_StatusTypeDef;

/* Exported constants --------------------------------------------------------*/
#define SD_LOG_FILENAME  "log.txt"
#define SD_LOG_MAX_SIZE  1024

/* Exported macro ------------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
HAL_StatusTypeDef PMOD_SD_Init(void);
SD_StatusTypeDef PMOD_SD_GetStatus(void);
HAL_StatusTypeDef PMOD_SD_LogEvent(const char* event_str);
HAL_StatusTypeDef PMOD_SD_LogButtonPress(uint8_t button_num, uint32_t timestamp);

#ifdef __cplusplus
}
#endif

#endif /* __PMOD_SD_H */

