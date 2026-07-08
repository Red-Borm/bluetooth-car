#ifndef __SYSTICK_H_
#define __SYSTICK_H_

#include "stm32f10x.h"

void systick_init(uint32_t SysTick_CLKSource);
void sysitck_delay_ms(uint32_t ms);
void sysitck_delay_us(uint32_t us);

#endif  // __SYSTICK_H_
