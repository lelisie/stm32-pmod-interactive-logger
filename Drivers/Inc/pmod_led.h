/**
  ******************************************************************************
  * @file    pmod_led.h
  * @brief   PMOD LED Driver Header File
  *          Controls PMOD LED module with 8 LEDs
  ******************************************************************************
  */

#ifndef __PMOD_LED_H
#define __PMOD_LED_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Exported types ------------------------------------------------------------*/
typedef enum {
  LED_1 = 0,
  LED_2,
  LED_3,
  LED_4,
  LED_5,
  LED_6,
  LED_7,
  LED_8,
  LED_COUNT
} LED_TypeDef;

/* Exported constants --------------------------------------------------------*/

/* Exported macro ------------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
HAL_StatusTypeDef PMOD_LED_Init(void);
void PMOD_LED_Set(LED_TypeDef led, uint8_t state);
void PMOD_LED_Toggle(LED_TypeDef led);
void PMOD_LED_AllOff(void);
void PMOD_LED_AllOn(void);
void PMOD_LED_SetValue(uint8_t value);  // Set all LEDs based on 8-bit value
uint8_t PMOD_LED_GetValue(void);         // Get current LED state as 8-bit value

#ifdef __cplusplus
}
#endif

#endif /* __PMOD_LED_H */

