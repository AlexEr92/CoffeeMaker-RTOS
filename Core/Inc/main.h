/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
// User commands
typedef enum {
    CMD_UP,
    CMD_DOWN,
    CMD_SET,
    CMD_CANCEL
} UserCommand_t;

// Coffee types
typedef enum {
    COFFEE_CAPPUCCINO = 0,
    COFFEE_LATTE = 1,
    COFFEE_AMERICANO = 2,
    COFFEE_COUNT
} CoffeeType_t;

// Controller states
typedef enum {
    STATE_IDLE,
    STATE_MENU_COFFEE,
    STATE_MENU_SUGAR,
    STATE_HEATING,
    STATE_BREWING,
    STATE_READY,
    STATE_ERROR
} ControllerState_t;

// Display message types
typedef enum {
    DISP_IDLE,
    DISP_MENU_COFFEE,
    DISP_MENU_SUGAR,
    DISP_HEATING,
    DISP_BREWING,
    DISP_READY,
    DISP_ERROR
} DisplayType_t;

// Display message structure
typedef struct {
    DisplayType_t type;
    CoffeeType_t coffee_type;  // For menu display
    uint8_t sugar_level;       // For sugar menu display (0-5)
    uint8_t timer;              // For heating/brewing countdown
} DisplayMessage_t;

// Actuator states
typedef enum {
    ACT_IDLE,
    ACT_HEATING,
    ACT_BREWING,
    ACT_READY,
    ACT_ERROR
} ActuatorState_t;
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define ButtonUp_Pin GPIO_PIN_1
#define ButtonUp_GPIO_Port GPIOC
#define ButtonDown_Pin GPIO_PIN_2
#define ButtonDown_GPIO_Port GPIOC
#define ButtonSet_Pin GPIO_PIN_3
#define ButtonSet_GPIO_Port GPIOC
#define USART_TX_Pin GPIO_PIN_2
#define USART_TX_GPIO_Port GPIOA
#define USART_RX_Pin GPIO_PIN_3
#define USART_RX_GPIO_Port GPIOA
#define LD2_Pin GPIO_PIN_5
#define LD2_GPIO_Port GPIOA
#define Ready_Pin GPIO_PIN_8
#define Ready_GPIO_Port GPIOA
#define Heating_Pin GPIO_PIN_10
#define Heating_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define SWO_Pin GPIO_PIN_3
#define SWO_GPIO_Port GPIOB
#define Brewing_Pin GPIO_PIN_5
#define Brewing_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
// LCD display constants (16x2 display: 16 characters per line + null terminator)
#define LCD_LINE_LENGTH 17
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
