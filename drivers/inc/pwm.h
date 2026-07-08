#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h"

// 使用 TIM2 的 CH1(PA0) 和 CH2(PA1) 产生 PWM
// PA0 接 L298N 的 ENA (右电机使能)
// PA1 接 L298N 的 ENB (左电机使能)

#define PWM_MAX   100
#define PWM_MIN   0
#define PWM_STEP  10

void PWM_Init(void);
void PWM_SetSpeed(uint8_t speed);   // speed: 0~100 (占空比百分比)
uint8_t PWM_GetSpeed(void);
void PWM_SpeedUp(void);             // 加速 +10
void PWM_SpeedDown(void);           // 减速 -10

#endif
