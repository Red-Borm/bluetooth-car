#include "pwm.h"

// 使用 TIM2 的 CH1(PA0) 和 CH2(PA1) 产生 PWM 控制 L298N 的使能端
// PA0 -> ENA (右电机速度), PA1 -> ENB (左电机速度)
// 注意：需要拔掉 L298N 板上 ENA/ENB 的跳线帽，用杜邦线连接到 PA0/PA1

static uint8_t currentSpeed = 50;  // 初始速度 50%

/**
 * @brief  初始化 TIM2 为 PWM 模式
 *         频率 = 72MHz / 720 / 100 = 1KHz
 *         占空比范围：0~100
 */
void PWM_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
    TIM_OCInitTypeDef TIM_OCInitStruct;

    // 使能时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    // 配置 PA0, PA1 为复用推挽输出 (TIM2 的 PWM 输出)
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 定时器基础配置
    TIM_TimeBaseStruct.TIM_Period      = 100 - 1;   // 自动重装载值 (ARR)
    TIM_TimeBaseStruct.TIM_Prescaler   = 720 - 1;   // 预分频: 72MHz / 720 = 100KHz
    TIM_TimeBaseStruct.TIM_ClockDivision = 0;
    TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStruct);

    // PWM 模式配置 - CH1 (PA0 -> ENA)
    TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStruct.TIM_Pulse       = currentSpeed;  // 初始占空比
    TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;
    TIM_OC1Init(TIM2, &TIM_OCInitStruct);

    // PWM 模式配置 - CH2 (PA1 -> ENB)
    TIM_OC2Init(TIM2, &TIM_OCInitStruct);

    // 使能预装载寄存器
    TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);
    TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable);

    // 使能自动重装载
    TIM_ARRPreloadConfig(TIM2, ENABLE);

    // 启动定时器
    TIM_Cmd(TIM2, ENABLE);
}

/**
 * @brief  设置左右电机统一速度
 * @param  speed: 0~100 (占空比百分比)
 */
void PWM_SetSpeed(uint8_t speed)
{
    if(speed > PWM_MAX) speed = PWM_MAX;
    if(speed < PWM_MIN) speed = PWM_MIN;
    currentSpeed = speed;
    TIM_SetCompare1(TIM2, currentSpeed);  // 右电机
    TIM_SetCompare2(TIM2, currentSpeed);  // 左电机
}

uint8_t PWM_GetSpeed(void)
{
    return currentSpeed;
}

/**
 * @brief  加速 (+10%)
 */
void PWM_SpeedUp(void)
{
    if(currentSpeed + PWM_STEP <= PWM_MAX)
        currentSpeed += PWM_STEP;
    else
        currentSpeed = PWM_MAX;
    PWM_SetSpeed(currentSpeed);
}

/**
 * @brief  减速 (-10%)
 */
void PWM_SpeedDown(void)
{
    if(currentSpeed >= PWM_STEP + PWM_MIN)
        currentSpeed -= PWM_STEP;
    else
        currentSpeed = PWM_MIN;
    PWM_SetSpeed(currentSpeed);
}