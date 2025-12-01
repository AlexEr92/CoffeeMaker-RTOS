/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "liquidcrystal_i2c.h"
#include <stdio.h>
#include <string.h>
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
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart2;

/* Definitions for ControllerTask */
osThreadId_t ControllerTaskHandle;
const osThreadAttr_t ControllerTask_attributes = {
  .name = "Controller",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for UserInputTask */
osThreadId_t UserInputTaskHandle;
const osThreadAttr_t UserInputTask_attributes = {
  .name = "UserInput",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for DisplayTask */
osThreadId_t DisplayTaskHandle;
const osThreadAttr_t DisplayTask_attributes = {
  .name = "Display",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ActuatorsTask */
osThreadId_t ActuatorsTaskHandle;
const osThreadAttr_t ActuatorsTask_attributes = {
  .name = "Actuators",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */
// Message queues
osMessageQueueId_t xCommandQueue;
osMessageQueueId_t xDisplayQueue;
osMessageQueueId_t xActuatorsQueue;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART2_UART_Init(void);

/* USER CODE BEGIN PFP */
void vControllerTask(void *argument);
void vUserInputTask(void *argument);
void vDisplayTask(void *argument);
void vActuatorsTask(void *argument);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_I2C1_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  // Initialize LCD display (16x2)
  HAL_Delay(100);  // Wait for I2C to stabilize
  HD44780_Init(2);  // 2 rows
  HD44780_Clear();
  HD44780_SetBacklight(1);
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  // Create CommandQueue (UserInputTask -> ControllerTask)
  xCommandQueue = osMessageQueueNew(10, sizeof(UserCommand_t), NULL);
  if (xCommandQueue == NULL) {
    Error_Handler();
  }

  // Create DisplayQueue (ControllerTask -> DisplayTask)
  xDisplayQueue = osMessageQueueNew(10, sizeof(DisplayMessage_t), NULL);
  if (xDisplayQueue == NULL) {
    Error_Handler();
  }

  // Create ActuatorsQueue (ControllerTask -> ActuatorsTask)
  xActuatorsQueue = osMessageQueueNew(10, sizeof(ActuatorState_t), NULL);
  if (xActuatorsQueue == NULL) {
    Error_Handler();
  }
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* USER CODE BEGIN RTOS_THREADS */
  /* creation of ControllerTask */
  ControllerTaskHandle = osThreadNew(vControllerTask, NULL, &ControllerTask_attributes);

  /* creation of UserInputTask */
  UserInputTaskHandle = osThreadNew(vUserInputTask, NULL, &UserInputTask_attributes);

  /* creation of DisplayTask */
  DisplayTaskHandle = osThreadNew(vDisplayTask, NULL, &DisplayTask_attributes);

  /* creation of ActuatorsTask */
  ActuatorsTaskHandle = osThreadNew(vActuatorsTask, NULL, &ActuatorsTask_attributes);
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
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
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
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
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LD2_Pin|Ready_Pin|Heating_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(Brewing_GPIO_Port, Brewing_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : ButtonUp_Pin ButtonDown_Pin ButtonSet_Pin */
  GPIO_InitStruct.Pin = ButtonUp_Pin|ButtonDown_Pin|ButtonSet_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : LD2_Pin Ready_Pin Heating_Pin */
  GPIO_InitStruct.Pin = LD2_Pin|Ready_Pin|Heating_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : Brewing_Pin */
  GPIO_InitStruct.Pin = Brewing_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Brewing_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartControllerTask */
/**
* @brief Function implementing the ControllerTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartControllerTask */
void vControllerTask(void *argument)
{
  /* USER CODE BEGIN StartControllerTask */
  ControllerState_t state = STATE_IDLE;
  UserCommand_t cmd;
  osStatus_t status;
  DisplayMessage_t displayMsg;
  ActuatorState_t actuatorState;
  CoffeeType_t selectedCoffee = COFFEE_CAPPUCCINO;
  uint8_t sugarLevel = 0;
  uint32_t startTime = 0;
  uint32_t currentTime;
  uint32_t lastTimerUpdate = 0;
  const uint32_t HEATING_TIME_MS = 10000;  // 10 seconds
  const uint32_t BREWING_TIME_MS = 10000;  // 10 seconds
  const uint32_t READY_TIME_MS = 10000;    // 10 seconds

  // Send initial display message
  displayMsg.type = DISP_IDLE;
  osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
  actuatorState = ACT_IDLE;
  osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);

  /* Infinite loop */
  for(;;)
  {
    switch (state) {
      case STATE_IDLE:
        // Wait for SET command to enter menu
        status = osMessageQueueGet(xCommandQueue, &cmd, NULL, 100);
        if (status == osOK && cmd == CMD_SET) {
          state = STATE_MENU_COFFEE;
          selectedCoffee = COFFEE_CAPPUCCINO;
          displayMsg.type = DISP_MENU_COFFEE;
          displayMsg.coffee_type = selectedCoffee;
          osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
        }
        break;

      case STATE_MENU_COFFEE:
        // Handle navigation in coffee selection menu
        status = osMessageQueueGet(xCommandQueue, &cmd, NULL, 100);
        if (status == osOK) {
          if (cmd == CMD_UP) {
            if (selectedCoffee > 0) {
              selectedCoffee = (CoffeeType_t)(selectedCoffee - 1);
            } else {
              selectedCoffee = (CoffeeType_t)(COFFEE_COUNT - 1);
            }
            displayMsg.type = DISP_MENU_COFFEE;
            displayMsg.coffee_type = selectedCoffee;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          } else if (cmd == CMD_DOWN) {
            selectedCoffee = (CoffeeType_t)((selectedCoffee + 1) % COFFEE_COUNT);
            displayMsg.type = DISP_MENU_COFFEE;
            displayMsg.coffee_type = selectedCoffee;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          } else if (cmd == CMD_SET) {
            // Move to sugar selection
            state = STATE_MENU_SUGAR;
            sugarLevel = 0;
            displayMsg.type = DISP_MENU_SUGAR;
            displayMsg.sugar_level = sugarLevel;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          } else if (cmd == CMD_CANCEL) {
            // Return to IDLE
            state = STATE_IDLE;
            displayMsg.type = DISP_IDLE;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
            actuatorState = ACT_IDLE;
            osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);
          }
        }
        break;

      case STATE_MENU_SUGAR:
        // Handle navigation in sugar selection menu
        status = osMessageQueueGet(xCommandQueue, &cmd, NULL, 100);
        if (status == osOK) {
          if (cmd == CMD_UP) {
            if (sugarLevel < 5) {
              sugarLevel++;
            } else {
              sugarLevel = 0;
            }
            displayMsg.type = DISP_MENU_SUGAR;
            displayMsg.sugar_level = sugarLevel;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          } else if (cmd == CMD_DOWN) {
            if (sugarLevel > 0) {
              sugarLevel--;
            } else {
              sugarLevel = 5;
            }
            displayMsg.type = DISP_MENU_SUGAR;
            displayMsg.sugar_level = sugarLevel;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          } else if (cmd == CMD_SET) {
            // Start heating process
            state = STATE_HEATING;
            startTime = osKernelGetTickCount();
            lastTimerUpdate = 0;  // Reset timer update
            displayMsg.type = DISP_HEATING;
            displayMsg.timer = 10;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
            actuatorState = ACT_HEATING;
            osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);
          } else if (cmd == CMD_CANCEL) {
            // Return to coffee selection
            state = STATE_MENU_COFFEE;
            displayMsg.type = DISP_MENU_COFFEE;
            displayMsg.coffee_type = selectedCoffee;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          }
        }
        break;

      case STATE_HEATING:
        // Heating process (10 seconds)
        currentTime = osKernelGetTickCount();
        if (currentTime - startTime >= HEATING_TIME_MS) {
          // Heating complete, start brewing
          state = STATE_BREWING;
          startTime = osKernelGetTickCount();
          lastTimerUpdate = 0;  // Reset timer update
          displayMsg.type = DISP_BREWING;
          displayMsg.timer = 10;
          osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          actuatorState = ACT_BREWING;
          osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);
        } else {
          // Update timer display every second
          uint32_t elapsed = currentTime - startTime;
          uint32_t remaining = (HEATING_TIME_MS - elapsed) / 1000;
          uint32_t displayTimer = remaining + 1;
          if (displayTimer > 10) displayTimer = 10;

          if (currentTime - lastTimerUpdate >= 1000 || lastTimerUpdate == 0) {
            displayMsg.type = DISP_HEATING;
            displayMsg.timer = displayTimer;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
            lastTimerUpdate = currentTime;
          }
        }
        // Check for cancel
        status = osMessageQueueGet(xCommandQueue, &cmd, NULL, 0);
        if (status == osOK && cmd == CMD_CANCEL) {
          state = STATE_IDLE;
          displayMsg.type = DISP_IDLE;
          osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          actuatorState = ACT_IDLE;
          osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);
        }
        osDelay(100);
        break;

      case STATE_BREWING:
        // Brewing process (10 seconds)
        currentTime = osKernelGetTickCount();
        if (currentTime - startTime >= BREWING_TIME_MS) {
          // Brewing complete, coffee ready
          state = STATE_READY;
          startTime = osKernelGetTickCount();
          displayMsg.type = DISP_READY;
          osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          actuatorState = ACT_READY;
          osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);
        } else {
          // Update timer display every second
          uint32_t elapsed = currentTime - startTime;
          uint32_t remaining = (BREWING_TIME_MS - elapsed) / 1000;
          uint32_t displayTimer = remaining + 1;
          if (displayTimer > 10) displayTimer = 10;

          if (currentTime - lastTimerUpdate >= 1000 || lastTimerUpdate == 0) {
            displayMsg.type = DISP_BREWING;
            displayMsg.timer = displayTimer;
            osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
            lastTimerUpdate = currentTime;
          }
        }
        // Check for cancel
        status = osMessageQueueGet(xCommandQueue, &cmd, NULL, 0);
        if (status == osOK && cmd == CMD_CANCEL) {
          state = STATE_IDLE;
          displayMsg.type = DISP_IDLE;
          osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          actuatorState = ACT_IDLE;
          osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);
        }
        osDelay(100);
        break;

      case STATE_READY:
        // Coffee ready (10 seconds)
        currentTime = osKernelGetTickCount();
        if (currentTime - startTime >= READY_TIME_MS) {
          // Return to IDLE
          state = STATE_IDLE;
          displayMsg.type = DISP_IDLE;
          osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          actuatorState = ACT_IDLE;
          osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);
        }
        // Check for cancel or set to return to IDLE
        status = osMessageQueueGet(xCommandQueue, &cmd, NULL, 0);
        if (status == osOK && (cmd == CMD_CANCEL || cmd == CMD_SET)) {
          state = STATE_IDLE;
          displayMsg.type = DISP_IDLE;
          osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          actuatorState = ACT_IDLE;
          osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);
        }
        osDelay(100);
        break;

      case STATE_ERROR:
        // Error state - wait for SET to reset
        status = osMessageQueueGet(xCommandQueue, &cmd, NULL, 100);
        if (status == osOK && cmd == CMD_SET) {
          state = STATE_IDLE;
          displayMsg.type = DISP_IDLE;
          osMessageQueuePut(xDisplayQueue, &displayMsg, 0, 0);
          actuatorState = ACT_IDLE;
          osMessageQueuePut(xActuatorsQueue, &actuatorState, 0, 0);
        }
        break;
    }

    osDelay(10);
  }
  /* USER CODE END StartControllerTask */
}

