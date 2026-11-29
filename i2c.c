/*
 * i2c.c
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */


#include "i2c.h"
#include "common_macros.h"
#include <avr/io.h>

#ifndef F_CPU
#error "F_CPU must be defined (e.g. F_CPU=8000000UL in the project symbols)"
#endif

void TWI_init(const TWI_ConfigType * Config_Ptr)
{
    uint32 twbr_value = (F_CPU / Config_Ptr->bit_rate);

    /* SCL = F_CPU / (16 + 2*TWBR) with prescaler = 1  ->  TWBR = (F_CPU/SCL - 16) / 2 */
    TWBR = (twbr_value > 16) ? (uint8)((twbr_value - 16) / 2) : 0;

    /* Prescaler = 1 (TWPS1:0 = 0) */
    TWSR = 0x00;

    /* Own address (7 bits) in TWAR7:1, general call recognition disabled */
    TWAR = (uint8)((Config_Ptr->address) << 1);

    /* Enable the TWI */
    TWCR = (1<<TWEN);
}

void TWI_start(void)
{
    /* Clear the flag, send the start bit, enable the TWI */
    TWCR = (1<<TWINT) | (1<<TWSTA) | (1<<TWEN);

    /* Wait until the start bit is sent */
    while (BIT_IS_CLEAR(TWCR, TWINT));
}

void TWI_stop(void)
{
    /* Clear the flag, send the stop bit, enable the TWI */
    TWCR = (1<<TWINT) | (1<<TWSTO) | (1<<TWEN);
}

void TWI_writeByte(uint8 data)
{
    TWDR = data;

    /* Clear the flag and enable the TWI to send the data */
    TWCR = (1<<TWINT) | (1<<TWEN);

    /* Wait until the byte is sent */
    while (BIT_IS_CLEAR(TWCR, TWINT));
}

uint8 TWI_readByteWithACK(void)
{
    /* Clear the flag, enable the TWI and the ACK bit */
    TWCR = (1<<TWINT) | (1<<TWEN) | (1<<TWEA);

    /* Wait until a byte is received */
    while (BIT_IS_CLEAR(TWCR, TWINT));

    return TWDR;
}

uint8 TWI_readByteWithNACK(void)
{
    /* Clear the flag and enable the TWI (no ACK) */
    TWCR = (1<<TWINT) | (1<<TWEN);

    /* Wait until a byte is received */
    while (BIT_IS_CLEAR(TWCR, TWINT));

    return TWDR;
}

uint8 TWI_getStatus(void)
{
    /* Mask the prescaler bits, keep only the 5 status bits */
    return (TWSR & 0xF8);
}
