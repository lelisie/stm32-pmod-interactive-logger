/**
  ******************************************************************************
  * @file    pmod_button.h
  * @brief   PMOD Button Driver Header File
  *          Controls PMOD Button module with 4 buttons
  ******************************************************************************
  */

#ifndef __PMOD_BUTTON_H
#define __PMOD_BUTTON_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Exported types ------------------------------------------------------------*/
typedef enum {
  BUTTON_1 = 0,
  BUTTON_2,
  BUTTON_3,
  BUTTON_4,
  BUTTON_COUNT
} Button_TypeDef;

typedef enum {
  BUTTON_RELEASED = 0,
  BUTTON_PRESSED
} Button_StateTypeDef;

/* Exported constants --------------------------------------------------------*/
#define BUTTON_DEBOUNCE_TIME_MS  20

/* Exported macro ------------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
HAL_StatusTypeDef PMOD_BUTTON_Init(void);
Button_StateTypeDef PMOD_BUTTON_Read(Button_TypeDef button);
uint8_t PMOD_BUTTON_IsPressed(Button_TypeDef button);
uint8_t PMOD_BUTTON_IsReleased(Button_TypeDef button);
void PMOD_BUTTON_Update(void);  // Call periodically for debouncing

#ifdef __cplusplus
}
#endif

#endif /* __PMOD_BUTTON_H */

