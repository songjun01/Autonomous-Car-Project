/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "adc.h"
#include "dma.h"
#include "fdcan.h"
#include "i2c.h"
#include "usart.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdio.h>

#include "motor.h"
#include "encoder.h"
#include "servo.h"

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

/* USER CODE BEGIN PV */

Motor motor_L = {
  .htim = &htim1,
  .channel = TIM_CHANNEL_1,
  .dir_port = MOTOR_L_DIR_GPIO_Port,
  .dir_pin = MOTOR_L_DIR_Pin,
  .forward_level = GPIO_PIN_SET,
  .duty_permille = 0
};

Motor motor_R = {
  .htim = &htim1,
  .channel = TIM_CHANNEL_2,
  .dir_port = MOTOR_R_DIR_GPIO_Port,
  .dir_pin = MOTOR_R_DIR_Pin,
  .forward_level = GPIO_PIN_RESET,
  .duty_permille = 0
};


Encoder encoder_L = {
  .htim = &htim3,
  .direction = 1
};

Encoder encoder_R = {
  .htim = &htim4,
  .direction = -1
};


Servo servo = {
  .htim = &htim15,
  .channel = TIM_CHANNEL_1,
  .offset_us = 0
};

uint8_t rx_data;

volatile uint8_t rx_cmd = 0;

volatile uint8_t speed_flag = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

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
  MX_DMA_Init();
  MX_TIM1_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM6_Init();
  MX_TIM15_Init();
  MX_I2C3_Init();
  MX_ADC1_Init();
  MX_FDCAN1_Init();
  MX_LPUART1_UART_Init();
  /* USER CODE BEGIN 2 */

  Motor_Init(&motor_L);
  Motor_Init(&motor_R);

  Encoder_Init(&encoder_L);
  Encoder_Init(&encoder_R);

  Servo_Init(&servo);

  
  HAL_TIM_Base_Start_IT(&htim6);

  HAL_UART_Receive_IT(&hlpuart1, (uint8_t *)&rx_data, 1);

  /* USER CODE END 2 */


  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

    __disable_irq();
    uint8_t cmd = rx_cmd;
    rx_cmd = 0;
    __enable_irq();

    switch (cmd)
    {
      case 'w':
        Motor_SetDuty(&motor_L, 100);
        Motor_SetDuty(&motor_R, 100);
        break;

      case 's':
        Motor_SetDuty(&motor_L, -100);
        Motor_SetDuty(&motor_R, -100);
        break;
      
      case 'x':
        Motor_Stop(&motor_L);
        Motor_Stop(&motor_R);
        break;

      case 'a':
        Servo_SetOffset(&servo, -300);
        break;
      
      case 'd':
        Servo_SetOffset(&servo, 300);
        break;

      case 'c':
        Servo_SetOffset(&servo, 0);
        break;

      default:
        break;
    }

    if (cmd != 0)
    {
      printf("cmd: %c\r\n", cmd);
    }



    if (speed_flag)
    {
      static uint8_t print_cnt = 0;

      speed_flag = 0;

      Encoder_CalcRPM(&encoder_L);
      Encoder_CalcRPM(&encoder_R);

      if (++print_cnt >= 10)   // 100ms마다 출력
      {
        print_cnt = 0;
        printf("cnt %d %d | rpm %d %d\r\n",
           encoder_L.direction * (int16_t)encoder_L.prev_count,
           encoder_R.direction * (int16_t)encoder_R.prev_count,
           (int)encoder_L.rpm, (int)encoder_R.rpm);
      }
    }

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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV6;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
    {
      static uint8_t ms = 0;

      if (++ms >= 10)
      {
        ms = 0;
        speed_flag = 1;
      }
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == LPUART1)
    {
      if ((rx_data == 'w') || (rx_data == 's') || (rx_data == 'x') || (rx_data == 'a') || (rx_data == 'd') || (rx_data == 'c'))
        {
            rx_cmd = rx_data;
        }
        HAL_UART_Receive_IT(&hlpuart1, &rx_data, 1);
    }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == LPUART1)
    {
        HAL_UART_Receive_IT(&hlpuart1, &rx_data, 1);
    }
}

/* USER CODE END 4 */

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
