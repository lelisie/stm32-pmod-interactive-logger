/**
  ******************************************************************************
  * @file    pmod_button.c
  * @brief   PMOD Button Driver Implementation
  *          Assumes buttons are connected to GPIO pins with pull-up configuration
  *          Buttons are active LOW (pressed = 0, released = 1)
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "pmod_button.h"

/* Private typedef -----------------------------------------------------------*/
typedef struct {
  GPIO_TypeDef* port;
  uint16_t pin;
  Button_StateTypeDef current_state;
  Button_StateTypeDef last_state;
  uint32_t last_change_time;
  uint8_t debounce_flag;
} Button_HandleTypeDef;

/* Private defines -----------------------------------------------------------*/
// TODO: Update these pin definitions based on your PMOD connection
// Example assumes PMOD Button on PMOD connector A (PA0-PA7)
#define BUTTON1_PORT   GPIOA
#define BUTTON1_PIN    GPIO_PIN_0
#define BUTTON2_PORT   GPIOA
#define BUTTON2_PIN    GPIO_PIN_1
#define BUTTON3_PORT   GPIOA
#define BUTTON3_PIN    GPIO_PIN_2
#define BUTTON4_PORT   GPIOA
#define BUTTON4_PIN    GPIO_PIN_3

/* Private variables ---------------------------------------------------------*/
static Button_HandleTypeDef button_handles[BUTTON_COUNT];
extern uint32_t HAL_GetTick(void);

/* Private function prototypes -----------------------------------------------*/
static void Button_Debounce(Button_HandleTypeDef* handle);

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Initialize PMOD Button module
  * @retval HAL Status
  */
HAL_StatusTypeDef PMOD_BUTTON_Init(void)
{
  // Initialize button handle structures
  button_handles[BUTTON_1].port = BUTTON1_PORT;
  button_handles[BUTTON_1].pin = BUTTON1_PIN;
  button_handles[BUTTON_1].current_state = BUTTON_RELEASED;
  button_handles[BUTTON_1].last_state = BUTTON_RELEASED;
  button_handles[BUTTON_1].last_change_time = 0;
  button_handles[BUTTON_1].debounce_flag = 0;

  button_handles[BUTTON_2].port = BUTTON2_PORT;
  button_handles[BUTTON_2].pin = BUTTON2_PIN;
  button_handles[BUTTON_2].current_state = BUTTON_RELEASED;
  button_handles[BUTTON_2].last_state = BUTTON_RELEASED;
  button_handles[BUTTON_2].last_change_time = 0;
  button_handles[BUTTON_2].debounce_flag = 0;

  button_handles[BUTTON_3].port = BUTTON3_PORT;
  button_handles[BUTTON_3].pin = BUTTON3_PIN;
  button_handles[BUTTON_3].current_state = BUTTON_RELEASED;
  button_handles[BUTTON_3].last_state = BUTTON_RELEASED;
  button_handles[BUTTON_3].last_change_time = 0;
  button_handles[BUTTON_3].debounce_flag = 0;

  button_handles[BUTTON_4].port = BUTTON4_PORT;
  button_handles[BUTTON_4].pin = BUTTON4_PIN;
  button_handles[BUTTON_4].current_state = BUTTON_RELEASED;
  button_handles[BUTTON_4].last_state = BUTTON_RELEASED;
  button_handles[BUTTON_4].last_change_time = 0;
  button_handles[BUTTON_4].debounce_flag = 0;

  return HAL_OK;
}

/**
  * @brief  Read current button state
  * @param  button: Button to read (BUTTON_1 to BUTTON_4)
  * @retval Button state (BUTTON_PRESSED or BUTTON_RELEASED)
  */
Button_StateTypeDef PMOD_BUTTON_Read(Button_TypeDef button)
{
  if (button >= BUTTON_COUNT) {
    return BUTTON_RELEASED;
  }
  return button_handles[button].current_state;
}

/**
  * @brief  Check if button is currently pressed
  * @param  button: Button to check
  * @retval 1 if pressed, 0 if released
  */
uint8_t PMOD_BUTTON_IsPressed(Button_TypeDef button)
{
  return (PMOD_BUTTON_Read(button) == BUTTON_PRESSED) ? 1 : 0;
}

/**
  * @brief  Check if button is currently released
  * @param  button: Button to check
  * @retval 1 if released, 0 if pressed
  */
uint8_t PMOD_BUTTON_IsReleased(Button_TypeDef button)
{
  return (PMOD_BUTTON_Read(button) == BUTTON_RELEASED) ? 1 : 0;
}

/**
  * @brief  Update button states with debouncing
  *         Call this function periodically (e.g., every 10-50ms)
  */
void PMOD_BUTTON_Update(void)
{
  for (int i = 0; i < BUTTON_COUNT; i++) {
    Button_Debounce(&button_handles[i]);
  }
}

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Debounce button input
  * @param  handle: Pointer to button handle
  */
static void Button_Debounce(Button_HandleTypeDef* handle)
{
  uint32_t current_time = HAL_GetTick();
  GPIO_PinState pin_state = HAL_GPIO_ReadPin(handle->port, handle->pin);
  
  // Active LOW: pressed = GPIO_PIN_RESET, released = GPIO_PIN_SET
  Button_StateTypeDef new_state = (pin_state == GPIO_PIN_RESET) ? BUTTON_PRESSED : BUTTON_RELEASED;

  if (new_state != handle->last_state) {
    // State change detected, start debounce timer
    if (!handle->debounce_flag) {
      handle->last_change_time = current_time;
      handle->debounce_flag = 1;
    } else {
      // Check if debounce time has elapsed
      if ((current_time - handle->last_change_time) >= BUTTON_DEBOUNCE_TIME_MS) {
        // Debounce time elapsed, accept new state
        handle->current_state = new_state;
        handle->last_state = new_state;
        handle->debounce_flag = 0;
      }
    }
  } else {
    // No state change, reset debounce flag
    handle->debounce_flag = 0;
  }
}

