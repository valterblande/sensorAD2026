#include "systick.h"
#include <stm32l476xx.h>

#define MSVALUE 		80000

void tickDelay(long ms)
{
	//Valor a ser recarregado
	SysTick->LOAD = MSVALUE;
	//Reseta valor atual
	SysTick->VAL=0;
	//ClockSource e Enable
	SysTick->CTRL = (1U<<0) | (1U<<2);

	for(int i=0;i<ms;i++)
	{
		while((SysTick->CTRL & (1U<<16))==0);

	}
	SysTick->CTRL=0;
}

void tickTimer(long ms)
{

		//Valor a ser recarregado (2^24 max)
		SysTick->LOAD = ms*MSVALUE-1;
		//Reseta valor atual
		SysTick->VAL=0;
		//ClockSource e Enable e Interrupcap
		SysTick->CTRL = (1U<<0) | (1U<<2) | (1U<<1);

}