/* USER CODE BEGIN Header_StartUserInputTask */
/**
* @brief Function implementing the UserInputTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUserInputTask */
void vUserInputTask(void *argument)
{
  /* USER CODE BEGIN StartUserInputTask */
  UserCommand_t cmd;
  GPIO_PinState buttonUpState, buttonDownState, buttonSetState;
  GPIO_PinState buttonUpPrev = GPIO_PIN_SET;
  GPIO_PinState buttonDownPrev = GPIO_PIN_SET;
  GPIO_PinState buttonSetPrev = GPIO_PIN_SET;

  /* Infinite loop */
  for(;;)
  {
    // Read button states
    buttonUpState = HAL_GPIO_ReadPin(ButtonUp_GPIO_Port, ButtonUp_Pin);
    buttonDownState = HAL_GPIO_ReadPin(ButtonDown_GPIO_Port, ButtonDown_Pin);
    buttonSetState = HAL_GPIO_ReadPin(ButtonSet_GPIO_Port, ButtonSet_Pin);

    // Debounce delay
    osDelay(20);

    // Check if button is still pressed after debounce
    if (buttonUpState == GPIO_PIN_RESET && buttonUpPrev == GPIO_PIN_SET) {
      // Button Up pressed
      if (HAL_GPIO_ReadPin(ButtonUp_GPIO_Port, ButtonUp_Pin) == GPIO_PIN_RESET) {
        cmd = CMD_UP;
        osMessageQueuePut(xCommandQueue, &cmd, 0, 0);
      }
    }

    if (buttonDownState == GPIO_PIN_RESET && buttonDownPrev == GPIO_PIN_SET) {
      // Button Down pressed
      if (HAL_GPIO_ReadPin(ButtonDown_GPIO_Port, ButtonDown_Pin) == GPIO_PIN_RESET) {
        cmd = CMD_DOWN;
        osMessageQueuePut(xCommandQueue, &cmd, 0, 0);
      }
    }

    if (buttonSetState == GPIO_PIN_RESET && buttonSetPrev == GPIO_PIN_SET) {
      // Button Set pressed
      if (HAL_GPIO_ReadPin(ButtonSet_GPIO_Port, ButtonSet_Pin) == GPIO_PIN_RESET) {
        cmd = CMD_SET;
        osMessageQueuePut(xCommandQueue, &cmd, 0, 0);
      }
    }

    // Update previous states
    buttonUpPrev = buttonUpState;
    buttonDownPrev = buttonDownState;
    buttonSetPrev = buttonSetState;

    // Total polling period: 50 ms (20ms debounce + 30ms delay)
    osDelay(30);
  }
  /* USER CODE END StartUserInputTask */
}

