#include "bluet.h"

// 蓝牙接线：RXD -> PA2 (USART2_TX), TXD -> PA3 (USART2_RX)

// 接收变量 (volatile: 因为在中断中被修改)
volatile uint8_t BT_ReceivedChar = 0;
volatile uint8_t BT_CommandReady = 0;

/**
 * @brief  蓝牙模块初始化 (USART2, 9600 波特率)
 */
void BT_Init(uint32_t baudrate)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    USART_InitTypeDef USART_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    // 使能时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

    // PA2 (TX) 复用推挽输出
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_2;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // PA3 (RX) 浮空输入
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_3;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // USART2 参数: 9600, 8N1
    USART_InitStruct.USART_BaudRate            = baudrate;
    USART_InitStruct.USART_WordLength          = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits            = USART_StopBits_1;
    USART_InitStruct.USART_Parity              = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART2, &USART_InitStruct);

    // 只开启 RXNE 中断 (不需要 IDLE 中断)
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

    // NVIC 配置
    NVIC_InitStruct.NVIC_IRQChannel                   = USART2_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // 使能 USART2
    USART_Cmd(USART2, ENABLE);
}

/**
 * @brief  获取蓝牙指令 (非阻塞)
 * @return 收到的 ASCII 字符，没有新数据则返回 0
 */
uint8_t BT_GetCommand(void)
{
    if(BT_CommandReady)
    {
        BT_CommandReady = 0;
        return BT_ReceivedChar;
    }
    return 0;
}
