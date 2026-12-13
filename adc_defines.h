
#ifndef ADC_DEFINES_H              // Checks whether ADC_DEFINES_H is already defined
#define ADC_DEFINES_H              // Defines ADC_DEFINES_H to prevent multiple inclusion

#define FOSC 12000000              // Defines the oscillator frequency as 12 MHz
#define CCLK (FOSC*5)               // Defines the CPU clock frequency as 60 MHz
#define PCLK (CCLK/4)               // Defines the peripheral clock frequency as 15 MHz
#define ADC_CLK 3000000             // Defines the required ADC clock frequency as 3 MHz

// Defines for ADCR SFR (ADC Control Register)
#define CLKDIV_BITS        8        // Starting bit position of CLKDIV field (bits 8–15)
#define PDN_BIT            21       // Bit 21: Powers ON the ADC
#define ADC_CONV_START_BIT 24       // Bit 24: Starts ADC conversion
#define CLKDIV_VAL ((PCLK/ADC_CLK)-1) // Calculates the clock divider value

// Defines for ADDR SFR (ADC Data Register)
#define DIGITAL_DATA_BITS  6        // Starting bit position of the digital data field (bits 6–15)
#define DONE_BIT           31       // Bit 31: Indicates ADC conversion completion

#define AIN0_FUNC 0x00400000        // Selects ADC function for AIN0 (P0.27)
#define AIN1_FUNC 0x01000000        // Selects ADC function for AIN1 (P0.28)
#define AIN2_FUNC 0x04000000        // Selects ADC function for AIN2 (P0.29)
#define AIN3_FUNC 0x10000000        // Selects ADC function for AIN3 (P0.30)

#endif                             // Ends the header guard

