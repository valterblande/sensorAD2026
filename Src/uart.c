#include "uart.h"
#include <stm32l476xx.h>
/*
 * uart.c
 *
 *  Created on: 25 de nov. de 2026
 *      Author: ValterBlande
 */

#define RE					(1U<<2)
#define TE					(1U<<3)
#define UE				    (1U<<0)
#define TXE					(1U<<7)

void uartInit(void)
{
	RCC->APB1ENR1 |= (1U<<17);

	//PA2 Alternate function MODE
	GPIOA->MODER  &= ~(1U<<4);
	GPIOA->MODER  |=  (1U<<5);

	//PA3 Alternate function MODE
	GPIOA->MODER  &= ~(1U<<6);
	GPIOA->MODER  |=  (1U<<7);

	//Alternate AF7
	GPIOA->AFR[0] |=  (1U<<8);
	GPIOA->AFR[0] |=  (1U<<9);
	GPIOA->AFR[0] |=  (1U<<10);
	GPIOA->AFR[0] &=  ~(1U<<11);

	//Alternate AF7
	GPIOA->AFR[0] |=  (1U<<12);
	GPIOA->AFR[0] |=  (1U<<13);
	GPIOA->AFR[0] |=  (1U<<14);
	GPIOA->AFR[0] &=  ~(1U<<15);

	//Baud Rate 9600 (80M/9600=0x208D)
	USART2->BRR = 0x208D;
	//Enable TX & RX
	USART2->CR1 |= TE;
	USART2->CR1 |= RE;

	//Habilita USART
	USART2->CR1 |= UE;


}

void uartSend(char tx)
{
	//Transmitter Buffer is empty
	while(!(USART2->ISR & TXE)){}

	USART2->TDR = (tx & 0xFF);

}

char uartReceive(void)
{
	while(!(USART2->ISR & (1U<<5)));
	return USART2->RDR;
}
