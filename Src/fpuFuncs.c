#include <stm32l476xx.h>




void fpu_init(void)
{

	//Enable Floating point Units
	SCB->CPACR  |= (3U<<20) | (3U<<22);
}
