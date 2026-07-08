#include "Motor.h"

// 根据接线文档：
// PA6 -> IN1, PA4 -> IN2 (右电机)
// PA7 -> IN3, PA5 -> IN4 (左电机)

#define IN1_PIN GPIO_Pin_6
#define IN2_PIN GPIO_Pin_4
#define IN3_PIN GPIO_Pin_7
#define IN4_PIN GPIO_Pin_5
#define MOTOR_PORT GPIOA

void Motor_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    GPIO_InitStruct.GPIO_Pin = IN1_PIN | IN2_PIN | IN3_PIN | IN4_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MOTOR_PORT, &GPIO_InitStruct);
    
    // 初始化所有引脚为低电平
    GPIO_ResetBits(MOTOR_PORT, IN1_PIN | IN2_PIN | IN3_PIN | IN4_PIN);
}

void Motor_Forward(void)
{
    // 右电机前进：IN1高，IN2低
    GPIO_SetBits(MOTOR_PORT, IN1_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN2_PIN);
    // 左电机前进：IN3高，IN4低
    GPIO_SetBits(MOTOR_PORT, IN3_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN4_PIN);
}

void Motor_Backward(void)
{
    // 右电机后退：IN1低，IN2高
    GPIO_ResetBits(MOTOR_PORT, IN1_PIN);
    GPIO_SetBits(MOTOR_PORT, IN2_PIN);
    // 左电机后退：IN3低，IN4高
    GPIO_ResetBits(MOTOR_PORT, IN3_PIN);
    GPIO_SetBits(MOTOR_PORT, IN4_PIN);
}

void Motor_Left(void)
{
    // 左转：右电机前进，左电机后退
    GPIO_SetBits(MOTOR_PORT, IN1_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN2_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN3_PIN);
    GPIO_SetBits(MOTOR_PORT, IN4_PIN);
}

void Motor_Right(void)
{
    // 右转：右电机后退，左电机前进
    GPIO_ResetBits(MOTOR_PORT, IN1_PIN);
    GPIO_SetBits(MOTOR_PORT, IN2_PIN);
    GPIO_SetBits(MOTOR_PORT, IN3_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN4_PIN);
}

void Motor_Stop(void)
{
    GPIO_ResetBits(MOTOR_PORT, IN1_PIN | IN2_PIN | IN3_PIN | IN4_PIN);
}
