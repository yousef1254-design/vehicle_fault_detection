/*
 * timer.h
 *
 *  Created on: Nov 17, 2026
 *      Author: YOUSEF
 */

#ifndef TIMER_H_
#define TIMER_H_

#include "std_types.h"

typedef enum
{
    TIMER0_ID,
    TIMER1_ID,
    TIMER2_ID
}Timer_ID_Type;

/*
 * Prescaler options:
 * - Timer0 and Timer1 support: 1, 8, 64, 256, 1024
 * - Timer2 supports          : 1, 8, 32, 64, 128, 256, 1024
 * An option not supported by the selected timer leaves the timer stopped.
 */
typedef enum
{
    TIMER_NO_CLOCK,
    TIMER_F_CPU_1,
    TIMER_F_CPU_8,
    TIMER_F_CPU_32,
    TIMER_F_CPU_64,
    TIMER_F_CPU_128,
    TIMER_F_CPU_256,
    TIMER_F_CPU_1024
}Timer_ClockType;

typedef enum
{
    TIMER_NORMAL_MODE,      /* Overflow interrupt */
    TIMER_COMPARE_MODE      /* Compare match interrupt (CTC) */
}Timer_ModeType;

typedef struct
{
    uint16 timer_InitialValue;
    uint16 timer_compare_MatchValue;    /* used in compare mode only */
    Timer_ID_Type   timer_ID;
    Timer_ClockType timer_clock;
    Timer_ModeType  timer_mode;
}Timer_ConfigType;

/*
 * Description : Initialize the required timer using the configuration structure.
 * Note        : The Global Interrupt (I-bit) must be enabled by the application.
 */
void Timer_init(const Timer_ConfigType * Config_Ptr);

/*
 * Description : Disable the required timer (stop it, disable its interrupts and
 *               remove its call back function).
 */
void Timer_deInit(Timer_ID_Type timer_type);

/*
 * Description : Set the call back function of the required timer. It is called
 *               from the ISR of the overflow / compare match of that timer.
 */
void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID);

#endif /* TIMER_H_ */
