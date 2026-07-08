#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

/* 引脚定义封装 - 方便以后修改引脚 */
#define LED_GPIO_PORT    GPIOB
#define LED_GPIO_PIN     GPIO_Pin_4
#define LED_GPIO_CLK     RCC_APB2Periph_GPIOB

/* 状态控制宏 (低电平有效) */
#define LED_ON()      GPIO_ResetBits(LED_GPIO_PORT, LED_GPIO_PIN)
#define LED_OFF()     GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PIN)
#define LED_TOGGLE()  (GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED_GPIO_PIN) ? LED_ON() : LED_OFF())

/* 函数声明 */
void LED_Init(void);

#endif

