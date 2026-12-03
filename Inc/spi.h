/*
 * spi.h
 *
 *  Created on: 27 de nov. de 2026
 *      Author: ValterBlande
 */
#include <stdint.h>

#ifndef SPI_H_
#define SPI_H_

extern uint16_t mapa[50];

void ad9833_spi2_init(void);
void spi2_tx(uint16_t data);
void freqOsc(uint16_t freq);
void com_spi3_init(void);
void spi3_tx(uint16_t data);

#endif /* SPI_H_ */
