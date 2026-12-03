/*
 * spi.c
 *
 *  Created on: 27 de nov. de 2026
 *      Author: ValterBlande
 */

#include "spi.h"
#include "sinalBuffers.h"
#include <stm32l476xx.h>

#define PA9			(1U<<9)
#define BSY			(1U<<7)
#define DATAA		10
#define DATAB		11
#define DATAC		12

uint16_t flagEscrita=0;
uint16_t endEsc=0;
uint16_t streamN=0;

uint16_t rxData=0;
uint16_t rxL=0;
uint16_t rxH=0;

void ad9833_spi2_init(void)
{
	//PB12 a PB15 AF (alternate function)
	GPIOB->MODER &=  ~(1U<<24);//OUTPUT
	GPIOB->MODER |=   (1U<<25);

	GPIOB->MODER &= ~(1U<<26);
	GPIOB->MODER |=  (1U<<27);

	GPIOB->MODER &= ~(1U<<28);
	GPIOB->MODER |=  (1U<<29);

	GPIOB->MODER &= ~(1U<<30);
	GPIOB->MODER |=  (1U<<31);

	//AF5 para SPI2 em PB12 a PB15
	GPIOB->AFR[1] |= (1U<<16);
	GPIOB->AFR[1] &= ~(1U<<17);
	GPIOB->AFR[1] |= (1U<<18);
	GPIOB->AFR[1] &= ~(1U<<19);

	GPIOB->AFR[1] |= (1U<<20);
	GPIOB->AFR[1] &= ~(1U<<21);
	GPIOB->AFR[1] |= (1U<<22);
	GPIOB->AFR[1] &= ~(1U<<23);

	GPIOB->AFR[1] |= (1U<<24);
	GPIOB->AFR[1] &= ~(1U<<25);
	GPIOB->AFR[1] |= (1U<<26);
	GPIOB->AFR[1] &= ~(1U<<27);

	GPIOB->AFR[1] |= (1U<<28);
	GPIOB->AFR[1] &= ~(1U<<29);
	GPIOB->AFR[1] |= (1U<<30);
	GPIOB->AFR[1] &= ~(1U<<31);

	RCC->APB1ENR1 |= (1U<<14);//Clock EN to SPI2

	SPI2->CR1 |= (1U<<14);//Output enable
	SPI2->CR1 &= ~(1U<<7);//MSB First
	SPI2->CR1 |= (1U<<4);//Fpclk/8
	SPI2->CR1 |= (1U<<2);//Master
	SPI2->CR1 |= (1U<<1);//CPOL=1
	//Frame = 16 bits
	SPI2->CR2 |= (1U<<8);
	SPI2->CR2 |= (1U<<9);
	SPI2->CR2 |= (1U<<10);
	SPI2->CR2 |= (1U<<11);
	SPI2->CR2 |= (1U<<3);//FSYNC NSSP Ativo

	SPI2->CR1 |= (1U<<6);//SPI Enable

	//GPIOB->ODR  |= (1U<<12);//NSS PIN HIGH


}

void spi2_tx(uint16_t data)
{
	while(SPI2->SR & (1U<<7)){}
    //GPIOB->ODR  &= ~(1U<<12);
	SPI2->DR=data;
	//for(int i=0;i<1000;i++){}
	//GPIOB->ODR  |=  (1U<<12);

}

void freqOsc(uint16_t freq)
{
	//Freq in Khz

	uint32_t freqCalc=0;
	uint16_t freqLSB=0;
	uint16_t freqMSB=0;

	freqCalc=freq*1000;
	freqCalc*=27;//2^28/MCO (MCO=10Mhz)

	freqLSB=(uint16_t)(0x4000+(freqCalc & 0x00003FFF));
	freqCalc>>=14;
	freqMSB=(uint16_t)(0x4000+(freqCalc & 0x00003FFF));

	spi2_tx(0x2100);//Reset
	for(int i=0;i<1000;i++){}
	spi2_tx(freqLSB);
	spi2_tx(freqMSB);
	spi2_tx(0x2000);//Sin shape


}

