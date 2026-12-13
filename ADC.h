#ifndef ADC_H
#define ADC_H

#include "types.h"    // Includes user-defined data types

void Init_ADC(void);  // Initializes the ADC peripheral
void Read_ADC(u8 chNo,u16 *dVal,f32 *eAR);  // Reads ADC value and equivalent analog voltage

#endif
