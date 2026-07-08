#ifndef __USART_H_
#define __USART_H_

#include "stm32f10x.h"

void USART1_Config(uint32_t baudrate);
void USART1_SendString(uint8_t *str);


#endif



