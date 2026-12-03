#include "stm32l4xx.h"
#include <stdint.h>
#include "math.h"
#include "systick.h"
#include "sysclk.h"
#include "adc.h"
#include "uart.h"
#include "dac.h"
#include "spi.h"
#include "fpuFuncs.h"
#include "sinalBuffers.h"

#define PA5				(1U<<5)
#define PA9				(1U<<9)

#define adcBuffSize		128
#define loop1BuffSize   16
#define loop2BuffSize   16
#define MAPASIZE		50

#define SENSOR1 0
#define SENSOR2 1

//Leitura
#define ParSinalSen1Int 	0
#define ParSinalSen2Int 	1
#define ParSinalSen1Ext 	2
#define ParSinalSen2Ext 	3
#define ParExcSen1Int		4
#define ParExcSen2Int		5
#define ParExcSen1Ext		6
#define ParExcSen2Ext		7
#define ParTermoPar			8
#define ParAcelerX			9
#define ParAcelerY			10
#define ParAcelerZ			11
#define ParVbat				12
#define Par4a20Sen1			13
#define Par4a20Sen2			14
//Leitura e escrita
#define ParFreqExc  		15
#define ParFreqAm			16
#define ParAmpSens1 		17
#define ParAmpSens2			18
#define ParGanhoSens1		19
#define ParGanhoSens2		20
#define ParImaxSen1			21
#define ParImaxSen2			22
#define ParIminSen1			23
#define ParIminSen2			24
#define ParCheioSen1		25
#define ParCheioSen2		26
#define ParVazioSen1		27
#define ParVazioSen2		28
#define ParRcargaSen1Int	29
#define ParRcargaSen2Int	30
#define ParRcargaSen1Ext	31
#define ParRcargaSen2Ext	32
#define ParVcSens1Int		33
#define ParVcSens2Int		34
#define ParVcSens1Ext		35
#define ParVcSens2Ext		36



void dmaADCCallBack(void);
uint16_t convert4a20(int s,uint16_t value);
void setupDefault(void);
void clockGPIOABC();


int countLED=0;
int halfDMAFlag=0;
int fullDMAFlag=0;
uint16_t adcRead=0;
volatile uint16_t adcBuff[adcBuffSize]={1,2,3,4};
volatile uint16_t loop1Buff[loop1BuffSize]={1,2,3,4};
volatile uint16_t loop2Buff[loop2BuffSize]={1,2,3,4};
uint16_t mapa[50];



int main(void)
{
	//Ativa processamento em ponto flutuante
	fpu_init();

	//Configura clock para HSI em 80Mhz
	init_sysclk_pll();//Configura CLK

	//Habilita Clock para GPIOABC
	clockGPIOABC();

	//Carrega Valores default
	setupDefault();

	//Configura DMA para 4a20mA dos sensores 1 e 2
	//dac4a20Init((uint32_t)loop1Buff, (uint32_t)&(DAC1->DHR12R1), loop1BuffSize, (uint32_t)loop2Buff, (uint32_t)&(DAC1->DHR12R2), loop2BuffSize);

	//PA9 OUTPUT
	GPIOA->MODER |= (1U<<18);
	GPIOA->MODER &= ~(1U<<19);

	//PB4 OUTPUT - LED placa antiga
	GPIOB->MODER |= (1U<<8);
	GPIOB->MODER &= ~(1U<<9);

	//PB3 OUTPUT - LED placa antiga
	GPIOB->MODER |= (1U<<6);
	GPIOB->MODER &= ~(1U<<7);

	GPIOB->ODR |= (1U<<3);
	GPIOB->ODR |= (1U<<4);



	//tickTimer(200);//Tick a cada 200ms (maximo do SysTick)

	//Inicia amostragem dos sensores
	//adc1_init(mapa[ParFreqAm]);
	//Inicia DMA para dados dos sensores 1 e 2
	//dmaADC((uint32_t)&ADC1->DR, (uint32_t)adcBuff, adcBuffSize);
    //uartInit();

	//Gerador de sinais
	ad9833_spi2_init();
	freqOsc(mapa[ParFreqExc]);
	//Placa de comunicação (dados)
	com_spi3_init();

	while(1)
	{


		if(halfDMAFlag||fullDMAFlag)
		dmaADCCallBack();

	}
}



void SysTick_Handler(void)
{

	countLED++;

	if(countLED==5)
	{
		//GPIOA->ODR ^= PA9;
		countLED=0;
	}


}

