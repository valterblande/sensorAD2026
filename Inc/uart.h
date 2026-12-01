#include <stdint.h>
/*
 * uart.h
 *
 *  Created on: 25 de nov. de 2026
 *      Author: ValterBlande
 */

#ifndef UART_H_
#define UART_H_

void uartInit(void);
void uartSend(char tx);
char uartReceive(void);


#endif /* UART_H_ */
