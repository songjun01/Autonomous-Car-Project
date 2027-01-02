/*
 * encoder.h
 *
 *  Created on: January 2, 2027
 */


#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>
#include "tim.h"


static const float ENCODER_CPR = 1320.0f;           /**< 바퀴 1회전당 카운트 (11 PPR x 4체배 x 30) */
static const float ENCODER_SAMPLE_TIME_S = 0.01f;   /**< 속도 계산 주기 (s), 호출 주기와 같아야 함 */


/** @brief 엔코더 1개의 하드웨어 설정과 현재 상태 */
typedef struct
{
  TIM_HandleTypeDef *htim;       /**< Encoder 타이머 핸들 */
  float rpm;                     /**< 바퀴 RPM (감속 후), 전진이 양수 */
  uint16_t prev_count;           /**< 직전 계산 때의 카운트 */
  int8_t direction;              /**< 방향 부호 (왼쪽 +1, 오른쪽 -1) */
} Encoder;


/**
 * @brief 엔코더 카운트를 시작하고 상태를 초기화
 * @param encoder 초기화할 엔코더
 * @note  MX_TIM3_Init(), MX_TIM4_Init() 이후에 호출해야 함
 */
void Encoder_Init(Encoder *encoder);


/**
 * @brief 카운트 변화량으로 바퀴의 RPM을 계산 (M 방식)
 * @param encoder 계산할 엔코더. 결과는 encoder->rpm에 저장
 * @note  ENCODER_SAMPLE_TIME_S 주기로 호출해야 함. 주기가 다르면 RPM이 틀려짐
 * @note  전진은 양수, 후진은 음수
 */
void Encoder_CalcRPM(Encoder *encoder);


#endif