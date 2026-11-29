/*
 * external_eeprom.c
 *
 *  Created on: Nov 15, 2026
 *      Author: YOUSEF
 */


#include "external_eeprom.h"
#include "i2c.h"
#include <util/delay.h>

#ifndef F_CPU
#error "F_CPU must be defined (e.g. F_CPU=8000000UL in the project symbols)"
#endif

uint8 EEPROM_writeByte(uint16 u16addr, uint8 u8data)
{
    /* Send the start bit */
    TWI_start();
    if (TWI_getStatus() != TWI_START)
    {
        return ERROR;
    }

    /* Device address + A10:A8 (bits 10:8 of the memory address) + Write (R/W = 0) */
    TWI_writeByte((uint8)(EEPROM_DEVICE_ADDRESS | ((u16addr & 0x0700) >> 7)));
    if (TWI_getStatus() != TWI_MT_SLA_W_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    /* Memory location (low 8 bits) */
    TWI_writeByte((uint8)(u16addr));
    if (TWI_getStatus() != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    /* The data */
    TWI_writeByte(u8data);
    if (TWI_getStatus() != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_stop();

    /* Wait for the internal write cycle */
    _delay_ms(EEPROM_WRITE_CYCLE_MS);

    return SUCCESS;
}

uint8 EEPROM_readByte(uint16 u16addr, uint8 *u8data)
{
    /* Send the start bit */
    TWI_start();
    if (TWI_getStatus() != TWI_START)
    {
        return ERROR;
    }

    /* Device address + A10:A8 + Write (to set the memory address) */
    TWI_writeByte((uint8)(EEPROM_DEVICE_ADDRESS | ((u16addr & 0x0700) >> 7)));
    if (TWI_getStatus() != TWI_MT_SLA_W_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    /* Memory location (low 8 bits) */
    TWI_writeByte((uint8)(u16addr));
    if (TWI_getStatus() != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    /* Repeated start to change to read mode */
    TWI_start();
    if (TWI_getStatus() != TWI_REP_START)
    {
        TWI_stop();
        return ERROR;
    }

    /* Device address + A10:A8 + Read (R/W = 1) */
    TWI_writeByte((uint8)(EEPROM_DEVICE_ADDRESS | ((u16addr & 0x0700) >> 7) | 1));
    if (TWI_getStatus() != TWI_MT_SLA_R_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    /* Read one byte and answer with NACK (last byte) */
    *u8data = TWI_readByteWithNACK();
    if (TWI_getStatus() != TWI_MR_DATA_NACK)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_stop();

    return SUCCESS;
}