void DMA1_CH1_IRQHandler(void)
{

	//HALF buffer
	if(DMA1->ISR & (1U<<2))
	{
		halfDMAFlag=1;
	}

	//FULL buffer
	if(DMA1->ISR & (1U<<1))
	{
		fullDMAFlag=1;
		//DMA1_Channel1->CCR &=  ~(1U<<0);//Desabilita DMA
	}



	//Clear Half Flag
	DMA1->IFCR |= (1U<<2);
	//Clear Complete Flag
	DMA1->IFCR |= (1U<<1);

}

//DMA Sensor 1 4a20
void DMA1_CH3_IRQHandler(void)
{

	//Clear Complete Flag
	DMA1->IFCR |= (1U<<9);

}

//DMA Sensor 2 4a20
void DMA1_CH4_IRQHandler(void)
{

	//Clear Complete Flag
	DMA1->IFCR |= (1U<<13);

}

uint16_t convert4a20(int s,uint16_t value)
{
	double v=0;
	double cheio=0;
	double vazio=0;
	double aux=0;
	uint16_t conv4a20=0;

	v=value;

	if(s==SENSOR1)
	{

		cheio=mapa[ParCheioSen1];
		vazio=mapa[ParVazioSen1];

		aux=(v-vazio)/(cheio-vazio);

		if(aux<0)
		aux=0;
		if(aux>1)
		aux=1;

		conv4a20=mapa[ParIminSen1]+(uint16_t)(aux*(mapa[ParImaxSen1]-mapa[ParIminSen1]));

	}

	if(s==SENSOR2)
	{

		cheio=mapa[ParCheioSen2];
		vazio=mapa[ParVazioSen2];

		aux=(v-vazio)/(cheio-vazio);

		if(aux<0)
		aux=0;
		if(aux>1)
		aux=1;

		conv4a20=mapa[ParIminSen2]+(uint16_t)(aux*(mapa[ParImaxSen2]-mapa[ParIminSen1]));

	}

	return conv4a20;



}

void dmaADCCallBack(void)
{

	int size=adcBuffSize/2;

		if(halfDMAFlag)
		{
			//Dados do sinal sensor 1
			for(int i=1,j=0;i<size;i+=8,j++)
			{
			loop1Buff[j]=convert4a20(SENSOR1,adcBuff[i]);
			//addB1D(adcBuff[i]);
			addB1D(1000);//Teste
			}

			//Dados do sinal sensor 2
			for(int i=3,j=0;i<size;i+=8,j++)
			{
			loop2Buff[j]=convert4a20(SENSOR2,adcBuff[i]);
			}
		}

		if(fullDMAFlag)
		{

			//Dados do sinal sensor 1
			for(int i=size+1,j=loop1BuffSize/2;i<adcBuffSize;i+=8,j++)
			{
			loop1Buff[j]=convert4a20(SENSOR1,adcBuff[i]);
			//addB1D(adcBuff[i]);
			addB1D(2000);//Teste
			}

			//Dados do sinal sensor 2
			for(int i=size+3,j=loop2BuffSize/2;i<adcBuffSize;i+=8,j++)
			{
			loop2Buff[j]=convert4a20(SENSOR2,adcBuff[i]);
			}
		}

	halfDMAFlag=0;
	fullDMAFlag=0;

}

void setupDefault(void)
{


    //Valores Default
	mapa[ParFreqExc]=200;
	mapa[ParFreqAm]=5000;
	mapa[ParAmpSens1]=50;
	mapa[ParAmpSens2]=50;
	mapa[ParGanhoSens1]=0;
	mapa[ParGanhoSens2]=0;
	mapa[ParImaxSen1]=2482;//2V
	mapa[ParImaxSen2]=2482;//2V
	mapa[ParIminSen1]=496;//0.4V
	mapa[ParIminSen2]=496;//0.4V
	mapa[ParCheioSen1]=800;
	mapa[ParCheioSen2]=1200;
	mapa[ParVazioSen1]=50;
	mapa[ParVazioSen2]=50;
	mapa[ParRcargaSen1Int]=0;
	mapa[ParRcargaSen2Int]=0;
	mapa[ParRcargaSen1Ext]=0;
	mapa[ParRcargaSen2Ext]=0;
	mapa[ParVcSens1Int]=2500;
	mapa[ParVcSens2Int]=2500;
	mapa[ParVcSens1Ext]=2500;
	mapa[ParVcSens2Ext]=2500;


}

void clockGPIOABC()
{
	//Habilita clock para GPIOC
	RCC->AHB2ENR |= (1U<<2);

	//Habilita clock para GPIOB
	RCC->AHB2ENR |= (1U<<1);

	//Habilita clock para GPIOA
	RCC->AHB2ENR |= (1U<<0);
}







