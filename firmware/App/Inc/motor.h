/*
 * motor.h
 *
 *  Created on: December 31, 2026
 */


#ifndef motor_H
#define motor_H

#include <stdint.h>
#include "tim.h"
#include "gpio.h"


static const int16_t MOTOR_DUTY_PERMILLE_MAX = 1000; /**<  1000 = 100.0% duty cycle */


/** @brief 모터 1개의 하드웨어 설정과 현재 상태 */
typedef struct
{
  TIM_HandleTypeDef *htim;       /**< PWM 타이머 핸들 */
  uint32_t channel;              /**< PWM 타이머 채널 */
  GPIO_TypeDef *dir_port;        /**< DIR 핀 포트 */
  uint16_t dir_pin;              /**< DIR 핀 번호 */
  GPIO_PinState forward_level;   /**< 전진일 때 DIR 핀의 레벨 */
  int16_t duty_permille;         /**< 현재 듀티 (-1000 ~ 1000, 0.1% 단위) */
} Motor;



/**
 * @brief 모터를 정지 상태로 초기화하고 PWM 출력을 시작
 * @param motor 초기화할 모터
 * @note  MX_GPIO_Init()과 MX_TIM1_Init() 이후에 호출해야 함
 */
void Motor_Init(Motor *motor);


/**
 * @brief 모터의 방향과 듀티를 설정
 * @param motor    제어할 모터
 * @param duty_permille 듀티 (-1000 ~ 1000, 0.1% 단위). 양수는 전진, 음수는 후진
 * @note  범위를 벗어난 값은 최대/최소값으로 제한
 */
void Motor_SetDuty(Motor *motor, int16_t duty_permille);


/**
 * @brief 모터의 듀티를 0으로 만들어 정지
 * @param motor 정지할 모터
 */
void Motor_Stop(Motor *motor);


#endif