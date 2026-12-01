#include "sysclk.h"
#include <stm32l476xx.h>


#define HSEON								(1U<<16)
#define MSION								(1U<<0)
#define MSIRDY								(1U<<1)
#define MSIRANGESEL							(1U<<3)
#define HSION								(1U<<8)
#define HSEON								(1U<<16)
#define HSERDY								(1U<<17)
#define HSIRDY								(1U<<10)
#define HSEST								(1U<<17)
#define HSESEL								(1U<<1)//0=0
#define PLLON								(1U<<24)
#define PLLRDY								(1U<<25)
#define PLLREN								(1U<<24)
#define SWSHSI								(1U<<2)
#define SWSHSE								(1U<<3)
#define LED									(1U<<5)
#define ADCEN								(1U<<13)
#define ADCDEEPDWN							(1U<<29)
#define ADCVREG								(1U<<28)
#define GPIOBEN								(1U<<1)
#define GPIOAEN								(1U<<0)
#define GPIOCEN								(1U<<2)


void mco_init(void)
{
	//MCO AF0 - PA8 as clock source
	GPIOA->MODER &= ~(1U<<16);
	GPIOA->MODER |=  (1U<<17);
	//PA Very High Speed
	GPIOA->OSPEEDR |=  (1U<<16);
	GPIOA->OSPEEDR |=  (1U<<17);
	//No PullUp/PullDown
	GPIOA->PUPDR &=  ~(1U<<16);
	GPIOA->PUPDR &=  ~(1U<<17);

	//MCO /8
	RCC->CFGR |= (1U<<28);
	RCC->CFGR |= (1U<<29);
	RCC->CFGR &= ~(1U<<30);
	//MCO = SYSCLK
	RCC->CFGR |= (1U<<24);
}


void init_sysclk_pll(void)
{

		//Para clock alto, deve ser adicionar latencia na Flash - 2 wait states
		FLASH->ACR &= ~(1U<<0);
		FLASH->ACR |= (1U<<1);

		//Liga HSI e espera estar pronto - Pode-se calibrar precisao
		RCC->CR |= HSION;
		while(!(RCC->CR & HSIRDY));
		//Desliga PLL e espera UNLOCK
		RCC->CR &=~PLLON;
		while((RCC->CR & PLLRDY));
		//Seleciona a fonte do PLL como HSI
		RCC->PLLCFGR &=~(1U<<0);
		RCC->PLLCFGR |= (1U<<1);
		//Fator N = 20 do PLL - HSI*N
		RCC->PLLCFGR |= (20U<<8);
		//Fator M = 2 (001) - HSI/M
		RCC->PLLCFGR |=(1U<<4);
		RCC->PLLCFGR &=~(1U<<5);
		RCC->PLLCFGR &=~(1U<<6);
		//Fator R = 2 - HSI*N/(M*R)
		RCC->PLLCFGR &=~(1U<<25);
		RCC->PLLCFGR &=~(1U<<26);
		//Habilita saida de CLK no PA8
		mco_init();
		//Habilita saida do CLK do PLL
		RCC->PLLCFGR |=PLLREN;
		//liga PLL e espera LOCK
		RCC->CR |= PLLON;
		while(!(RCC->CR & PLLRDY));
		//Seleciona PLL como clocksys
		RCC->CFGR |= (1U<<0);
		RCC->CFGR |= (1U<<1);
		//Aguarda ate fonte ser selecionada
		while((RCC->CFGR & SWSHSI)!=SWSHSI);

}