//Handler para interrupção - ver vetor em StartUp folder
void SPI3_IRQHandler(void)
{

	while(SPI3->SR & BSY){}
	rxData=SPI3->DR;

    if(rxData==0)
	GPIOB->ODR ^= (1U<<3);



	rxL= rxData & 0x00FF;
	rxH= rxData>>8;
	rxH= rxH & 0x00FF;



	if(rxH==DATAA||streamN>0)
	{
		spi3_tx(removeB1D());

		if(streamN==0)
		streamN=rxL;
		else
		streamN--;

	}
	else
	{
		//Escreve no Mapa
		if(flagEscrita)
		{
			mapa[endEsc]=rxData;
			flagEscrita=0;
		}
		else
		{
			//Comando de leitura do Mapa
			if(rxH==DATAB)
			{
				spi3_tx(mapa[rxL]);
			}

			//Comando de escrita do Mapa
			if(rxH==DATAC)
			{
				flagEscrita=1;
				endEsc=rxL;
				spi3_tx(rxData);
				GPIOB->ODR ^= (1U<<4);

			}

		}
	}




}


void com_spi3_init(void)
{

	//PA15 e PC10 a PC12 AF6 (alternate function Mode)
	GPIOA->MODER &=  ~(1U<<30);//NSS
	GPIOA->MODER |=   (1U<<31);

	GPIOC->MODER &= ~(1U<<20);//CLK
	GPIOC->MODER |=  (1U<<21);

	GPIOC->MODER &= ~(1U<<22);//MISO
	GPIOC->MODER |=  (1U<<23);

	GPIOC->MODER &= ~(1U<<24);//MOSI
	GPIOC->MODER |=  (1U<<25);

	//AF6 para SPI3 em PA15 e PC10 a PC12
	GPIOA->AFR[1] &= ~(1U<<28);
	GPIOA->AFR[1] |= (1U<<29);
	GPIOA->AFR[1] |= (1U<<30);
	GPIOA->AFR[1] &= ~(1U<<31);

	GPIOC->AFR[1] &= ~(1U<<8);
	GPIOC->AFR[1] |= (1U<<9);
	GPIOC->AFR[1] |= (1U<<10);
	GPIOC->AFR[1] &= ~(1U<<11);

	GPIOC->AFR[1] &= ~(1U<<12);
	GPIOC->AFR[1] |= (1U<<13);
	GPIOC->AFR[1] |= (1U<<14);
	GPIOC->AFR[1] &= ~(1U<<15);

	GPIOC->AFR[1] &= ~(1U<<16);
	GPIOC->AFR[1] |= (1U<<17);
	GPIOC->AFR[1] |= (1U<<18);
	GPIOC->AFR[1] &= ~(1U<<19);

	RCC->APB1ENR1 |= (1U<<15);//Clock EN to SPI3

	SPI3->CR1 |= (1U<<14);//Output enable (Slave and Master)
	SPI3->CR1 &= ~(1U<<7);//MSB First
	SPI3->CR1 &= ~(1U<<3);//Fpclk/2
	SPI3->CR1 &= ~(1U<<2);//SLAVE mode
	SPI3->CR1 |= (1U<<1);//CPOL=1
	//Frame = 16 bits
	SPI3->CR2 |= (1U<<8);
	SPI3->CR2 |= (1U<<9);
	SPI3->CR2 |= (1U<<10);
	SPI3->CR2 |= (1U<<11);

	//SPI3->CR2 |= (1U<<12);//8 bits threshold

	SPI3->CR2 &= ~(1U<<3);//FSYNC NSSP Ativo
	SPI3->CR2 |= (1U<<6);//RXNEIR_Interrupt Enable when data is received

	//NVIC_DisableIRQ(SPI3_IRQn);

	// Encodes priority based on the active NVIC priority grouping
	//uint32_t prioritygroup = NVIC_GetPriorityGrouping();
	//NVIC_SetPriority(SPI3_IRQn, NVIC_EncodePriority(prioritygroup, 2, 0));

	NVIC_EnableIRQ(SPI3_IRQn);//Enable SPI Interrupts

	SPI3->CR1 |= (1U<<6);//SPI Enable

	//GPIOB->ODR  |= (1U<<12);//NSS PIN HIGH


}

void spi3_tx(uint16_t data)
{
	while(SPI3->SR & BSY){}
    //GPIOB->ODR  &= ~(1U<<12);
	SPI3->DR=data;
	//for(int i=0;i<1000;i++){}
	//GPIOB->ODR  |=  (1U<<12);

}
