/*
 * main_2.c
 *
 *  Created on: Nov 15, 2026
 *      Author: YOUSEF
 */


#include "std_types.h"
#include <util/delay.h>
#include "gpio.h"
#include "adc.h"
#include "lm35.h"
#include "uart.h"
#include "i2c.h"
#include "external_eeprom.h"
#include "ultrasonic.h"
#include "dc_motor.h"
#include "main_2.h"

#ifndef F_CPU
#error "F_CPU must be defined (e.g. F_CPU=8000000UL in the project symbols)"
#endif

static boolean       g_monitoringActive = FALSE;

static uint8         g_temperature = 0;
static uint16        g_distance    = 0;
static uint8         g_windowState[NUM_OF_WINDOWS]      = { VFDLS_WINDOW_CLOSED, VFDLS_WINDOW_CLOSED };
static DcMotor_State g_windowMotorState[NUM_OF_WINDOWS] = { OFF, OFF };

static uint8         g_dtcCount = 0;                    /* DTCs stored in the EEPROM */
static boolean       g_dtcLogged[NUM_OF_DTCS] = { FALSE, FALSE };
static boolean       g_currentFault[NUM_OF_DTCS] = { FALSE, FALSE };
static boolean       g_lastSessionFault[NUM_OF_DTCS] = { FALSE, FALSE };

/*******************************************************************************
 *                          DTC Logging (EEPROM)                               *
 *******************************************************************************/

/* Read the DTC log from the EEPROM (it stays saved after a power reset) */
static void Control_loadDtcLog(void)
{
    uint8 count = 0, id = 0, i, j;

    if ((EEPROM_readByte(EEPROM_DTC_COUNT_ADDRESS, &count) == ERROR) ||
        (count > EEPROM_DTC_MAX_COUNT))
    {
        count = 0;      /* error or erased EEPROM (0xFF) */
    }
    g_dtcCount = count;

    for (i = 0; i < count; i++)
    {
        if (EEPROM_readByte(EEPROM_DTC_FIRST_ADDRESS + i, &id) == SUCCESS)
        {
            for (j = 0; j < NUM_OF_DTCS; j++)
            {
                if (id == g_dtcIds[j])
                {
                    g_dtcLogged[j] = TRUE;
                }
            }
        }
    }
}

/* Log a DTC in the EEPROM. Every DTC is logged only once. */
static void Control_logDtc(uint8 dtc_index)
{
    if ((g_dtcLogged[dtc_index] == TRUE) || (g_dtcCount >= EEPROM_DTC_MAX_COUNT))
    {
        return;
    }

    /* Save the DTC id, then update the counter */
    if ((EEPROM_writeByte(EEPROM_DTC_FIRST_ADDRESS + g_dtcCount, g_dtcIds[dtc_index]) == SUCCESS) &&
        (EEPROM_writeByte(EEPROM_DTC_COUNT_ADDRESS, g_dtcCount + 1) == SUCCESS))
    {
        g_dtcCount++;
        g_dtcLogged[dtc_index] = TRUE;
    }
    /* On an EEPROM error the DTC is not marked as logged, so it is retried */
}

/* Fault detection */
static void Control_checkFaults(void)
{
    g_currentFault[0] = ((g_distance != CONTROL_DISTANCE_NO_ECHO) &&
                         (g_distance < CONTROL_DISTANCE_FAULT_CM));
    g_currentFault[1] = (g_temperature > CONTROL_TEMPERATURE_FAULT_C);

    if (g_currentFault[0])
    {
        Control_logDtc(0);      /* P001 - ACCIDENT_MIGHT_HAPPENED */
    }

    if (g_currentFault[1])
    {
        Control_logDtc(1);      /* P002 - ENGINE_HIGH_TEMPERATURE */
    }
}

static void Control_clearSessionFaults(void)
{
    uint8 i;
    for (i = 0; i < NUM_OF_DTCS; i++)
    {
        g_currentFault[i] = FALSE;
        g_lastSessionFault[i] = FALSE;
    }
    (void)EEPROM_writeByte(EEPROM_SESSION_COUNT_ADDRESS, 0);
}

static void Control_saveSessionFaults(void)
{
    uint8 i, count = 0;
    for (i = 0; i < NUM_OF_DTCS; i++)
    {
        g_lastSessionFault[i] = g_currentFault[i];
        if (g_lastSessionFault[i])
        {
            if (EEPROM_writeByte(EEPROM_SESSION_FIRST_ADDRESS + count,
                                 g_dtcIds[i]) == SUCCESS)
                count++;
        }
    }
    (void)EEPROM_writeByte(EEPROM_SESSION_COUNT_ADDRESS, count);
}

static void Control_loadSessionFaults(void)
{
    uint8 count = 0, id, i, j;
    if ((EEPROM_readByte(EEPROM_SESSION_COUNT_ADDRESS, &count) == ERROR) ||
        (count > NUM_OF_DTCS))
        return;
    for (i = 0; i < count; i++)
    {
        if (EEPROM_readByte(EEPROM_SESSION_FIRST_ADDRESS + i, &id) == SUCCESS)
            for (j = 0; j < NUM_OF_DTCS; j++)
                if (id == g_dtcIds[j]) g_lastSessionFault[j] = TRUE;
    }
}

/*******************************************************************************
 *                              Windows Control                                *
 *******************************************************************************/

