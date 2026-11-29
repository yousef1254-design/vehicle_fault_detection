/*
 * dc_motor.c
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */

#include <avr/io.h>
#include "DC_MOTOR.h"
#include "common_macros.h"
#include "gpio.h"
#include "pwm.h"


void DcMotor_init(const DcMotor_Config *motors,uint8 no_of_motors, uint8 speed)
{
	for (uint8 i = 0; i < no_of_motors; i++)
	{
		GPIO_setupPinDirection(motors[i].port_id, motors[i].in1_pin, PIN_OUTPUT);
		GPIO_setupPinDirection(motors[i].port_id, motors[i].in2_pin, PIN_OUTPUT);
		GPIO_setupPinDirection(motors[i].port_id, motors[i].en_pin, PIN_OUTPUT);

		GPIO_writePin(motors[i].port_id, motors[i].in1_pin, LOGIC_LOW);
		GPIO_writePin(motors[i].port_id, motors[i].in2_pin, LOGIC_LOW);
		GPIO_writePin(motors[i].port_id, motors[i].en_pin, LOGIC_LOW);
	}
	PWM_Timer0_Start(speed);
}

void DcMotor_Rotate(const DcMotor_Config *motors, DcMotor_ID motor, DcMotor_State state )
{
	switch (state)
	{
	case CW:
		GPIO_writePin(motors[motor].port_id, motors[motor].in1_pin, LOGIC_HIGH);
		GPIO_writePin(motors[motor].port_id, motors[motor].in2_pin, LOGIC_LOW);
		break;

	case CCW:
		GPIO_writePin(motors[motor].port_id, motors[motor].in1_pin, LOGIC_LOW);
		GPIO_writePin(motors[motor].port_id, motors[motor].in2_pin, LOGIC_HIGH);
		break;

	case OFF:
		GPIO_writePin(motors[motor].port_id, motors[motor].in1_pin, LOGIC_LOW);
		GPIO_writePin(motors[motor].port_id, motors[motor].in2_pin, LOGIC_LOW);
		break;
	}
}


void DcMotor_DeInit(const DcMotor_Config *motors,uint8 no_of_motors)
{
	for(uint8 i = 0; i < no_of_motors; i++)
	{
		GPIO_setupPinDirection(motors[i].port_id, motors[i].in1_pin, PIN_INPUT);
		GPIO_setupPinDirection(motors[i].port_id, motors[i].in2_pin, PIN_INPUT);
		GPIO_setupPinDirection(motors[i].port_id, motors[i].en_pin,  PIN_INPUT);

		GPIO_writePin(motors[i].port_id, motors[i].in1_pin, LOGIC_LOW);
		GPIO_writePin(motors[i].port_id, motors[i].in2_pin, LOGIC_LOW);
		GPIO_writePin(motors[i].port_id, motors[i].en_pin,  LOGIC_LOW);

	}
	Timer_deInit(TIMER0_ID);
}



