/**
  ******************************************************************************
  * @file    pmod_led.c
  * @brief   PMOD LED Driver Implementation
  *          Assumes LEDs are connected to GPIO pins
  *          LEDs are active HIGH (1 = ON, 0 = OFF)
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "pmod_led.h"

/* Private typedef -----------------------------------------------------------*/

/* Private defines -----------------------------------------------------------*/
// TODO: Update these pin definitions based on your PMOD connection
// Example assumes PMOD LED on PMOD connector B (PB0-PB7)
#define LED1_PORT   GPIOB
#define LED1_PIN    GPIO_PIN_0
#define LED2_PORT   GPIOB
#define LED2_PIN    GPIO_PIN_1
#define LED3_PORT   GPIOB
#define LED3_PIN    GPIO_PIN_2
#define LED4_PORT   GPIOB
#define LED4_PIN    GPIO_PIN_3
#define LED5_PORT   GPIOB
#define LED5_PIN    GPIO_PIN_4
#define LED6_PORT   GPIOB
#define LED6_PIN    GPIO_PIN_5
#define LED7_PORT   GPIOB
#define LED7_PIN    GPIO_PIN_6
#define LED8_PORT   GPIOB
#define LED8_PIN    GPIO_PIN_7

/* Private variables ---------------------------------------------------------*/
static GPIO_TypeDef* led_ports[LED_COUNT];
static uint16_t led_pins[LED_COUNT];
static uint8_t led_state = 0x00;  // Current LED state

/* Private function prototypes -----------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Initialize PMOD LED module
  * @retval HAL Status
  */
HAL_StatusTypeDef PMOD_LED_Init(void)
{
  // Initialize LED port and pin arrays
  led_ports[LED_1] = LED1_PORT;
  led_pins[LED_1] = LED1_PIN;
  led_ports[LED_2] = LED2_PORT;
  led_pins[LED_2] = LED2_PIN;
  led_ports[LED_3] = LED3_PORT;
  led_pins[LED_3] = LED3_PIN;
  led_ports[LED_4] = LED4_PORT;
  led_pins[LED_4] = LED4_PIN;
  led_ports[LED_5] = LED5_PORT;
  led_pins[LED_5] = LED5_PIN;
  led_ports[LED_6] = LED6_PORT;
  led_pins[LED_6] = LED6_PIN;
  led_ports[LED_7] = LED7_PORT;
  led_pins[LED_7] = LED7_PIN;
  led_ports[LED_8] = LED8_PORT;
  led_pins[LED_8] = LED8_PIN;

  // Turn off all LEDs initially
  PMOD_LED_AllOff();

  return HAL_OK;
}

/**
  * @brief  Set LED state
  * @param  led: LED to control (LED_1 to LED_8)
  * @param  state: 1 = ON, 0 = OFF
  */
void PMOD_LED_Set(LED_TypeDef led, uint8_t state)
{
  if (led >= LED_COUNT) {
    return;
  }

  GPIO_PinState pin_state = (state) ? GPIO_PIN_SET : GPIO_PIN_RESET;
  HAL_GPIO_WritePin(led_ports[led], led_pins[led], pin_state);

  // Update internal state
  if (state) {
    led_state |= (1 << led);
  } else {
    led_state &= ~(1 << led);
  }
}

/**
  * @brief  Toggle LED state
  * @param  led: LED to toggle
  */
void PMOD_LED_Toggle(LED_TypeDef led)
{
  if (led >= LED_COUNT) {
    return;
  }

  HAL_GPIO_TogglePin(led_ports[led], led_pins[led]);

  // Update internal state
  led_state ^= (1 << led);
}

/**
  * @brief  Turn off all LEDs
  */
void PMOD_LED_AllOff(void)
{
  for (int i = 0; i < LED_COUNT; i++) {
    HAL_GPIO_WritePin(led_ports[i], led_pins[i], GPIO_PIN_RESET);
  }
  led_state = 0x00;
}

/**
  * @brief  Turn on all LEDs
  */
void PMOD_LED_AllOn(void)
{
  for (int i = 0; i < LED_COUNT; i++) {
    HAL_GPIO_WritePin(led_ports[i], led_pins[i], GPIO_PIN_SET);
  }
  led_state = 0xFF;
}

/**
  * @brief  Set all LEDs based on 8-bit value
  * @param  value: 8-bit value where bit 0 = LED_1, bit 7 = LED_8
  */
void PMOD_LED_SetValue(uint8_t value)
{
  for (int i = 0; i < LED_COUNT; i++) {
    uint8_t state = (value >> i) & 0x01;
    PMOD_LED_Set((LED_TypeDef)i, state);
  }
}

/**
  * @brief  Get current LED state as 8-bit value
  * @retval 8-bit value representing LED states
  */
uint8_t PMOD_LED_GetValue(void)
{
  return led_state;
}

