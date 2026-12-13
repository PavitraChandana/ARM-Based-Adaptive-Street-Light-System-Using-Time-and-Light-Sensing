
#include "types.h"       // Includes user-defined data types like u8, u16 and f32
#include <LPC21xx.h>     // Includes LPC2148 controller register definitions
#include "adc_defines.h" // Includes ADC bit positions and channel definitions
#include "delay.h"       // Includes delay functions

void Init_ADC(void)     // Function to initialize the ADC
{
    PINSEL1 &= ~(0xFF << ((27-16)*2)); // Clears PINSEL1 bits used for ADC pin selection

    PINSEL1 |= AIN0_FUNC |              // Selects ADC function for AIN0
               AIN1_FUNC |              // Selects ADC function for AIN1
               AIN2_FUNC |              // Selects ADC function for AIN2
               AIN3_FUNC;               // Selects ADC function for AIN3

    // Configure ADCR
    ADCR |= (1<<PDN_BIT) |              // Sets PDN bit to power ON the ADC
            (CLKDIV_VAL<<CLKDIV_BITS);  // Sets the ADC clock divider value
}

void Read_ADC(u8 chNo, u16 *dVal, f32 *eAR) // Reads ADC value from the selected channel
{
    ADCR &= 0xFFFFFF00;                 // Clears previous ADC channel selection and control bits in the lower 8 bits

    ADCR |= (1<<ADC_CONV_START_BIT) |   // Starts ADC conversion
            (1<<chNo);                  // Selects the required ADC channel

    delay_us(3);                        // Waits for a short time for ADC conversion

    while(((ADDR>>DONE_BIT)&1)==0);     // Waits until the DONE bit becomes 1 (conversion completed)

    ADCR &= ~(1<<ADC_CONV_START_BIT);   // Clears START bits to stop conversion

    *dVal = ((ADDR>>DIGITAL_DATA_BITS)&1023); // Extracts the 10-bit digital ADC result

    *eAR = *dVal * (3.3/1023);          // Converts the digital value into equivalent analog voltage
}