static void Control_windowsInit(void)
{
    uint8 i;

    for (i = 0; i < NUM_OF_WINDOWS; i++)
    {
        /* Buttons as inputs with the internal pull-up resistor */
        GPIO_setupPinDirection(g_windows[i].open_port,  g_windows[i].open_pin,  PIN_INPUT);
        GPIO_setupPinDirection(g_windows[i].close_port, g_windows[i].close_pin, PIN_INPUT);
        GPIO_writePin(g_windows[i].open_port,  g_windows[i].open_pin,  !WINDOW_BUTTON_PRESSED_LEVEL);
        GPIO_writePin(g_windows[i].close_port, g_windows[i].close_pin, !WINDOW_BUTTON_PRESSED_LEVEL);
    }
}

/* The motor runs while a button is held. The last direction defines the state. */
static void Control_windowsUpdate(void)
{
    uint8 i;
    boolean open_pressed, close_pressed;
    DcMotor_State required;

    for (i = 0; i < NUM_OF_WINDOWS; i++)
    {
        open_pressed  = (GPIO_readPin(g_windows[i].open_port,  g_windows[i].open_pin)  == WINDOW_BUTTON_PRESSED_LEVEL);
        close_pressed = (GPIO_readPin(g_windows[i].close_port, g_windows[i].close_pin) == WINDOW_BUTTON_PRESSED_LEVEL);

        if (open_pressed && !close_pressed)
        {
            required = WINDOW_OPEN_DIRECTION;
            g_windowState[i] = VFDLS_WINDOW_OPEN;
        }
        else if (close_pressed && !open_pressed)
        {
            required = WINDOW_CLOSE_DIRECTION;
            g_windowState[i] = VFDLS_WINDOW_CLOSED;
        }
        else
        {
            required = OFF;    /* nothing pressed, or both pressed */
        }

        /* Call the motor driver only when the required state changes */
        if (required != g_windowMotorState[i])
        {
            DcMotor_Rotate(g_motors, g_windows[i].motor, required);
            g_windowMotorState[i] = required;
        }
    }
}

static void Control_windowsStop(void)
{
    uint8 i;

    for (i = 0; i < NUM_OF_WINDOWS; i++)
    {
        DcMotor_Rotate(g_motors, g_windows[i].motor, OFF);
        g_windowMotorState[i] = OFF;
    }
}

/*******************************************************************************
 *                          UART Commands from HMI ECU                         *
 *******************************************************************************/

static void Control_sendLiveValues(void)
{
    UART_sendByte(g_temperature);
    UART_sendByte((uint8)(g_distance >> 8));
    UART_sendByte((uint8)(g_distance));
    UART_sendByte(g_windowState[0]);
    UART_sendByte(g_windowState[1]);
}

static void Control_sendLoggedFaults(void)
{
    uint8 i, count = 0;
    const boolean *faults = g_monitoringActive ? g_currentFault : g_lastSessionFault;

    for (i = 0; i < NUM_OF_DTCS; i++) if (faults[i]) count++;
    UART_sendByte(count);
    for (i = 0; i < NUM_OF_DTCS; i++)
    {
        if (faults[i]) UART_sendByte(g_dtcIds[i]);
    }
}

static void Control_processCommand(void)
{
    uint8 command = UART_recieveByte();

    switch (command)
    {
    case VFDLS_CMD_START_MONITORING:
        if (!g_monitoringActive)
        {
            Control_clearSessionFaults();
            g_temperature = 0;
            g_distance = 0;
        }
        g_monitoringActive = TRUE;
        break;

    case VFDLS_CMD_STOP_MONITORING:
        if (g_monitoringActive) Control_saveSessionFaults();
        g_monitoringActive = FALSE;
        Control_windowsStop();
        break;

    case VFDLS_CMD_SEND_LIVE_VALUES:
        Control_sendLiveValues();
        break;

    case VFDLS_CMD_SEND_LOGGED_FAULTS:
        Control_sendLoggedFaults();
        break;

    default:

        break;
    }
}


int main(void)
{
    ADC_ConfigType  adc_config  = {ADC_REF_INTERNAL_2_56V, ADC_PRESCALER_64};
    TWI_ConfigType  twi_config  = {CONTROL_TWI_OWN_ADDRESS, CONTROL_TWI_BIT_RATE};
    UART_ConfigType uart_config = {UART_8_BIT_DATA, UART_PARITY_DISABLED,
                                   UART_ONE_STOP_BIT, CONTROL_UART_BAUD_RATE};

    ADC_init(&adc_config);
    TWI_init(&twi_config);
    UART_init(&uart_config);
    DcMotor_init(g_motors, NUM_OF_WINDOWS, WINDOW_MOTOR_SPEED);
    Ultrasonic_init();
    Control_windowsInit();

    /* Restore the DTC log saved in the EEPROM */
    Control_loadDtcLog();
    Control_loadSessionFaults();

    GPIO_setupPinDirection( MOTORS_PORT_ID ,MOTOR1_EN_PIN_ID , PIN_OUTPUT);
    GPIO_writePin(MOTORS_PORT_ID,MOTOR1_EN_PIN_ID,LOGIC_HIGH);
    while (1)
    {

        /* 1. Command from the HMI ECU (non blocking check) */
        if (UART_isDataReady())
        {
            Control_processCommand();
        }

        /* 2. Monitoring */
        if (g_monitoringActive == TRUE)
        {
            g_temperature = LM35_getTemperature();
            g_distance    = Ultrasonic_readDistance();

            Control_checkFaults();
            Control_windowsUpdate();
        }

        _delay_ms(CONTROL_LOOP_DELAY_MS);
    }
}



