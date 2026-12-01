/*
 * sysclk.h
 *
 *  Created on: 17 de nov. de 2026
 *      Author: ValterBlande
 */

#ifndef SYSCLK_H_
#define SYSCLK_H_

//Funções para gerar 80Mhz de clock com Clock Output de 10Mhz
void mco_init(void);
void init_sysclk_pll(void);


#endif /* SYSCLK_H_ */