/* USER CODE BEGIN Header_StartDisplayTask */
/**
* @brief Function implementing the DisplayTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartDisplayTask */
void vDisplayTask(void *argument)
{
  /* USER CODE BEGIN StartDisplayTask */
  DisplayMessage_t displayMsg;
  osStatus_t status;
  char line1[LCD_LINE_LENGTH];
  char line2[LCD_LINE_LENGTH];
  const char* coffeeNames[] = {"Cappuccino", "Latte", "Americano"};

  /* Infinite loop */
  for(;;)
  {
    // Wait for message from queue
    status = osMessageQueueGet(xDisplayQueue, &displayMsg, NULL, osWaitForever);

    if (status == osOK) {
      HD44780_Clear();

      switch (displayMsg.type) {
        case DISP_IDLE:
          snprintf(line1, sizeof(line1), "Coffee Maker    ");
          snprintf(line2, sizeof(line2), "Ready           ");
          HD44780_SetCursor(0, 0);
          HD44780_PrintStr(line1);
          HD44780_SetCursor(0, 1);
          HD44780_PrintStr(line2);
          break;

        case DISP_MENU_COFFEE:
          snprintf(line1, sizeof(line1), "Select coffee:  ");
          if (displayMsg.coffee_type < COFFEE_COUNT) {
            snprintf(line2, sizeof(line2), "> %-14s", coffeeNames[displayMsg.coffee_type]);
          } else {
            snprintf(line2, sizeof(line2), "> Unknown       ");
          }
          HD44780_SetCursor(0, 0);
          HD44780_PrintStr(line1);
          HD44780_SetCursor(0, 1);
          HD44780_PrintStr(line2);
          break;

        case DISP_MENU_SUGAR:
          snprintf(line1, sizeof(line1), "Sugar level:    ");
          snprintf(line2, sizeof(line2), "> %d cubes       ", displayMsg.sugar_level);
          HD44780_SetCursor(0, 0);
          HD44780_PrintStr(line1);
          HD44780_SetCursor(0, 1);
          HD44780_PrintStr(line2);
          break;

        case DISP_HEATING:
          snprintf(line1, sizeof(line1), "Heating water...");
          snprintf(line2, sizeof(line2), "Time: %2d sec    ", displayMsg.timer);
          HD44780_SetCursor(0, 0);
          HD44780_PrintStr(line1);
          HD44780_SetCursor(0, 1);
          HD44780_PrintStr(line2);
          break;

        case DISP_BREWING:
          snprintf(line1, sizeof(line1), "Brewing coffee..");
          snprintf(line2, sizeof(line2), "Time: %2d sec    ", displayMsg.timer);
          HD44780_SetCursor(0, 0);
          HD44780_PrintStr(line1);
          HD44780_SetCursor(0, 1);
          HD44780_PrintStr(line2);
          break;

        case DISP_READY:
          snprintf(line1, sizeof(line1), "Coffee ready!   ");
          snprintf(line2, sizeof(line2), "Enjoy!          ");
          HD44780_SetCursor(0, 0);
          HD44780_PrintStr(line1);
          HD44780_SetCursor(0, 1);
          HD44780_PrintStr(line2);
          break;

        case DISP_ERROR:
          snprintf(line1, sizeof(line1), "ERROR!          ");
          snprintf(line2, sizeof(line2), "Check system    ");
          HD44780_SetCursor(0, 0);
          HD44780_PrintStr(line1);
          HD44780_SetCursor(0, 1);
          HD44780_PrintStr(line2);
          break;
      }
    }

    osDelay(100);
  }
  /* USER CODE END StartDisplayTask */
}

