/*
 * pwm.h
 *
 *  Created on: Nov 15, 2026
 *      Author: YOUSEF
 */

#ifndef PWM_H_
#define PWM_H_

#include <avr/io.h>
#include "std_types.h"

/* PWM waveform mode */
#define PWM_FAST_MODE               0
#define PWM_PHASE_CORRECT_MODE      1
#define PWM_MODE                    PWM_FAST_MODE

/* Output compare mode */
#define PWM_NON_INVERTING           0
#define PWM_INVERTING               1
#define PWM_OUTPUT_MODE             PWM_NON_INVERTING

/* Prescaler options: 1, 8, 64, 256, 1024 (F_CPU/N) */
#define PWM_PRESCALER               64

/* OC0 pin configuration (ATmega32: OC0 = PB3) */
#define PWM_OC0_DDR                 DDRB
#define PWM_OC0_PIN                 PB3

/* Duty cycle limits (in percent) */
#define PWM_MAX_DUTY_CYCLE          100


/*
 * Description :
 * Initializes Timer0 in PWM mode and sets the required duty cycle.
 * - Mode, inverting/non-inverting and prescaler are set from the config above.
 * - Configures OC0 (PB3) as an output pin.
 *
 * Parameters :
 * duty_cycle : Percentage (0 to 100%) representing the PWM duty cycle.
 *              Values above 100 are saturated to 100.
 */
void PWM_Timer0_Start(uint8 duty_cycle);

#endif /* PWM_H_ */
