#include "led.h"

/**
 * @brief  初始化调试 LED (PB4)
 * @note   PB4 默认是 JTAG 引脚，需要通过 AFIO 重映射来释放为普通 GPIO
 */
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(LED_GPIO_CLK | RCC_APB2Periph_AFIO, ENABLE);

    // 释放 JTAG，保留 SWD
    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);

    GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);

    LED_OFF();
}

