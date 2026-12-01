/*
 * dac.c
 *
 *  Created on: 26 de nov. de 2026
 *      Author: ValterBlande
 */
#include "dac.h"
#include <stm32l476xx.h>

#define DAC1CLK				(1U<<29)
#define DAC1CH2EN			(1U<<16)
#define DAC1CH1EN			(1U<<0)
#define BWST2				(1U<<31)
#define BWST1				(1U<<15)
#define SWTRIG2				(1U<<1)
#define SWTRIG1				(1U<<0)
#define TEN1				(1U<<2)
#define TEN2				(1U<<18)
#define EN1					(1U<<0)
#define EN2					(1U<<16)
#define DMAEN1				(1U<<12)
#define DMAEN2				(1U<<28)

void dac4a20Init(uint32_t src1,uint32_t dest1,uint32_t len1, uint32_t src2,uint32_t dest2,uint32_t len2)
{

	//Habilitar Clock para DAC
	RCC->APB1ENR1	|= DAC1CLK;
	//Habilitar Clock para GPIOA (PA4 e 5)
	RCC->AHB2ENR   |= (1U<<0);
	//Habilitar DMA1
	RCC->AHB1ENR |= (1U<<0);

	//**********************    GPIO  *******************//
		//GPIOA PA4 - Analog Mode
		GPIOA->MODER  |=  (1U<<8);
		GPIOA->MODER  |=  (1U<<9);
		//GPIOA PA5 - Analog Mode
		GPIOA->MODER  |=  (1U<<10);
		GPIOA->MODER  |=  (1U<<11);

//**********************    DMA  *******************//
	//Desabilita Streaming para Canal 3 e 4
	DMA1_Channel3->CCR &= ~(1U<<0);
	DMA1_Channel4->CCR &= ~(1U<<0);

	//Esperar canal ser desabilitado
	while(DMA1_Channel3->CCR & (1U<<0));
	while(DMA1_Channel4->CCR & (1U<<0));

	//Seleciona DAC1 CH2 (0101)
	DMA1_CSELR->CSELR  |= (1U<<12);
	DMA1_CSELR->CSELR  &= ~(1U<<13);
	DMA1_CSELR->CSELR  |= (1U<<14);
	DMA1_CSELR->CSELR  &= ~(1U<<15);
	//Seleciona DAC1 CH1 (0110)
	DMA1_CSELR->CSELR  &= ~(1U<<8);
	DMA1_CSELR->CSELR  |=  (1U<<9);
	DMA1_CSELR->CSELR  |=  (1U<<10);
	DMA1_CSELR->CSELR  &= ~(1U<<11);

	//Reset Flags do canal 3
	DMA1->IFCR |= (1U<<8);
	DMA1->IFCR |= (1U<<9);
	DMA1->IFCR |= (1U<<10);
	DMA1->IFCR |= (1U<<11);
	//Reset Flags do canal 4
	DMA1->IFCR |= (1U<<12);
	DMA1->IFCR |= (1U<<13);
	DMA1->IFCR |= (1U<<14);
	DMA1->IFCR |= (1U<<15);

	//Definir os enderecos de destino, fonte e tamanho
	DMA1_Channel3->CPAR = dest1;
	DMA1_Channel3->CMAR = src1;
	DMA1_Channel3->CNDTR = len1;
	//Definir os enderecos de destino, fonte e tamanho
	DMA1_Channel4->CPAR = dest2;
	DMA1_Channel4->CMAR = src2;
	DMA1_Channel4->CNDTR = len2;
	//Periferico bits por tranf (16 bits)
	DMA1_Channel3->CCR   |= (1U<<8);
	DMA1_Channel3->CCR   |= (1U<<10);
	DMA1_Channel4->CCR   |= (1U<<8);
	DMA1_Channel4->CCR   |= (1U<<10);
	//Configurar incremento automatico
	DMA1_Channel3->CCR  |= (1U<<7);
	DMA1_Channel4->CCR  |= (1U<<7);
	//Configurar a direcao de memoria para periferico
	DMA1_Channel3->CCR  |= (1U<<4);
	DMA1_Channel4->CCR  |= (1U<<4);
	//Modo circular 1 = Enable, 0 = Disable
	DMA1_Channel3->CCR  |= (1U<<5);
	DMA1_Channel4->CCR  |= (1U<<5);
	//Habilitar streaming para canal 3 e 4
	DMA1_Channel3->CCR |=  (1U<<0);
	DMA1_Channel4->CCR |=  (1U<<0);

	//Habilitar interrupcao para transferencia completa
	DMA1_Channel3->CCR  |= (1U<<1);
	DMA1_Channel4->CCR  |= (1U<<1);
	//Habilitar vetor de interrupcao para DMA3 e 4
	NVIC_EnableIRQ(DMA1_Channel3_IRQn);
	NVIC_EnableIRQ(DMA1_Channel4_IRQn);

//************************  DAC  ******************************

	//Acionamento por trigger via TIM2 TRGO CH2
	DAC1->CR     &=  ~(1U<<19);
	DAC1->CR     &=  ~(1U<<20);
	DAC1->CR     |=   (1U<<21);
	//Acionamento por trigger via TIM2 TRGO CH1
	DAC1->CR     &=  ~(1U<<3);
	DAC1->CR     &=  ~(1U<<4);
	DAC1->CR     |=   (1U<<5);

	//Habilita Trigger //Se nao habilitado atualiza sem precisar de trigger
	DAC1->CR     |=  TEN1;
	DAC1->CR     |=  TEN2;
	//Habilitar DAC1 CH2 e CH1 para DMA
	DAC1->CR |= DMAEN2;
	DAC1->CR |= DMAEN1;
	//Habilitar DAC Canal 1 e 2
	DAC1->CR |= EN1;
	DAC1->CR |= EN2;


}
