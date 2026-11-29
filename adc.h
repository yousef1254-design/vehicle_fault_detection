/*
 * adc.h
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */

#ifndef ADC_H_
#define ADC_H_

#include "std_types.h"

/* The enum value is written directly in the REFS1:0 bits of ADMUX */
typedef enum
{
    ADC_REF_AREF            = 0,    /* External AREF pin, internal Vref turned off */
    ADC_REF_AVCC            = 1,    /* AVCC with external capacitor at AREF pin    */
    ADC_REF_INTERNAL_2_56V  = 3     /* Internal 2.56V reference                    */
}ADC_ReferenceVolatge;

/* The enum value is written directly in the ADPS2:0 bits of ADCSRA
 * ADC clock = F_CPU / prescaler (it should be between 50kHz and 200kHz) */
typedef enum
{
    ADC_PRESCALER_2 = 1,
    ADC_PRESCALER_4,
    ADC_PRESCALER_8,
    ADC_PRESCALER_16,
    ADC_PRESCALER_32,
    ADC_PRESCALER_64,
    ADC_PRESCALER_128
}ADC_Prescaler;

typedef struct
{
    ADC_ReferenceVolatge ref_volt;
    ADC_Prescaler        prescaler;
}ADC_ConfigType;


/*
 * Description :
 * Initialize the ADC (reference voltage and prescaler) using the configuration
 * structure. The ADC is enabled, interrupts are disabled (polling design).
 */
void ADC_init(const ADC_ConfigType * Config_Ptr);

/*
 * Description :
 * Start a conversion on the required channel (0 -> 7), wait for it (polling)
 * and return the 10-bit digital value.
 */
uint16 ADC_readChannel(uint8 channel_num);

#endif /* ADC_H_ */
