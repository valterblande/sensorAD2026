#include "adc.h"
#include <stm32l476xx.h>


#define ADCEN								(1U<<13)
#define ADCDEEPDWN							(1U<<29)
#define ADCVREG								(1U<<28)
#define CLKFREQ								80000
#define PSCVAL								80
#define PA5				(1U<<5)
#define PA9				(1U<<9)



void adc1_init(int sr)
{
	//Habilita clock para GPIOC
	RCC->AHB2ENR |= (1U<<2);

	//Habilita clock para GPIOB
	RCC->AHB2ENR |= (1U<<1);

	//Habilita clock para GPIOA
	RCC->AHB2ENR |= (1U<<0);

	//Pino - PC0 para Analog
	GPIOC->MODER |= (1U<<0);
	GPIOC->MODER |= (1U<<1);

	//Pino - PC1 para Analog
	GPIOC->MODER |= (1U<<2);
	GPIOC->MODER |= (1U<<3);

	//Pino - PC2 para Analog
	GPIOC->MODER |= (1U<<4);
	GPIOC->MODER |= (1U<<5);

	//Pino - PC3 para Analog
	GPIOC->MODER |= (1U<<6);
	GPIOC->MODER |= (1U<<7);

	//Pino - PC4 para Analog
	GPIOC->MODER |= (1U<<8);
	GPIOC->MODER |= (1U<<9);

	//Pino - PC5 para Analog
	GPIOC->MODER |= (1U<<10);
	GPIOC->MODER |= (1U<<11);

	//Pino - PA2 para Analog
	//GPIOA->MODER |= (1U<<4);
	//GPIOA->MODER |= (1U<<5);

	//Pino - PB1 para Analog
	GPIOB->MODER |= (1U<<2);
	GPIOB->MODER |= (1U<<1);

	//Analog Switch para ADC PC0
	GPIOC->ASCR  |= (1U<<0);

	//Analog Switch para ADC PC1
	GPIOC->ASCR  |= (1U<<1);

	//Analog Switch para ADC PC2
	GPIOC->ASCR  |= (1U<<2);

	//Analog Switch para ADC PC3
	GPIOC->ASCR  |= (1U<<3);

	//Analog Switch para ADC PC4
	GPIOC->ASCR  |= (1U<<4);

	//Analog Switch para ADC PC5
	GPIOC->ASCR  |= (1U<<5);

	//Analog Switch para ADC PA2
	//GPIOA->ASCR  |= (1U<<2);

	//Analog Switch para ADC PB1
	GPIOB->ASCR  |= (1U<<1);

	//Seleciona SYSCLK para ADC
	RCC->CCIPR   |= (1U<<28);
	RCC->CCIPR   |= (1U<<29);

	//Habilita Clock para ADC
	RCC->AHB2ENR |= ADCEN;

	//Divide Clock por 4
	ADC123_COMMON->CCR |= (1U<<19);

	//Tira ADC do DEEP PWR DOWN
	ADC1->CR  &=  ~ADCDEEPDWN;

	//Habilita Voltage Regulator
	ADC1->CR  |= ADCVREG;

	for(int i=0;i<800;i++);


	//Sequencia de conversao IN1 (S1EXC)
	ADC1->SQR1  |=  (1U<<6);
	ADC1->SQR1  &= ~(1U<<7);
	ADC1->SQR1  &= ~(1U<<8);
	ADC1->SQR1  &= ~(1U<<9);
	ADC1->SQR1  &= ~(1U<<10);

	//Sequencia de conversao IN2 (S1SINAL)
		ADC1->SQR1  &=  ~(1U<<12);
		ADC1->SQR1  |=  (1U<<13);
		ADC1->SQR1  &= ~(1U<<14);
		ADC1->SQR1  &= ~(1U<<15);
		ADC1->SQR1  &= ~(1U<<16);

		//Sequencia de conversao IN3 (S2EXC)
			ADC1->SQR1  |=  (1U<<18);
			ADC1->SQR1  |=  (1U<<19);
			ADC1->SQR1  &= ~(1U<<20);
			ADC1->SQR1  &= ~(1U<<21);
			ADC1->SQR1  &= ~(1U<<22);

			//Sequencia de conversao IN4 (S2SINAL)
				ADC1->SQR1  &=  ~(1U<<24);
				ADC1->SQR1  &=  ~(1U<<25);
				ADC1->SQR1  |=  (1U<<26);
				ADC1->SQR1  &= ~(1U<<27);
				ADC1->SQR1  &= ~(1U<<28);

	//Sequencia de conversao IN7 (PA2 - S2EEXC)
	ADC1->SQR2  |=  (1U<<0);
	ADC1->SQR2  |=  (1U<<1);
	ADC1->SQR2  |=  (1U<<2);
	ADC1->SQR2  &= ~(1U<<3);
	ADC1->SQR2  &= ~(1U<<4);

	//Sequencia de conversao IN13 (PC4 - S1EEXC)
		ADC1->SQR2  |=  (1U<<6);
		ADC1->SQR2  &= ~(1U<<7);
		ADC1->SQR2  |=  (1U<<8);
		ADC1->SQR2  |=  (1U<<9);
		ADC1->SQR2  &= ~(1U<<10);

		//Sequencia de conversao IN14 (PC5 - S1ESINAL)
				ADC1->SQR2  &= ~(1U<<12);
				ADC1->SQR2  |=  (1U<<13);
				ADC1->SQR2  |=  (1U<<14);
				ADC1->SQR2  |=  (1U<<15);
				ADC1->SQR2  &= ~(1U<<16);

				//Sequencia de conversao IN16 (PB1 - S2ESINAL)
					ADC1->SQR2  &= ~(1U<<18);
					ADC1->SQR2  &= ~(1U<<19);
					ADC1->SQR2  &= ~(1U<<20);
					ADC1->SQR2  &= ~(1U<<21);
					ADC1->SQR2  |=  (1U<<22);



	//Quantidade de conversoes 0111 = 8 conversoes
	ADC1->SQR1  |=  (1U<<0);
	ADC1->SQR1  |=  (1U<<1);
	ADC1->SQR1  |=  (1U<<2);
	ADC1->SQR1  &= ~(1U<<3);

	//Seta para modo Single - Faz todas as conversões uma vez após trigger
	ADC1->CFGR   &= ~(1U<<13);

	//Modo Difencial - 0 Single Ended 1 - Diff
	ADC1->DIFSEL  &= ~(1U<<0);
	ADC1->DIFSEL  &= ~(1U<<1);
	ADC1->DIFSEL  &= ~(1U<<2);
	ADC1->DIFSEL  &= ~(1U<<3);


	//Habilita Interrupcao EOSIEN
	ADC1->IER |= (1U<<3);

	//Habilita Interrupcao no NVIC
	NVIC_EnableIRQ(ADC1_2_IRQn);


	//Seleciona como Trigger o Evento TRGO do Timer 2
	ADC1->CFGR  |= (1U<<6);
	ADC1->CFGR  |= (1U<<7);
	ADC1->CFGR  &= ~(1U<<8);
	ADC1->CFGR  |=  (1U<<9);

	//Start of convertion Trigado pelo Timer 2 (Rising Edge)
	ADC1->CFGR  |=   (1U<<10);
	ADC1->CFGR  &=  ~(1U<<11);


	//Liga ADC1
	ADC1->CR  |= (1U<<0);

	//ADC START
	ADC1->CR  |= (1U<<2);

	while(!(ADC1->ISR & (1U<<0)));


    sampleRate(sr);//Usando TIM2

}

