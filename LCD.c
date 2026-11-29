/*
 * LCD.c
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */

#include <util/delay.h>
#include <stdlib.h>
#include "common_macros.h"
#include "LCD.h"
#include "gpio.h"

#ifndef F_CPU
#error "F_CPU must be defined (e.g. F_CPU=8000000UL in the project symbols)"
#endif

void LCD_init(void)
{
    /* Configure the direction for RS and E pins as output pins */
    GPIO_setupPinDirection(LCD_RS_PORT_ID, LCD_RS_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(LCD_E_PORT_ID,  LCD_E_PIN_ID,  PIN_OUTPUT);

    _delay_ms(20);      /* LCD Power ON delay always > 15ms */

#if (LCD_DATA_BITS_MODE == 4)
    /* Configure 4 pins in the data port as output pins */
    GPIO_setupPinDirection(LCD_DATA_PORT_ID, LCD_DB4_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(LCD_DATA_PORT_ID, LCD_DB5_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(LCD_DATA_PORT_ID, LCD_DB6_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(LCD_DATA_PORT_ID, LCD_DB7_PIN_ID, PIN_OUTPUT);

    /* Send for 4 bit initialization of LCD */
    LCD_sendCommand(LCD_TWO_LINES_FOUR_BITS_MODE_INIT1);
    LCD_sendCommand(LCD_TWO_LINES_FOUR_BITS_MODE_INIT2);

    /* use 2-lines (also used for 4-lines LCDs) + 4-bits Data Mode + 5*7 dot display Mode */
    LCD_sendCommand(LCD_TWO_LINES_FOUR_BITS_MODE);

#elif (LCD_DATA_BITS_MODE == 8)
    /* Configure the data port as output port */
    GPIO_setupPortDirection(LCD_DATA_PORT_ID, PORT_OUTPUT);

    /* use 2-lines (also used for 4-lines LCDs) + 8-bits Data Mode + 5*7 dot display Mode */
    LCD_sendCommand(LCD_TWO_LINES_EIGHT_BITS_MODE);
#endif

    LCD_sendCommand(LCD_CURSOR_OFF);        /* cursor off */
    LCD_sendCommand(LCD_CLEAR_COMMAND);     /* clear LCD at the beginning */
}

void LCD_sendCommand(uint8 command)
{
    GPIO_writePin(LCD_RS_PORT_ID, LCD_RS_PIN_ID, LOGIC_LOW);    /* Instruction Mode RS=0 */
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_HIGH);     /* Enable LCD E=1 */
    _delay_ms(1);

#if (LCD_DATA_BITS_MODE == 4)
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB4_PIN_ID, GET_BIT(command,4));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB5_PIN_ID, GET_BIT(command,5));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB6_PIN_ID, GET_BIT(command,6));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB7_PIN_ID, GET_BIT(command,7));

    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);      /* Disable LCD E=0 */
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_HIGH);     /* Enable LCD E=1 */
    _delay_ms(1);

    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB4_PIN_ID, GET_BIT(command,0));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB5_PIN_ID, GET_BIT(command,1));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB6_PIN_ID, GET_BIT(command,2));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB7_PIN_ID, GET_BIT(command,3));

    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);      /* Disable LCD E=0 */
    _delay_ms(1);

#elif (LCD_DATA_BITS_MODE == 8)
    GPIO_writePort(LCD_DATA_PORT_ID, command);                  /* out the command on D0 --> D7 */
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);      /* Disable LCD E=0 */
    _delay_ms(1);
#endif
}

void LCD_displayCharacter(uint8 data)
{
    GPIO_writePin(LCD_RS_PORT_ID, LCD_RS_PIN_ID, LOGIC_HIGH);   /* Data Mode RS=1 */
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_HIGH);     /* Enable LCD E=1 */
    _delay_ms(1);

#if (LCD_DATA_BITS_MODE == 4)
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB4_PIN_ID, GET_BIT(data,4));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB5_PIN_ID, GET_BIT(data,5));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB6_PIN_ID, GET_BIT(data,6));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB7_PIN_ID, GET_BIT(data,7));

    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_HIGH);
    _delay_ms(1);

    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB4_PIN_ID, GET_BIT(data,0));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB5_PIN_ID, GET_BIT(data,1));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB6_PIN_ID, GET_BIT(data,2));
    GPIO_writePin(LCD_DATA_PORT_ID, LCD_DB7_PIN_ID, GET_BIT(data,3));

    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);
    _delay_ms(1);

#elif (LCD_DATA_BITS_MODE == 8)
    GPIO_writePort(LCD_DATA_PORT_ID, data);                     /* out the data on D0 --> D7 */
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);
    _delay_ms(1);
#endif
}

void LCD_displayString(const char *Str)
{
    uint8 i = 0;

    while (Str[i] != '\0')
    {
        LCD_displayCharacter(Str[i]);
        i++;
    }
}

void LCD_moveCursor(uint8 row, uint8 col)
{
    uint8 lcd_memory_address = col;

    /* DDRAM start address of each row for a 4x16 LCD */
    switch (row)
    {
    case 0:
        lcd_memory_address = col;
        break;
    case 1:
        lcd_memory_address = col + 0x40;
        break;
    case 2:
        lcd_memory_address = col + 0x10;
        break;
    case 3:
        lcd_memory_address = col + 0x50;
        break;
    default:
        break;
    }

    /* Move the LCD cursor to this specific address */
    LCD_sendCommand(lcd_memory_address | LCD_SET_CURSOR_LOCATION);
}

void LCD_displayStringRowColumn(uint8 row, uint8 col, const char *Str)
{
    LCD_moveCursor(row, col);   /* go to the required LCD position */
    LCD_displayString(Str);     /* display the string */
}

void LCD_intgerToString(int data)
{
    char buff[16];              /* String to hold the ASCII result */

    itoa(data, buff, 10);       /* convert the integer to ASCII, 10 for decimal */
    LCD_displayString(buff);    /* Display the string */
}

void LCD_clearScreen(void)
{
    LCD_sendCommand(LCD_CLEAR_COMMAND);     /* Send clear display command */
}
