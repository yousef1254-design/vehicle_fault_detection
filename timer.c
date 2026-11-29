/*
 * timer.c
 *
 *  Created on: Nov 17, 2026
 *      Author: YOUSEF
 */


#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static void (* volatile g_timer0_callBackPtr)(void) = NULL_PTR;
static void (* volatile g_timer1_callBackPtr)(void) = NULL_PTR;
static void (* volatile g_timer2_callBackPtr)(void) = NULL_PTR;

/*******************************************************************************
 *                       Interrupt Service Routines                            *
 *******************************************************************************/

/* Timer0 overflow */
ISR(TIMER0_OVF_vect)
{
    if (g_timer0_callBackPtr != NULL_PTR)
    {
        (*g_timer0_callBackPtr)();
    }
}

/* Timer0 compare match */
ISR(TIMER0_COMP_vect)
{
    if (g_timer0_callBackPtr != NULL_PTR)
    {
        (*g_timer0_callBackPtr)();
    }
}

/* Timer1 overflow */
ISR(TIMER1_OVF_vect)
{
    if (g_timer1_callBackPtr != NULL_PTR)
    {
        (*g_timer1_callBackPtr)();
    }
}

/* Timer1 compare match A */
ISR(TIMER1_COMPA_vect)
{
    if (g_timer1_callBackPtr != NULL_PTR)
    {
        (*g_timer1_callBackPtr)();
    }
}

/* Timer2 overflow */
ISR(TIMER2_OVF_vect)
{
    if (g_timer2_callBackPtr != NULL_PTR)
    {
        (*g_timer2_callBackPtr)();
    }
}

/* Timer2 compare match */
ISR(TIMER2_COMP_vect)
{
    if (g_timer2_callBackPtr != NULL_PTR)
    {
        (*g_timer2_callBackPtr)();
    }
}

/*******************************************************************************
 *                           Private Functions                                 *
 *******************************************************************************/

/* Convert the prescaler option to the CSx2:0 bits of the selected timer */
static uint8 Timer_getClockBits(Timer_ID_Type id, Timer_ClockType clock)
{
    uint8 bits = 0;     /* 0 = no clock */

    if (id == TIMER2_ID)
    {
        switch (clock)
        {
        case TIMER_F_CPU_1:     bits = 1; break;
        case TIMER_F_CPU_8:     bits = 2; break;
        case TIMER_F_CPU_32:    bits = 3; break;
        case TIMER_F_CPU_64:    bits = 4; break;
        case TIMER_F_CPU_128:   bits = 5; break;
        case TIMER_F_CPU_256:   bits = 6; break;
        case TIMER_F_CPU_1024:  bits = 7; break;
        default:                bits = 0; break;
        }
    }
    else
    {
        switch (clock)
        {
        case TIMER_F_CPU_1:     bits = 1; break;
        case TIMER_F_CPU_8:     bits = 2; break;
        case TIMER_F_CPU_64:    bits = 3; break;
        case TIMER_F_CPU_256:   bits = 4; break;
        case TIMER_F_CPU_1024:  bits = 5; break;
        default:                bits = 0; break;
        }
    }

    return bits;
}

/*******************************************************************************
 *                              Functions Definitions                          *
 *******************************************************************************/

void Timer_init(const Timer_ConfigType * Config_Ptr)
{
    uint8 clock_bits = Timer_getClockBits(Config_Ptr->timer_ID, Config_Ptr->timer_clock);

    switch (Config_Ptr->timer_ID)
    {
    case TIMER0_ID:
        TCNT0 = (uint8)(Config_Ptr->timer_InitialValue);
        TIFR  = (1<<TOV0) | (1<<OCF0);                      /* clear pending flags */
        TIMSK &= ~((1<<TOIE0) | (1<<OCIE0));

        if (Config_Ptr->timer_mode == TIMER_COMPARE_MODE)
        {
            OCR0   = (uint8)(Config_Ptr->timer_compare_MatchValue);
            TIMSK |= (1<<OCIE0);
            /* Non-PWM (FOC0=1), CTC mode (WGM01=1), then the clock starts the timer */
            TCCR0  = (1<<FOC0) | (1<<WGM01) | clock_bits;
        }
        else
        {
            TIMSK |= (1<<TOIE0);
            /* Non-PWM (FOC0=1), normal mode */
            TCCR0  = (1<<FOC0) | clock_bits;
        }
        break;

    case TIMER1_ID:
        TCNT1 = Config_Ptr->timer_InitialValue;
        TIFR  = (1<<TOV1) | (1<<OCF1A);
        TIMSK &= ~((1<<TOIE1) | (1<<OCIE1A));
        TCCR1A = (1<<FOC1A) | (1<<FOC1B);                   /* non-PWM */

        if (Config_Ptr->timer_mode == TIMER_COMPARE_MODE)
        {
            OCR1A  = Config_Ptr->timer_compare_MatchValue;
            TIMSK |= (1<<OCIE1A);
            /* CTC mode with OCR1A as top (WGM12=1) */
            TCCR1B = (1<<WGM12) | clock_bits;
        }
        else
        {
            TIMSK |= (1<<TOIE1);
            TCCR1B = clock_bits;
        }
        break;

    case TIMER2_ID:
        TCNT2 = (uint8)(Config_Ptr->timer_InitialValue);
        TIFR  = (1<<TOV2) | (1<<OCF2);
        TIMSK &= ~((1<<TOIE2) | (1<<OCIE2));

        if (Config_Ptr->timer_mode == TIMER_COMPARE_MODE)
        {
            OCR2   = (uint8)(Config_Ptr->timer_compare_MatchValue);
            TIMSK |= (1<<OCIE2);
            TCCR2  = (1<<FOC2) | (1<<WGM21) | clock_bits;
        }
        else
        {
            TIMSK |= (1<<TOIE2);
            TCCR2  = (1<<FOC2) | clock_bits;
        }
        break;

    default:
        /* Invalid timer id: do nothing */
        break;
    }
}

void Timer_deInit(Timer_ID_Type timer_type)
{
    switch (timer_type)
    {
    case TIMER0_ID:
        TCCR0 = 0;
        TCNT0 = 0;
        OCR0  = 0;
        TIMSK &= ~((1<<TOIE0) | (1<<OCIE0));
        g_timer0_callBackPtr = NULL_PTR;
        break;

    case TIMER1_ID:
        TCCR1A = 0;
        TCCR1B = 0;
        TCNT1  = 0;
        OCR1A  = 0;
        TIMSK &= ~((1<<TOIE1) | (1<<OCIE1A));
        g_timer1_callBackPtr = NULL_PTR;
        break;

    case TIMER2_ID:
        TCCR2 = 0;
        TCNT2 = 0;
        OCR2  = 0;
        TIMSK &= ~((1<<TOIE2) | (1<<OCIE2));
        g_timer2_callBackPtr = NULL_PTR;
        break;

    default:
        break;
    }
}

void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID)
{
    switch (a_timer_ID)
    {
    case TIMER0_ID:
        g_timer0_callBackPtr = a_ptr;
        break;
    case TIMER1_ID:
        g_timer1_callBackPtr = a_ptr;
        break;
    case TIMER2_ID:
        g_timer2_callBackPtr = a_ptr;
        break;
    default:
        break;
    }
}
