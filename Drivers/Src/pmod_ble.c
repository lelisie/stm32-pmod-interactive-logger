/**
  ******************************************************************************
  * @file    pmod_ble.c
  * @brief   PMOD BLE Driver Implementation
  *          Assumes BLE module uses UART interface
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "pmod_ble.h"
#include <string.h>

/* Private typedef -----------------------------------------------------------*/

/* Private defines -----------------------------------------------------------*/
// BLE module typically uses UART2 (USART2)
extern UART_HandleTypeDef huart2;

/* Private variables ---------------------------------------------------------*/
static BLE_StatusTypeDef ble_status = BLE_STATUS_ERROR;
static uint8_t rx_buffer[BLE_RX_BUFFER_SIZE];
static uint8_t rx_index = 0;
static char command_buffer[BLE_CMD_MAX_LEN];

/* Private function prototypes -----------------------------------------------*/
static void BLE_ParseCommand(const char* cmd);
static HAL_StatusTypeDef BLE_SendResponse(const char* response);

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Initialize PMOD BLE module
  * @retval HAL Status
  */
HAL_StatusTypeDef PMOD_BLE_Init(void)
{
  // TODO: Configure UART interface for BLE module
  // This should be done in MX_USART2_Init() called from main.c
  
  // TODO: Send BLE initialization commands (e.g., AT commands)
  // Example: "AT\r\n" to check communication
  
  // TODO: Start UART receive in interrupt mode
  // HAL_UART_Receive_IT(&huart2, &rx_buffer[0], 1);

  ble_status = BLE_STATUS_OK;
  return HAL_OK;
}

/**
  * @brief  Get BLE module status
  * @retval BLE status
  */
BLE_StatusTypeDef PMOD_BLE_GetStatus(void)
{
  return ble_status;
}

/**
  * @brief  Send string via BLE
  * @param  str: String to send
  * @retval HAL Status
  */
HAL_StatusTypeDef PMOD_BLE_SendString(const char* str)
{
  if (ble_status != BLE_STATUS_OK) {
    return HAL_ERROR;
  }

  uint16_t len = strlen(str);
  if (HAL_UART_Transmit(&huart2, (uint8_t*)str, len, 1000) == HAL_OK) {
    return HAL_OK;
  }

  return HAL_ERROR;
}

/**
  * @brief  Receive character from BLE (non-blocking)
  * @param  data: Pointer to store received data
  * @retval 1 if data available, 0 otherwise
  */
uint8_t PMOD_BLE_ReceiveChar(uint8_t* data)
{
  // TODO: Implement UART receive with interrupt or DMA
  // For now, use polling (non-blocking)
  if (HAL_UART_Receive(&huart2, data, 1, 0) == HAL_OK) {
    return 1;
  }
  return 0;
}

/**
  * @brief  Process incoming BLE commands
  *         Call this function periodically in main loop
  * @retval HAL Status
  */
HAL_StatusTypeDef PMOD_BLE_ProcessCommands(void)
{
  uint8_t ch;
  
  // Read characters until newline or buffer full
  while (PMOD_BLE_ReceiveChar(&ch) && rx_index < (BLE_RX_BUFFER_SIZE - 1)) {
    if (ch == '\r' || ch == '\n') {
      // End of command
      rx_buffer[rx_index] = '\0';
      if (rx_index > 0) {
        BLE_ParseCommand((char*)rx_buffer);
      }
      rx_index = 0;
    } else if (ch >= 32 && ch < 127) {  // Printable characters
      rx_buffer[rx_index++] = ch;
    }
  }

  return HAL_OK;
}

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Parse received BLE command
  * @param  cmd: Command string
  */
static void BLE_ParseCommand(const char* cmd)
{
  // Copy command to buffer for parsing
  strncpy(command_buffer, cmd, BLE_CMD_MAX_LEN - 1);
  command_buffer[BLE_CMD_MAX_LEN - 1] = '\0';

  // Parse commands (externally defined handler)
  // Commands: STATUS, PATTERN:X, LED:X:ON/OFF, LOG:ON/OFF
  // This function will be extended in main.c or a command handler module
  (void)command_buffer;  // Suppress unused warning
}

/**
  * @brief  Send response via BLE
  * @param  response: Response string
  * @retval HAL Status
  */
static HAL_StatusTypeDef BLE_SendResponse(const char* response)
{
  return PMOD_BLE_SendString(response);
}

