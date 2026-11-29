/*
 * lm35.c
 *
 *  Created on: Nov 15, 2026
 *      Author: YOUSEF
 */

#include "lm35.h"
#include "adc.h"

uint8 LM35_getTemperature(void)
{
    uint16 adc_value = ADC_readChannel(LM35_SENSOR_CHANNEL_ID);

    /* temperature = adc * (max_temp / max_volt) * (ref_volt / adc_max) */
    return (uint8)(((float32)adc_value * LM35_SENSOR_MAX_TEMPERATURE * LM35_ADC_REF_VOLT_VALUE) /
                   ((float32)LM35_ADC_MAXIMUM_VALUE * LM35_SENSOR_MAX_VOLT_VALUE));
}