/* USER CODE BEGIN Header_StartActuatorsTask */
/**
* @brief Function implementing the ActuatorsTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartActuatorsTask */
void vActuatorsTask(void *argument)
{
  /* USER CODE BEGIN StartActuatorsTask */
  ActuatorState_t actuatorState = ACT_IDLE;
  osStatus_t status;
  uint32_t lastBlinkTime = 0;
  uint8_t blinkState = 0;

  /* Infinite loop */
  for(;;)
  {
    // Wait for message from queue (non-blocking with timeout)
    status = osMessageQueueGet(xActuatorsQueue, &actuatorState, NULL, 10);

    if (status == osOK) {
      switch (actuatorState) {
        case ACT_IDLE:
          HAL_GPIO_WritePin(Heating_GPIO_Port, Heating_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(Brewing_GPIO_Port, Brewing_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(Ready_GPIO_Port, Ready_Pin, GPIO_PIN_RESET);
          blinkState = 0;
          break;

        case ACT_HEATING:
          HAL_GPIO_WritePin(Heating_GPIO_Port, Heating_Pin, GPIO_PIN_SET);
          HAL_GPIO_WritePin(Brewing_GPIO_Port, Brewing_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(Ready_GPIO_Port, Ready_Pin, GPIO_PIN_RESET);
          blinkState = 0;
          break;

        case ACT_BREWING:
          HAL_GPIO_WritePin(Heating_GPIO_Port, Heating_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(Brewing_GPIO_Port, Brewing_Pin, GPIO_PIN_SET);
          HAL_GPIO_WritePin(Ready_GPIO_Port, Ready_Pin, GPIO_PIN_RESET);
          blinkState = 0;
          break;

        case ACT_READY:
          HAL_GPIO_WritePin(Heating_GPIO_Port, Heating_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(Brewing_GPIO_Port, Brewing_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(Ready_GPIO_Port, Ready_Pin, GPIO_PIN_SET);
          blinkState = 0;
          break;

        case ACT_ERROR:
          blinkState = 1;  // Enable blinking
          lastBlinkTime = osKernelGetTickCount();
          break;
      }
    }

    // Handle blinking in error state
    if (actuatorState == ACT_ERROR) {
      uint32_t currentTime = osKernelGetTickCount();
      if (currentTime - lastBlinkTime >= 500) {
        blinkState = !blinkState;
        lastBlinkTime = currentTime;

        if (blinkState) {
          HAL_GPIO_WritePin(Heating_GPIO_Port, Heating_Pin, GPIO_PIN_SET);
          HAL_GPIO_WritePin(Brewing_GPIO_Port, Brewing_Pin, GPIO_PIN_SET);
          HAL_GPIO_WritePin(Ready_GPIO_Port, Ready_Pin, GPIO_PIN_SET);
        } else {
          HAL_GPIO_WritePin(Heating_GPIO_Port, Heating_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(Brewing_GPIO_Port, Brewing_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(Ready_GPIO_Port, Ready_Pin, GPIO_PIN_RESET);
        }
      }
      osDelay(10);
    } else {
      osDelay(100);
    }
  }
  /* USER CODE END StartActuatorsTask */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM2 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM2)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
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
