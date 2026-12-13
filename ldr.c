#include "adc.h"
#include <math.h>

u16 dval, adc;
f32 eAR;
f32 volt, Rldr, lux;

void Read_LDR(u16 *adc, f32 *volt, f32 *Rldr, f32 *lux)
{
    //u16 dval; f32 eAR;
    //f32 Rldr;
    static u32 flag = 0;
    if (flag == 0)
    {
        Init_ADC();
        flag = 1;
    }
    Read_ADC(1, &dval, &eAR);
    *adc = dval;
    *volt = eAR;
    *Rldr = (10000.0f * (*volt)) / (3.3f - (*volt));
    if (*Rldr > 0)
    {
        *lux = 10.0f * pow((12000.0f / (*Rldr)), (1.0 / 0.7));
    }
    else
    {
        *lux = 0;
    }
}
