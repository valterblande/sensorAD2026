/*
 * sinalBuffers.c - Buffers circulares
 *
 *  Created on: 2 de dez. de 2026
 *      Author: ValterBlande
 */
#include "sinalBuffers.h"
#include <stm32l476xx.h>

#define Buffer1Size 512

//Variaveis do BufferDados
uint16_t B1D[Buffer1Size];
uint16_t B1Dindex = 0;
uint16_t B1Dlength = 0;
int B1Status=0;


uint16_t removeB1D(void)
{
  volatile int dado = 0;

  if (B1Dlength > 0)
  {

    if ((B1Dindex - B1Dlength) >= 0)
      dado = B1D[B1Dindex - B1Dlength];

    if ((B1Dindex - B1Dlength) < 0)
      dado = B1D[Buffer1Size + B1Dindex - B1Dlength];

    B1Dlength--;

  } else return (1U<<14);//Buffer Vazio

  if(B1Status)
  dado |= (1U<<15); //Buffer Cheio

  return dado;

}

void addB1D(uint16_t dado)
{
  B1D[B1Dindex] = dado;
  B1Dindex++;

  //Atualiza length
  if (B1Dlength >= Buffer1Size)
    {
	  B1Dlength = Buffer1Size;
	  B1Status=1;
    }
  else
    {
	  B1Dlength++;
	  B1Status=0;
    }

  //Atualiza indice
  if (B1Dindex == Buffer1Size)
    B1Dindex = 0;

}

int getB1Status(void)
{
	return B1Status;
}
