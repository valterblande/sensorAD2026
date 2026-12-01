#include <stdint.h>

#ifndef ADC_H_
#define ADC_H_

void sampleRate(int s);
void adc1_init(int sr);
void dmaADC(uint32_t src,uint32_t dest,uint32_t len);

#endif /* ADC_H_ */
