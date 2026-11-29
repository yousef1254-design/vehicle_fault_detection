/*
 * adc.c
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */

#include "adc.h"
#include "common_macros.h"
#include <avr/io.h>

void ADC_init(const ADC_ConfigType * Config_Ptr)
{
    /* Reference voltage in REFS1:0, ADLAR = 0 (right adjusted), MUX4:0 = 0 */
    ADMUX = ((Config_Ptr->ref_volt) << REFS0);

    /* Enable the ADC, no interrupt (polling), prescaler in ADPS2:0 */
    ADCSRA = (1<<ADEN) | ((Config_Ptr->prescaler) & 0x07);
}

uint16 ADC_readChannel(uint8 channel_num)
{
    channel_num &= 0x07;                        /* channel number must be 0 --> 7 */
    ADMUX = (ADMUX & 0xE0) | channel_num;       /* select the channel (MUX4:0)    */

    SET_BIT(ADCSRA, ADSC);                      /* start the conversion           */
    while (BIT_IS_CLEAR(ADCSRA, ADIF));         /* wait until it ends (ADIF = 1)  */
    SET_BIT(ADCSRA, ADIF);                      /* clear ADIF by writing '1'      */

    return ADC;                                 /* read the digital value         */
}
