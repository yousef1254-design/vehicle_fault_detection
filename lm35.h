/*
 * lm35.h
 *
 *  Created on: Nov 15, 2026
 *      Author: YOUSEF
 */

#ifndef LM35_H_
#define LM35_H_

#include "std_types.h"

/* ADC channel of the sensor (0 -> PA0, 1 -> PA1, ...) */
#define LM35_SENSOR_CHANNEL_ID          6

/* Sensor: 10mV per degree, 1.5V at 150 degree */
#define LM35_SENSOR_MAX_VOLT_VALUE      1.5
#define LM35_SENSOR_MAX_TEMPERATURE     150

/* ADC settings (must match the ADC_init configuration) */
#define LM35_ADC_REF_VOLT_VALUE         2.56    /* internal 2.56V reference */
#define LM35_ADC_MAXIMUM_VALUE          1023    /* 10-bit ADC               */


/*
 * Description :
 * Read the LM35 through the ADC driver and return the temperature in degree
 * Celsius. ADC_init() must be called before.
 */
uint8 LM35_getTemperature(void);

#endif /* LM35_H_ */
