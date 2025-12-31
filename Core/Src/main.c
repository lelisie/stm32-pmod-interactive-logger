/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  *                   PMOD Interactive Logger & Controller
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>
#include <string.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart2;
RTC_HandleTypeDef hrtc;

/* USER CODE BEGIN PV */
static LED_PatternTypeDef current_pattern = LED_PATTERN_OFF;
static System_StateTypeDef system_state = SYSTEM_STATE_NORMAL;
static uint8_t logging_enabled = 1;
static uint32_t last_button_poll = 0;
static uint32_t last_led_update = 0;
static uint32_t last_ble_check = 0;
static uint8_t binary_counter = 0;
static uint8_t knight_position = 0;
static int8_t knight_direction = 1;
static uint32_t pattern_counter = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART2_Init(void);
static void MX_RTC_Init(void);
/* USER CODE BEGIN PFP */
void UpdateLEDPattern(void);
void HandleButtonPresses(void);
void LogSystemEvent(const char* event);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
  * @brief  Update LED pattern display
  */
void UpdateLEDPattern(void)
{
  switch (current_pattern) {
    case LED_PATTERN_OFF:
      PMOD_LED_AllOff();
      break;

    case LED_PATTERN_ALL_ON:
      PMOD_LED_AllOn();
      break;

    case LED_PATTERN_BINARY_COUNT:
      PMOD_LED_SetValue(binary_counter++);
      break;

    case LED_PATTERN_KNIGHT_RIDER:
      // Knight Rider effect - moving light
      PMOD_LED_AllOff();
      PMOD_LED_Set((LED_TypeDef)knight_position, 1);
      
      // Update position
      knight_position += knight_direction;
      if (knight_position >= (LED_COUNT - 1)) {
        knight_direction = -1;
        knight_position = LED_COUNT - 1;
      } else if (knight_position == 0) {
        knight_direction = 1;
      }
      break;

    case LED_PATTERN_BLINK_ALL:
      // Blink all LEDs
      if ((pattern_counter / 5) % 2) {
        PMOD_LED_AllOn();
      } else {
        PMOD_LED_AllOff();
      }
      pattern_counter++;
      break;

    default:
      PMOD_LED_AllOff();
      break;
  }
}

/**
  * @brief  Handle button press events
  */
void HandleButtonPresses(void)
{
  static uint8_t last_button_state[BUTTON_COUNT] = {0};
  uint32_t timestamp = HAL_GetTick();

  // Check each button for press event (transition from released to pressed)
  for (int i = 0; i < BUTTON_COUNT; i++) {
    uint8_t current_state = PMOD_BUTTON_IsPressed((Button_TypeDef)i);
    
    if (current_state && !last_button_state[i]) {
      // Button press detected
      char event_msg[64];
      
      switch (i) {
        case BUTTON_1:  // Next pattern
          current_pattern = (LED_PatternTypeDef)((current_pattern + 1) % LED_PATTERN_COUNT);
          snprintf(event_msg, sizeof(event_msg), "BUTTON1: Next pattern (%d)\r\n", current_pattern);
          LogSystemEvent(event_msg);
          break;

        case BUTTON_2:  // Previous pattern
          if (current_pattern == 0) {
            current_pattern = (LED_PatternTypeDef)(LED_PATTERN_COUNT - 1);
          } else {
            current_pattern = (LED_PatternTypeDef)(current_pattern - 1);
          }
          snprintf(event_msg, sizeof(event_msg), "BUTTON2: Previous pattern (%d)\r\n", current_pattern);
          LogSystemEvent(event_msg);
          break;

        case BUTTON_3:  // Toggle logging
          logging_enabled = !logging_enabled;
          snprintf(event_msg, sizeof(event_msg), "BUTTON3: Logging %s\r\n", 
                   logging_enabled ? "ENABLED" : "DISABLED");
          LogSystemEvent(event_msg);
          if (logging_enabled) {
            PMOD_SD_LogEvent(event_msg);
          }
          break;

        case BUTTON_4:  // System status / Reset pattern
          current_pattern = LED_PATTERN_OFF;
          pattern_counter = 0;
          binary_counter = 0;
          knight_position = 0;
          snprintf(event_msg, sizeof(event_msg), "BUTTON4: System reset\r\n");
          LogSystemEvent(event_msg);
          break;
      }
      
      // Log button press to SD card if logging enabled
      if (logging_enabled) {
        PMOD_SD_LogButtonPress(i + 1, timestamp);
      }
    }
    
    last_button_state[i] = current_state;
  }
}

/**
  * @brief  Log system event
  * @param  event: Event string to log
  */
void LogSystemEvent(const char* event)
{
  if (logging_enabled && PMOD_SD_GetStatus() == SD_STATUS_OK) {
    PMOD_SD_LogEvent(event);
  }
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_USART2_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
  
  // Initialize PMOD modules
  if (PMOD_BUTTON_Init() != HAL_OK) {
    Error_Handler();
  }
  
  if (PMOD_LED_Init() != HAL_OK) {
    Error_Handler();
  }
  
  // Initialize SD card (may fail if card not present)
  if (PMOD_SD_Init() != HAL_OK) {
    system_state = SYSTEM_STATE_SD_ERROR;
    // Continue execution even if SD fails
  }
  
  // Initialize BLE module
  if (PMOD_BLE_Init() != HAL_OK) {
    system_state = SYSTEM_STATE_BLE_ERROR;
    // Continue execution even if BLE fails
  }
  
  // Startup indication: blink all LEDs 3 times
  for (int i = 0; i < 3; i++) {
    PMOD_LED_AllOn();
    HAL_Delay(200);
    PMOD_LED_AllOff();
    HAL_Delay(200);
  }
  
  // Log startup event
  LogSystemEvent("SYSTEM: Startup\r\n");
  
  // Start with first pattern
  current_pattern = LED_PATTERN_BINARY_COUNT;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    uint32_t current_time = HAL_GetTick();

    // Update button states (with debouncing)
    if ((current_time - last_button_poll) >= BUTTON_POLL_INTERVAL_MS) {
      PMOD_BUTTON_Update();
      HandleButtonPresses();
      last_button_poll = current_time;
    }

    // Update LED display
    if ((current_time - last_led_update) >= LED_UPDATE_INTERVAL_MS) {
      UpdateLEDPattern();
      last_led_update = current_time;
    }

    // Check for BLE commands
    if ((current_time - last_ble_check) >= BLE_CHECK_INTERVAL_MS) {
      PMOD_BLE_ProcessCommands();
      last_ble_check = current_time;
    }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{
  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_Init(void)
{
  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */
}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{
  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */
  /** Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7, GPIO_PIN_RESET);

  /*Configure GPIO pins : PA0 PA1 PA2 PA3 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 PB1 PB2 PB3 PB4 PB5 PB6 PB7 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/* USER CODE BEGIN 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
    // Error indication: fast blinking
    PMOD_LED_AllOn();
    HAL_Delay(100);
    PMOD_LED_AllOff();
    HAL_Delay(100);
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
