/*
 * vfdls_protocol.h
 *
 *  Created on: Nov 15, 2026
 *      Author: YOUSEF
 */


#ifndef VFDLS_PROTOCOL_H_
#define VFDLS_PROTOCOL_H_

/* Commands: HMI ECU -> Control ECU */
#define VFDLS_CMD_START_MONITORING      1
#define VFDLS_CMD_SEND_LIVE_VALUES      2
#define VFDLS_CMD_SEND_LOGGED_FAULTS    3
#define VFDLS_CMD_STOP_MONITORING       4

/* Window states */
#define VFDLS_WINDOW_CLOSED             0
#define VFDLS_WINDOW_OPEN               1

/* Diagnostic Trouble Codes ids (P001, P002, ...) */
#define VFDLS_DTC_P001_ID               1   /* ACCIDENT_MIGHT_HAPPENED  : Distance < 10 cm */
#define VFDLS_DTC_P002_ID               2   /* ENGINE_HIGH_TEMPERATURE  : Temp > 90 C      */



#define CONTROL_UART_BAUD_RATE          9600

/* Fault conditions */
#define CONTROL_DISTANCE_FAULT_CM       10      /* P001: distance < 10 cm     */
#define CONTROL_DISTANCE_NO_ECHO        0       /* value returned when no echo */
#define CONTROL_TEMPERATURE_FAULT_C     90      /* P002: temperature > 90 C   */

/* Main loop period. The ultrasonic needs at least 60ms between two triggers
 * (the echo wait of Ultrasonic_readDistance is part of it). */
#define CONTROL_LOOP_DELAY_MS           50

/* I2C configuration */
#define CONTROL_TWI_OWN_ADDRESS         0x01
#define CONTROL_TWI_BIT_RATE            TWI_BIT_RATE_400KBPS

/* EEPROM DTC log layout:
 *   address 0          : number of logged DTCs
 *   address 1 -> N     : DTC id of each logged fault (each DTC is logged once) */
#define EEPROM_DTC_COUNT_ADDRESS        0x0000
#define EEPROM_DTC_FIRST_ADDRESS        0x0001
#define EEPROM_DTC_MAX_COUNT            100

/* Last monitoring session (separate from the permanent DTC history). */
#define EEPROM_SESSION_COUNT_ADDRESS     0x0100
#define EEPROM_SESSION_FIRST_ADDRESS     0x0101

/* Windows push buttons (internal pull-up, pressed = LOW) */
#define WINDOW_BUTTON_PRESSED_LEVEL     LOGIC_LOW

#define WINDOW1_OPEN_BTN_PORT_ID        PORTB_ID
#define WINDOW1_OPEN_BTN_PIN_ID         PIN0_ID
#define WINDOW1_CLOSE_BTN_PORT_ID       PORTB_ID
#define WINDOW1_CLOSE_BTN_PIN_ID        PIN1_ID

#define WINDOW2_OPEN_BTN_PORT_ID        PORTB_ID
#define WINDOW2_OPEN_BTN_PIN_ID         PIN2_ID
#define WINDOW2_CLOSE_BTN_PORT_ID       PORTB_ID
#define WINDOW2_CLOSE_BTN_PIN_ID        PIN3_ID

/* DC motors pins (L293D): each motor has IN1, IN2 and its own EN on PORTA */
#define MOTORS_PORT_ID                  PORTA_ID
#define MOTOR1_IN1_PIN_ID               PIN0_ID
#define MOTOR1_IN2_PIN_ID               PIN1_ID
#define MOTOR1_EN_PIN_ID                PIN5_ID
#define MOTOR2_IN1_PIN_ID               PIN3_ID
#define MOTOR2_IN2_PIN_ID               PIN4_ID
#define MOTOR2_EN_PIN_ID                PIN5_ID

/* Motor direction that opens / closes a window, and the motors speed */
#define WINDOW_OPEN_DIRECTION           CW
#define WINDOW_CLOSE_DIRECTION          CCW
#define WINDOW_MOTOR_SPEED              100     /* always maximum speed (%) */

#define NUM_OF_WINDOWS                  2
#define NUM_OF_DTCS                     2



typedef struct
{
    uint8      open_port;
    uint8      open_pin;
    uint8      close_port;
    uint8      close_pin;
    DcMotor_ID motor;
}Window_ConfigType;

static const Window_ConfigType g_windows[NUM_OF_WINDOWS] =
{
    { WINDOW1_OPEN_BTN_PORT_ID, WINDOW1_OPEN_BTN_PIN_ID,
      WINDOW1_CLOSE_BTN_PORT_ID, WINDOW1_CLOSE_BTN_PIN_ID, MOTOR1 },
    { WINDOW2_OPEN_BTN_PORT_ID, WINDOW2_OPEN_BTN_PIN_ID,
      WINDOW2_CLOSE_BTN_PORT_ID, WINDOW2_CLOSE_BTN_PIN_ID, MOTOR2 }
};

/* Motors configuration for the DC motor driver (index = DcMotor_ID) */
static const DcMotor_Config g_motors[NUM_OF_WINDOWS] =
{
    { MOTORS_PORT_ID, MOTOR1_IN1_PIN_ID, MOTOR1_IN2_PIN_ID, MOTOR1_EN_PIN_ID },
    { MOTORS_PORT_ID, MOTOR2_IN1_PIN_ID, MOTOR2_IN2_PIN_ID, MOTOR2_EN_PIN_ID }
};

/* DTCs supported by the system */
static const uint8 g_dtcIds[NUM_OF_DTCS] = { VFDLS_DTC_P001_ID, VFDLS_DTC_P002_ID };




#endif /* VFDLS_PROTOCOL_H_ */
