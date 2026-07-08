#ifndef __CAR_H
#define __CAR_H

#include "stm32f10x.h"

// 引脚定义 (对齐你的硬件连线图)
// PA6 -> IN1, PA4 -> IN2 (右电机)
// PA7 -> IN3, PA5 -> IN4 (左电机)
#define IN1_PIN     GPIO_Pin_6
#define IN2_PIN     GPIO_Pin_4
#define IN3_PIN     GPIO_Pin_7
#define IN4_PIN     GPIO_Pin_5
#define MOTOR_PORT  GPIOA

// ASCII 指令定义 (与手机蓝牙 APP 对应)
#define CMD_FORWARD    'G'
#define CMD_BACKWARD   'K'
#define CMD_LEFT       'H'
#define CMD_RIGHT      'J'
#define CMD_STOP       'T'

// 函数声明
void Car_Init(void);
void Car_Forward(void);
void Car_Backward(void);
void Car_Left(void);
void Car_Right(void);
void Car_Stop(void);
void Car_ProcessCommand(uint8_t cmd);

#endif
