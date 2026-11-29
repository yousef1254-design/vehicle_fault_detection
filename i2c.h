/*
 * i2c.h
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */

#ifndef I2C_H_
#define I2C_H_

#include "std_types.h"

typedef uint8  TWI_AddressType;     /* 7-bit own address (written in TWAR7:1) */
typedef uint32 TWI_BaudRateType;    /* SCL frequency in Hz                    */

/* Common SCL frequencies */
#define TWI_BIT_RATE_100KBPS        100000UL
#define TWI_BIT_RATE_400KBPS        400000UL

typedef struct
{
    TWI_AddressType  address;
    TWI_BaudRateType bit_rate;
}TWI_ConfigType;

#define TWI_START               0x08    /* start has been sent                       */
#define TWI_REP_START           0x10    /* repeated start has been sent              */
#define TWI_MT_SLA_W_ACK        0x18    /* Master transmit ( slave address + Write request ) to slave + ACK received */
#define TWI_MT_SLA_R_ACK        0x40    /* Master transmit ( slave address + Read request ) to slave + ACK received  */
#define TWI_MT_DATA_ACK         0x28    /* Master transmit data and ACK has been received from Slave */
#define TWI_MR_DATA_ACK         0x50    /* Master received data and send ACK to slave  */
#define TWI_MR_DATA_NACK        0x58    /* Master received data but doesn't send ACK to slave */

/*
 * Description : Initialize the TWI using the configuration structure.
 *               SCL = F_CPU / (16 + 2 * TWBR) with prescaler 1.
 */
void TWI_init(const TWI_ConfigType * Config_Ptr);

void  TWI_start(void);
void  TWI_stop(void);
void  TWI_writeByte(uint8 data);
uint8 TWI_readByteWithACK(void);
uint8 TWI_readByteWithNACK(void);
uint8 TWI_getStatus(void);

#endif /* I2C_H_ */
