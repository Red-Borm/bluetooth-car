#include "car.h"
#include "led.h"
#include "bluet.h"

// 根据硬件接线：
// PA6 -> IN1, PA4 -> IN2 (右电机方向)
// PA7 -> IN3, PA5 -> IN4 (左电机方向)
// 此时不需要 PWM，只需给 IN1~IN4 纯高低电平，因为 L298N 的 ENA/ENB 插了跳线帽

/**
 * @brief  初始化小车所有硬件
 */
void Car_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    // 开启 GPIOA 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 四个方向引脚配置为 普通推挽输出 (GPIO_Mode_Out_PP)
    // 绝对不能用 AF_PP (复用推挽)，否则 PA6/PA7 会输出乱波
    GPIO_InitStruct.GPIO_Pin   = IN1_PIN | IN2_PIN | IN3_PIN | IN4_PIN;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MOTOR_PORT, &GPIO_InitStruct);

    // 初始化所有方向引脚为低电平（电机停止）
    GPIO_ResetBits(MOTOR_PORT, IN1_PIN | IN2_PIN | IN3_PIN | IN4_PIN);

    // 初始化其他子模块
    LED_Init();
    BT_Init(9600);

    // 确保初始状态为停止
    Car_Stop();
}

/**
 * @brief  前进：右电机(IN1高IN2低) + 左电机(IN3高IN4低)
 */
void Car_Forward(void)
{
    GPIO_SetBits(MOTOR_PORT, IN1_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN2_PIN);
    GPIO_SetBits(MOTOR_PORT, IN3_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN4_PIN);
}

/**
 * @brief  后退：右电机(IN1低IN2高) + 左电机(IN3低IN4高)
 */
void Car_Backward(void)
{
    GPIO_ResetBits(MOTOR_PORT, IN1_PIN);
    GPIO_SetBits(MOTOR_PORT, IN2_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN3_PIN);
    GPIO_SetBits(MOTOR_PORT, IN4_PIN);
}

/**
 * @brief  左转：右电机前进 + 左电机后退
 */
void Car_Left(void)
{
    GPIO_SetBits(MOTOR_PORT, IN1_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN2_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN3_PIN);
    GPIO_SetBits(MOTOR_PORT, IN4_PIN);
}

/**
 * @brief  右转：右电机后退 + 左电机前进
 */
void Car_Right(void)
{
    GPIO_ResetBits(MOTOR_PORT, IN1_PIN);
    GPIO_SetBits(MOTOR_PORT, IN2_PIN);
    GPIO_SetBits(MOTOR_PORT, IN3_PIN);
    GPIO_ResetBits(MOTOR_PORT, IN4_PIN);
}

/**
 * @brief  停止：四个方向引脚全部拉低
 */
void Car_Stop(void)
{
    GPIO_ResetBits(MOTOR_PORT, IN1_PIN | IN2_PIN | IN3_PIN | IN4_PIN);
}

/**
 * @brief  根据蓝牙 ASCII 指令执行对应动作
 */
void Car_ProcessCommand(uint8_t cmd)
{
    switch(cmd)
    {
        case CMD_FORWARD:   Car_Forward();    break;
        case CMD_BACKWARD:  Car_Backward();   break;
        case CMD_LEFT:      Car_Left();       break;
        case CMD_RIGHT:     Car_Right();      break;
        case CMD_STOP:      Car_Stop();       break;
        default: break;
    }
}
