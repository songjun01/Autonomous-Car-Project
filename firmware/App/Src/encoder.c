/*
 * encoder.c
 *
 *  Created on: January 2, 2027
 */


#include "encoder.h"


void Encoder_Init(Encoder *encoder)
{
  encoder->rpm = 0.0f;

  if (HAL_TIM_Encoder_Start(encoder->htim, TIM_CHANNEL_ALL) != HAL_OK)
  {
    Error_Handler();
  }

  // 첫 계산에서 변화량이 튀지 않도록 현재 카운트를 기준으로 저장
  encoder->prev_count = (uint16_t)__HAL_TIM_GET_COUNTER(encoder->htim);
}


void Encoder_CalcRPM(Encoder *encoder)
{
  uint16_t now = (uint16_t)__HAL_TIM_GET_COUNTER(encoder->htim);

  // int16_t로 변환하면 카운터가 0 <-> 65535를 넘어가도 올바른 변화량이 나옴
  int16_t delta = (int16_t)(now - encoder->prev_count);

  encoder->prev_count = now;

  // RPM = 변화량 / CPR / 주기(s) * 60
  encoder->rpm = encoder->direction * delta * 60.0f / (ENCODER_CPR * ENCODER_SAMPLE_TIME_S);
}