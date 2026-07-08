#include "SPI.h"

void SPI_gpio(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB ,ENABLE);
	
	GPIO_InitStruct.GPIO_Pin           = GPIO_Pin_12 | GPIO_Pin_15;
	GPIO_InitStruct.GPIO_Mode          = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed         = GPIO_Speed_50MHz;
	//GPIOB12/15
	
	GPIO_InitStruct.GPIO_Pin           = GPIO_Pin_14;
	GPIO_InitStruct.GPIO_Mode          = GPIO_Mode_IN_FLOATING;       // 浮空输入
	//GPIOB14
	
	GPIO_InitStruct.GPIO_Pin           = GPIO_Pin_13;									// 配置片选引脚
	GPIO_InitStruct.GPIO_Mode          = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Speed         = GPIO_Speed_50MHz;
	//GPIOB13
	
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	GPIO_SetBits(GPIOB,GPIO_Pin_13);                                  //设置高电平
	
}

void SPI_init(void)
{
	SPI_InitTypeDef SPI_InitStruct;
	
	SPI_InitStruct.SPI_Mode            =	SPI_Mode_Master ;
	

	SPI_Init(SPI1, & SPI_InitStruct);
}
