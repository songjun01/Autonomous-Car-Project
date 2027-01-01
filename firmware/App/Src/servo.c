/*
 * servo.c
 *
 *  Created on: January 1, 2027
 */


#include "servo.h"
#include "stm32g4xx_hal_tim.h"


void Servo_Init(Servo *servo)
{
  servo->offset_us = 0;

  __HAL_TIM_SET_COMPARE(servo->htim, servo->channel, SERVO_CENTER_US);

  if (HAL_TIM_PWM_Start(servo->htim, servo->channel) != HAL_OK)
  {
    Error_Handler();
  }
}


void Servo_SetOffset(Servo *servo, int16_t offset_us)
{
  if (offset_us > SERVO_OFFSET_MAX_US)
  {
    offset_us = SERVO_OFFSET_MAX_US;
  }
  else if (offset_us < -SERVO_OFFSET_MAX_US)
  {
    offset_us = -SERVO_OFFSET_MAX_US;
  }

  __HAL_TIM_SET_COMPARE(servo->htim, servo->channel, (SERVO_CENTER_US + offset_us));

  servo->offset_us = offset_us;
}