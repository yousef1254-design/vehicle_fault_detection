/*
 * pwm.c
 *
 *  Created on: Nov 20, 2026
 *      Author: YOUSEF
 */


/*
 * pwm.c
 *
 *  Created on: Nov 15, 2026
 *      Author: YOUSEF
 */


#include "pwm.h"

/*******************************************************************************
 *                         Configuration Checks                                *
 *******************************************************************************/
#if   (PWM_PRESCALER == 1)
    #define PWM_CLOCK_SELECT        ((1<<CS00))
#elif (PWM_PRESCALER == 8)
    #define PWM_CLOCK_SELECT        ((1<<CS01))
#elif (PWM_PRESCALER == 64)
    #define PWM_CLOCK_SELECT        ((1<<CS01) | (1<<CS00))
#elif (PWM_PRESCALER == 256)
    #define PWM_CLOCK_SELECT        ((1<<CS02))
#elif (PWM_PRESCALER == 1024)
    #define PWM_CLOCK_SELECT        ((1<<CS02) | (1<<CS00))
#else
    #error "PWM_PRESCALER must be one of: 1, 8, 64, 256, 1024"
#endif

#if   (PWM_MODE == PWM_FAST_MODE)
    #define PWM_WAVEFORM_BITS       ((1<<WGM00) | (1<<WGM01))
#elif (PWM_MODE == PWM_PHASE_CORRECT_MODE)
    #define PWM_WAVEFORM_BITS       ((1<<WGM00))
#else
    #error "Invalid PWM_MODE"
#endif

#if   (PWM_OUTPUT_MODE == PWM_NON_INVERTING)
    #define PWM_COMPARE_BITS        ((1<<COM01))
#elif (PWM_OUTPUT_MODE == PWM_INVERTING)
    #define PWM_COMPARE_BITS        ((1<<COM01) | (1<<COM00))
#else
    #error "Invalid PWM_OUTPUT_MODE"
#endif


void PWM_Timer0_Start(uint8 duty_cycle)
{
    /* Saturate duty cycle to the max allowed value */
    if (duty_cycle > PWM_MAX_DUTY_CYCLE)
    {
        duty_cycle = PWM_MAX_DUTY_CYCLE;
    }

    /* Stop the timer while configuring */
    TCCR0 = 0;

    /* Timer0 initial value */
    TCNT0 = 0;

    /* Compare value: map 0-100% to 0-255 */
    OCR0 = (uint8)(((uint16)duty_cycle * 255U) / PWM_MAX_DUTY_CYCLE);

    /* Configure OC0 as output pin */
    PWM_OC0_DDR |= (1 << PWM_OC0_PIN);

    /* Waveform mode + compare output mode + prescaler (starts the timer) */
    TCCR0 = PWM_WAVEFORM_BITS | PWM_COMPARE_BITS | PWM_CLOCK_SELECT;
}