void sampleRate(int s)
{
	int arrValue=0;
	double x=0;

	x=CLKFREQ;
	x/=(PSCVAL*s);
	x*=1000;

	arrValue=(int)x;

	//Habilita Clock para TIM2
	RCC->APB1ENR1 |= (1U<<0);

	//Configura Timer 2 para gerar TRGO a cada Update
	TIM2->CR2  &= ~(1U<<4);
	TIM2->CR2  |= (1U<<5);
	TIM2->CR2  &= ~(1U<<6);

	//Calcula Sample Rate
	TIM2->PSC   = PSCVAL-1;
	TIM2->ARR   = arrValue-1;


	//AutoReload
	TIM2->CR1  |=  (1U<<7);

	//Recarrega automaticamente
	TIM2->EGR  |= (1U<<0);

	//Trigger Generation
	//TIM2->EGR  |= (1U<<6);

	//Habilita Interrupcao no UPDATE
	//TIM2->DIER |= (1U<<0);

	//Habilitar Interrupcao no NVIC
	//NVIC_EnableIRQ(TIM2_IRQn);

	//Zerar counter
	TIM2->CNT = 0;
	//DownCounter
    TIM2->CR1  |= (1U<<4);
	//Inicia contador
	TIM2->CR1  |= (1U<<0);

}

void dmaADC(uint32_t src,uint32_t dest,uint32_t len)
{
	//Habilitar DMA1
	RCC->AHB1ENR |= (1U<<0);


	//**********************    DMA  *******************//
		//Desabilita Streaming para Canal 1
		DMA1_Channel1->CCR &= ~(1U<<0);
		//Seleciona ADC1 (0000)
		DMA1_CSELR->CSELR  &= ~(1U<<0);
		DMA1_CSELR->CSELR  &= ~(1U<<1);
		DMA1_CSELR->CSELR  &= ~(1U<<2);
		DMA1_CSELR->CSELR  &= ~(1U<<3);
		//Reset Flags do canal 1
		DMA1->IFCR |= (1U<<0);
		DMA1->IFCR |= (1U<<1);
		DMA1->IFCR |= (1U<<2);
		DMA1->IFCR |= (1U<<3);
		//Definir os enderecos de destino, fonte e tamanho
		DMA1_Channel1->CPAR = src;
		DMA1_Channel1->CMAR = dest;
		DMA1_Channel1->CNDTR = len;
		//Periferico bits por tranf (16 bits)
		DMA1_Channel1->CCR   |= (1U<<8);
		DMA1_Channel1->CCR   |= (1U<<10);
		//Configurar incremento automatico
		DMA1_Channel1->CCR  |= (1U<<7);
		//Configurar a direcao de periferico para memoria
		DMA1_Channel1->CCR  &= ~(1U<<4);
		//Modo circular 1 = Enable, 0 = Disable
		DMA1_Channel1->CCR  |= (1U<<5);
		//Habilitar streaming para canal 1
		DMA1_Channel1->CCR |=  (1U<<0);

		//Habilita interrupcao meio transf.
		DMA1_Channel1->CCR  |= (1U<<2);

		//Habilita interrupcao completo transf.
		DMA1_Channel1->CCR  |= (1U<<1);

		//Habilitar vetor de interrupcao para DMA1
		NVIC_EnableIRQ(DMA1_Channel1_IRQn);

		//Very High Priority level
		DMA1_Channel1->CCR  |= (1U<<12);
		DMA1_Channel1->CCR  |= (1U<<13);

		//Habilita e configura DMA no ADC para circular
		ADC1->CFGR  |= (1U<<0);
		ADC1->CFGR  |= (1U<<1);
}

void ADC1_2_IRQHandler(void)
{

	//GPIOA->ODR ^= PA9;

	//Clear EOSIE Flag
	 ADC1->ISR |= (1U<<3);

}

