#ifndef __BLUET_H
#define __BLUET_H

#include "stm32f10x.h"

// 蓝牙接收变量 (供中断使用，必须声明为 volatile)
extern volatile uint8_t BT_ReceivedChar;
extern volatile uint8_t BT_CommandReady;

void BT_Init(uint32_t baudrate);
uint8_t BT_GetCommand(void);

#endif
