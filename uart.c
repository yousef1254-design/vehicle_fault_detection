/*
 * uart.c
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */

#include "uart.h"
#include "common_macros.h"
#include <avr/io.h>

#ifndef F_CPU
#error "F_CPU must be defined (e.g. F_CPU=8000000UL in the project symbols)"
#endif

void UART_init(const UART_ConfigType * Config_Ptr)
{
    uint16 ubrr_value = 0;

#if (UART_DOUBLE_SPEED_MODE == 1)
    /* Double speed: U2X = 1, UBRR = F_CPU/(8*baud) - 1 (rounded) */
    UCSRA = (1<<U2X);
    ubrr_value = (uint16)(((F_CPU + (4UL * Config_Ptr->baud_rate)) /
                           (8UL * Config_Ptr->baud_rate)) - 1);
#else
    UCSRA = 0;
    ubrr_value = (uint16)(((F_CPU + (8UL * Config_Ptr->baud_rate)) /
                           (16UL * Config_Ptr->baud_rate)) - 1);
#endif

    /* Enable the receiver and the transmitter (no interrupts) */
    UCSRB = (1<<RXEN) | (1<<TXEN);

    /* URSEL = 1 to write in UCSRC, asynchronous mode (UMSEL = 0),
     * then parity (UPM1:0), stop bits (USBS) and data size (UCSZ1:0) */
    UCSRC = (1<<URSEL)
          | ((Config_Ptr->parity)   << UPM0)
          | ((Config_Ptr->stop_bit) << USBS)
          | ((Config_Ptr->bit_data) << UCSZ0);

    /* Baud rate registers (URSEL = 0 in UBRRH) */
    UBRRH = (uint8)(ubrr_value >> 8);
    UBRRL = (uint8)(ubrr_value);
}

void UART_sendByte(const uint8 data)
{
    /* Wait until the transmit buffer is empty (UDRE = 1) */
    while (BIT_IS_CLEAR(UCSRA, UDRE));

    UDR = data;
}

uint8 UART_recieveByte(void)
{
    /* Wait until a byte is received (RXC = 1) */
    while (BIT_IS_CLEAR(UCSRA, RXC));

    return UDR;
}

boolean UART_isDataReady(void)
{
    return (BIT_IS_SET(UCSRA, RXC)) ? TRUE : FALSE;
}

void UART_sendString(const uint8 *Str)
{
    uint8 i = 0;

    while (Str[i] != '\0')
    {
        UART_sendByte(Str[i]);
        i++;
    }
}

void UART_receiveString(uint8 *Str)
{
    uint8 i = 0;

    Str[i] = UART_recieveByte();
    while (Str[i] != UART_STRING_TERMINATOR)
    {
        i++;
        Str[i] = UART_recieveByte();
    }

    /* Replace the terminator with the string end */
    Str[i] = '\0';
}
