/*
 * dc_motor.h
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */

#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_

#include "std_types.h"
#include "timer.h"
typedef enum
{
	OFF,CW,CCW
}DcMotor_State;

typedef enum
{
	MOTOR1,
	MOTOR2
} DcMotor_ID;

typedef struct
{
	uint8 port_id;
	uint8 in1_pin;
	uint8 in2_pin;
	uint8 en_pin;
} DcMotor_Config;



void DcMotor_init(const DcMotor_Config *motors,uint8 no_of_motors, uint8 speed);
void DcMotor_Rotate(const DcMotor_Config *motors, DcMotor_ID motor, DcMotor_State state);
void DcMotor_DeInit(const DcMotor_Config *motors,uint8 no_of_motors);


#endif /* HAL_MOTOR_H_ */
