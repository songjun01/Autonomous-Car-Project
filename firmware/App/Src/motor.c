/*
 * motor.c
 *
 *  Created on: December 31, 2026
 */


#include "motor.h"


void Motor_Init(Motor *motor)
{
  motor->duty_permille = 0;

  HAL_GPIO_WritePin(motor->dir_port, motor->dir_pin, motor->forward_level);
  __HAL_TIM_SET_COMPARE(motor->htim, motor->channel, 0);


  if (HAL_TIM_PWM_Start(motor->htim, motor->channel) != HAL_OK)
  {
    Error_Handler();
  }
}


void Motor_SetDuty(Motor *motor, int16_t duty_permille)
{
  if (duty_permille > MOTOR_DUTY_PERMILLE_MAX)
  {
    duty_permille = MOTOR_DUTY_PERMILLE_MAX;
  }
  else if (duty_permille < -MOTOR_DUTY_PERMILLE_MAX)
  {
    duty_permille = -MOTOR_DUTY_PERMILLE_MAX;
  }

  GPIO_PinState level = motor->forward_level;
  uint32_t magnitude = (uint32_t)duty_permille;

  if (duty_permille < 0)
  {
    level = (motor->forward_level == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET;
    magnitude = (uint32_t)(-duty_permille);
  }

  uint32_t period = __HAL_TIM_GET_AUTORELOAD(motor->htim) + 1U;  // 8500

  HAL_GPIO_WritePin(motor->dir_port, motor->dir_pin, level);
  __HAL_TIM_SET_COMPARE(motor->htim, motor->channel, (magnitude * period) / MOTOR_DUTY_PERMILLE_MAX);

  motor->duty_permille = duty_permille;
}


void Motor_Stop(Motor *motor)
{
  motor->duty_permille = 0;

  HAL_GPIO_WritePin(motor->dir_port, motor->dir_pin, motor->forward_level);
  __HAL_TIM_SET_COMPARE(motor->htim, motor->channel, 0);
}