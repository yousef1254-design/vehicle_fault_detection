/*
 * external_eeprom.h
 *
 *  Created on: Nov 15, 2026
 *      Author: YOUSEF
 */

#ifndef EXTERNAL_EEPROM_H_
#define EXTERNAL_EEPROM_H_

#include "std_types.h"

/* 24C16: control code 1010, the 3 next bits are address bits A10:A8 (block select) */
#define EEPROM_DEVICE_ADDRESS       0xA0

/* Time to wait after each write (internal write cycle, 5ms for 24C16) */
#define EEPROM_WRITE_CYCLE_MS       10

#define SUCCESS                     1
#define ERROR                       0



/* Write one byte at the required address (0 -> 2047). Returns SUCCESS or ERROR. */
uint8 EEPROM_writeByte(uint16 u16addr, uint8 u8data);

/* Read one byte from the required address (0 -> 2047). Returns SUCCESS or ERROR. */
uint8 EEPROM_readByte(uint16 u16addr, uint8 *u8data);

#endif /* EXTERNAL_EEPROM_H_ */
