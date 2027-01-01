/*
 * servo.h
 *
 *  Created on: January 1, 2027
 */


#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>
#include "tim.h"
#include "gpio.h"


static const int16_t SERVO_CENTER_US = 1500;     /**< 중앙 펄스 폭 (us) */
static const int16_t SERVO_OFFSET_MAX_US = 300;  /**< 중앙 기준 최대 오프셋 (us), 조향 한계 측정 후 수정 */


/** @brief 서보모터의 하드웨어 설정과 현재 상태 */
typedef struct
{
  TIM_HandleTypeDef *htim;       /**< PWM 타이머 핸들 */
  uint32_t channel;              /**< PWM 타이머 채널 */
  int16_t offset_us;             /**< 중앙 기준 현재 오프셋 (us), 0이 중앙 */
} Servo;



/**
 * @brief 서보를 중앙으로 초기화하고 PWM 출력을 시작
 * @param servo 초기화할 서보
 * @note  MX_TIM15_Init() 이후에 호출해야 함
 */
void Servo_Init(Servo *servo);


/**
 * @brief 서보의 조향 위치를 설정
 * @param servo     제어할 서보
 * @param offset_us 중앙 기준 오프셋 (us). 양수는 오른쪽, 음수는 왼쪽
 * @note  범위를 벗어난 값은 최대/최소값으로 제한
 */
void Servo_SetOffset(Servo *servo, int16_t offset_us);


#endif