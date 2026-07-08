#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f10x.h"

void Motor_Init(void);
void Motor_Forward(void);   // 前进
void Motor_Backward(void);  // 后退
void Motor_Left(void);      // 左转
void Motor_Right(void);     // 右转
void Motor_Stop(void);      // 停止

#endif
