/*
 * uart.h
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */

#ifndef UART_H_
#define UART_H_

#include "std_types.h"

/* 1: use double speed mode (U2X=1) -> UBRR = F_CPU/(8*baud) - 1
 * 0: normal speed mode    (U2X=0) -> UBRR = F_CPU/(16*baud) - 1 */
#define UART_DOUBLE_SPEED_MODE      1

/* Character that terminates a received string in UART_receiveString() */
#define UART_STRING_TERMINATOR      '#'


/* The enum value is written directly in the UCSZ1:0 bits */
typedef enum
{
    UART_5_BIT_DATA,
    UART_6_BIT_DATA,
    UART_7_BIT_DATA,
    UART_8_BIT_DATA
}UART_BitDataType;

/* The enum value is written directly in the UPM1:0 bits */
typedef enum
{
    UART_PARITY_DISABLED = 0,
    UART_PARITY_EVEN     = 2,
    UART_PARITY_ODD      = 3
}UART_ParityType;

/* The enum value is written directly in the USBS bit */
typedef enum
{
    UART_ONE_STOP_BIT,
    UART_TWO_STOP_BITS
}UART_StopBitType;

typedef uint32 UART_BaudRateType;   /* e.g. 9600, 19200, 115200 */

typedef struct
{
    UART_BitDataType  bit_data;
    UART_ParityType   parity;
    UART_StopBitType  stop_bit;
    UART_BaudRateType baud_rate;
}UART_ConfigType;


/*
 * Description :
 * Initialize the UART driver (data bits, parity, stop bits and baud rate)
 * using the configuration structure. Transmitter and receiver are enabled.
 */
void UART_init(const UART_ConfigType * Config_Ptr);

/* Send one byte (polling). */
void UART_sendByte(const uint8 data);

/* Receive one byte (polling). */
uint8 UART_recieveByte(void);

/* Non-blocking: TRUE if a byte was received and is waiting to be read. */
boolean UART_isDataReady(void);

/* Send a null-terminated string byte by byte. */
void UART_sendString(const uint8 *Str);

/* Receive a string until UART_STRING_TERMINATOR ('#'), which is replaced by '\0'. */
void UART_receiveString(uint8 *Str);

#endif /* UART_H_ */
