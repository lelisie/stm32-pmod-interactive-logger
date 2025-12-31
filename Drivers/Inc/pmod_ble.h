/**
  ******************************************************************************
  * @file    pmod_ble.h
  * @brief   PMOD BLE Driver Header File
  *          Basic BLE communication functions
  ******************************************************************************
  */

#ifndef __PMOD_BLE_H
#define __PMOD_BLE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Exported types ------------------------------------------------------------*/
typedef enum {
  BLE_STATUS_OK = 0,
  BLE_STATUS_ERROR,
  BLE_STATUS_NOT_CONNECTED,
  BLE_STATUS_INIT_FAILED
} BLE_StatusTypeDef;

/* Exported constants --------------------------------------------------------*/
#define BLE_RX_BUFFER_SIZE  64
#define BLE_TX_BUFFER_SIZE  64
#define BLE_CMD_MAX_LEN     32

/* Exported macro ------------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
HAL_StatusTypeDef PMOD_BLE_Init(void);
BLE_StatusTypeDef PMOD_BLE_GetStatus(void);
HAL_StatusTypeDef PMOD_BLE_SendString(const char* str);
uint8_t PMOD_BLE_ReceiveChar(uint8_t* data);
HAL_StatusTypeDef PMOD_BLE_ProcessCommands(void);  // Call periodically

#ifdef __cplusplus
}
#endif

#endif /* __PMOD_BLE_H */

