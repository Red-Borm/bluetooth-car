#include "systick.h"

uint32_t fac_ms = 9000;  // �������ӣ���ÿ����ļ���ֵ
uint32_t fac_us = 9;     // ΢�����ӣ���ÿ΢��ļ���ֵ

/**
 * ������SysTick ��ʱ��ʼ��
 * ������SysTick_CLKSource ʱ��Դ����ȡֵ��
 *         SysTick_CLKSource_HCLK_Div8  AHB 8 ��Ƶ
 *         SysTick_CLKSource_HCLK       AHB ����Ƶ
 * ����ֵ����
 **/
void systick_init(uint32_t SysTick_CLKSource)
{
	// ���� ms ���Ӻ� us ����
	fac_ms = 9000;
	fac_us = 9;
	
	// �� 0 VAL��LOAD��CTRL �Ĵ���
	SysTick->VAL = SysTick->LOAD = SysTick->CTRL = 0;
	
	// ����ʱ��Դ
	if (SysTick_CLKSource_HCLK == SysTick_CLKSource) {
		SysTick->CTRL |= 1 << 2;  // ѡ�� AHB ʱ��Դ
		fac_ms = 72000;
		fac_us = 72;
	}
}

// ������ʱע�⴦����������������ֵ���� 0x00FFFFFF �����
// �� AHB ʱ��ԴΪ����������ʱ 5000ms�������ֵΪ 5,000 * 72,000 = 360,000,000
// �ⳬ���� VAL �� LOAD �� 24 λ��Χ��16,777,215��
// ��˿����Ȱ� 24 λ���ֵ 16,777,215 ������Σ��ټ���ʣ��ֵ���ﵽ�ܼ���ֵ 360,000,000
// ��μ������ֵ�����������ܼ���ֵ / ���ֵ = 360,000,000 / 16,777,215 = 21
// ��μ���ʣ��ֵ���ܼ���ֵ % ���ֵ = 360,000,000 % 16,777,215 = 7,678,485
// ��ԭ��16,777,215 * 21 + 7,678,485 = 360,000,000

/**
 * ������������ʱ
 * ������ms ��ʱ�ĺ�����
 * ����ֵ����
 **/
void sysitck_delay_ms(uint32_t ms)
{
	int count = ms * fac_ms / 0x00FFFFFF;       // �����ֵ�����Ĵ���
	uint32_t remain = ms * fac_ms % 0x00FFFFFF; // ʣ�����ֵ
	
	SysTick->VAL = 0;
	SysTick->LOAD = 0x00FFFFFF;
	SysTick->CTRL &= ~((1 << 16) | 0x1);
	
	if (count) {  // �����ֵ����
		// ������ʱ��
		SysTick->CTRL |= 0x1;
		while (count--) {
			// �ȴ����ڱ�־
			while (!(SysTick->CTRL & (1 << 16)));
			// ������ڱ�־
			SysTick->CTRL &= ~(1 << 16);
		}
		// �رն�ʱ��
		SysTick->CTRL &= ~0x1;
	}
	if (remain) {  // ʣ��ֵ����
		SysTick->LOAD = remain;
		// ������ʱ��
		SysTick->CTRL |= 0x1;
		// �ȴ����ڱ�־
		while (!(SysTick->CTRL & (1 << 16)));
		// �رն�ʱ����������ڱ�־
		SysTick->CTRL &= ~((1 << 16) | 0x1);
	}
	SysTick->VAL = SysTick->LOAD = 0;
}

/**
 * ������΢����ʱ�������Ǽ���ֵ�����
 * ������us ��ʱ��΢����
 * ����ֵ����
 **/
void sysitck_delay_us(uint32_t us)
{
	SysTick->VAL = 0;
	SysTick->LOAD = us * fac_us;
	// ������ʱ��
	SysTick->CTRL |= 0x1;
	// �ȴ����ڱ�־
	while (!(SysTick->CTRL & (1 << 16)));
	// �رն�ʱ��
	SysTick->CTRL &= ~((1 << 16) | 0x1);
	SysTick->VAL = SysTick->LOAD = 0;
}
