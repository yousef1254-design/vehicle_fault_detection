/*
 * main_1.c
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */
#include "std_types.h"
#include <avr/io.h>
#include <string.h>
#include "LCD.h"
#include "keypad.h"
#include "uart.h"
#include "timer.h"
#include "main_1.h"

#ifndef F_CPU
#error "F_CPU must be defined "
#endif



/* Timer1 call back: called every second */
static void HMI_timerCallBack(void)
{
    g_seconds++;
}

/* Start counting seconds from zero */
static void HMI_startSecondsTimer(void)
{
    Timer_ConfigType timer_config =
    {
        0,                          /* initial value        */
        HMI_TIMER_COMPARE_VALUE,    /* compare match value  */
        TIMER1_ID,
        TIMER_F_CPU_256,
        TIMER_COMPARE_MODE
    };

    g_seconds = 0;
    Timer_setCallBack(HMI_timerCallBack, TIMER1_ID);
    Timer_init(&timer_config);
}

static void HMI_stopSecondsTimer(void)
{
    Timer_deInit(TIMER1_ID);
}

/* Blocking wait for the required number of seconds */
static void HMI_waitSeconds(uint8 seconds)
{
    HMI_startSecondsTimer();
    while (g_seconds < seconds);
    HMI_stopSecondsTimer();
}


/* Write one full LCD row  */
static void HMI_showLine(uint8 row, const char *str)
{
    uint8   i;
    boolean end = FALSE;

    LCD_moveCursor(row, 0);
    for (i = 0; i < HMI_LCD_COLUMNS; i++)
    {
        if ((end == FALSE) && (str[i] == '\0'))
        {
            end = TRUE;
        }
        LCD_displayCharacter((end == TRUE) ? ' ' : (uint8)str[i]);
    }
}

/* Write the four LCD rows */
static void HMI_showScreen(const char *l0, const char *l1, const char *l2, const char *l3)
{
    HMI_showLine(0, l0);
    HMI_showLine(1, l1);
    HMI_showLine(2, l2);
    HMI_showLine(3, l3);
}

static void HMI_displayMenu(void)
{
    HMI_showScreen(TXT_MENU_1, TXT_MENU_2, TXT_MENU_3, TXT_MENU_4);
}

static void HMI_requestLiveValues(uint8 *temp, uint16 *distance, uint8 *win1, uint8 *win2)
{
    uint8 high, low;

    UART_sendByte(VFDLS_CMD_SEND_LIVE_VALUES);

    *temp = UART_recieveByte();
    high  = UART_recieveByte();
    low   = UART_recieveByte();
    *distance = ((uint16)high << 8) | low;
    *win1 = UART_recieveByte();
    *win2 = UART_recieveByte();
}

/* Returns the number of DTCs stored in codes[] */
static uint8 HMI_requestFaults(uint8 *codes)
{
    uint8 count, i, code;

    UART_sendByte(VFDLS_CMD_SEND_LOGGED_FAULTS);

    count = UART_recieveByte();
    for (i = 0; i < count; i++)
    {
        code = UART_recieveByte();
        if (i < HMI_MAX_FAULTS)
        {
            codes[i] = code;
        }
    }

    return (count > HMI_MAX_FAULTS) ? HMI_MAX_FAULTS : count;
}


/* Total number of lines of the faults list */
static uint8 HMI_getFaultsLinesCount(uint8 count)
{
    /* title + faults (or "no faults" line) + end line */
    return (count == 0) ? 3 : (count + 2);
}

/* Build the text of one DTC line, e.g. "P001: TooClose" */
static void HMI_buildFaultText(uint8 code, char *buf)
{
    buf[0] = 'P';
    buf[1] = '0' + ((code / 100) % 10);
    buf[2] = '0' + ((code / 10) % 10);
    buf[3] = '0' + (code % 10);
    buf[4] = ':';
    buf[5] = ' ';
    buf[6] = '\0';

    switch (code)
    {
    case VFDLS_DTC_P001_ID:
        strcat(buf, TXT_FAULT_P001);
        break;
    case VFDLS_DTC_P002_ID:
        strcat(buf, TXT_FAULT_P002);
        break;
    default:
        strcat(buf, TXT_FAULT_UNKNOWN);
        break;
    }
}

/* Get the text of line number "index" of the faults list */
static void HMI_getFaultLine(uint8 index, const uint8 *codes, uint8 count, char *buf)
{
    uint8 last = HMI_getFaultsLinesCount(count) - 1;

    if (index == 0)
    {
        strcpy(buf, TXT_FAULTS_TITLE);
    }
    else if (index == last)
    {
        strcpy(buf, TXT_FAULTS_END);
    }
    else if (count == 0)
    {
        strcpy(buf, TXT_FAULTS_NONE);
    }
    else
    {
        HMI_buildFaultText(codes[index - 1], buf);
    }
}


/* Key 1 */
static void HMI_startOperation(void)
{
    UART_sendByte(VFDLS_CMD_START_MONITORING);
    g_monitoringActive = TRUE;

    HMI_showScreen(TXT_STARTED_1, TXT_STARTED_2, TXT_STARTED_3, TXT_STARTED_4);
    HMI_waitSeconds(HMI_SCREEN_TIME_SEC);
}

/* Key 2 */
static void HMI_displayValues(void)
{
    uint8  key, last_second, second;
    uint8  temp = 0, win1 = 0, win2 = 0;
    uint16 distance = 0;

#if (HMI_REQUIRE_MONITORING_FOR_VALUES == 1)
    if (g_monitoringActive == FALSE)
    {
        HMI_showScreen(TXT_NOT_ACTIVE_1, TXT_NOT_ACTIVE_2, TXT_NOT_ACTIVE_3, "");
        HMI_waitSeconds(HMI_MESSAGE_TIME_SEC);
        return;
    }
#endif

    do
    {
        /* Fixed labels */
        HMI_showScreen("Temp:", "Distance:", "Win1:", "Win2:");

        /* Refresh the live values every second for 10 seconds */
        HMI_startSecondsTimer();
        last_second = 0xFF;

        while (g_seconds < HMI_SCREEN_TIME_SEC)
        {
            second = g_seconds;
            if (second != last_second)
            {
                last_second = second;

                HMI_requestLiveValues(&temp, &distance, &win1, &win2);

                LCD_moveCursor(0, 6);
                LCD_intgerToString(temp);
                LCD_displayString(" C   ");

                LCD_moveCursor(1, 10);
                LCD_intgerToString((int)distance);
                LCD_displayString(" cm");

                LCD_displayStringRowColumn(2, 6, (win1 == VFDLS_WINDOW_OPEN) ? TXT_WIN_OPEN : TXT_WIN_CLOSED);
                LCD_displayStringRowColumn(3, 6, (win2 == VFDLS_WINDOW_OPEN) ? TXT_WIN_OPEN : TXT_WIN_CLOSED);
            }
        }
        HMI_stopSecondsTimer();

        /* Ask the user */
        HMI_showScreen(TXT_AGAIN_1, TXT_AGAIN_VALUES_2, TXT_AGAIN_3, "");
        key = KEYPAD_getPressedKey();

    } while (key == HMI_KEY_DISPLAY_VALUES);
}

/* Key 3 */
static void HMI_retrieveFaults(void)
{
    uint8 key, count, total, start, prev_start, second, last_second, row;
    uint8 codes[HMI_MAX_FAULTS];
    char  line[HMI_LCD_COLUMNS + 1];

    do
    {
        count = HMI_requestFaults(codes);
        total = HMI_getFaultsLinesCount(count);

        HMI_startSecondsTimer();
        last_second = 0xFF;
        prev_start  = 0xFF;

        while (g_seconds < HMI_SCREEN_TIME_SEC)
        {
            second = g_seconds;
            if (second != last_second)
            {
                last_second = second;

                /* Scroll one line per second if the list is longer than the LCD */
                if (total <= HMI_LCD_ROWS)
                {
                    start = 0;
                }
                else
                {
                    start = (second < (total - HMI_LCD_ROWS)) ? second : (total - HMI_LCD_ROWS);
                }

                if (start != prev_start)
                {
                    prev_start = start;

                    for (row = 0; row < HMI_LCD_ROWS; row++)
                    {
                        if ((start + row) < total)
                        {
                            HMI_getFaultLine(start + row, codes, count, line);
                            HMI_showLine(row, line);
                        }
                        else
                        {
                            HMI_showLine(row, "");
                        }
                    }
                }
            }
        }
        HMI_stopSecondsTimer();

        /* Ask the user */
        HMI_showScreen(TXT_AGAIN_1, TXT_AGAIN_FAULTS_2, TXT_AGAIN_3, "");
        key = KEYPAD_getPressedKey();

    } while (key == HMI_KEY_RETRIEVE_FAULTS);
}

/* Key 4 */
static void HMI_stopMonitoring(void)
{
    UART_sendByte(VFDLS_CMD_STOP_MONITORING);
    g_monitoringActive = FALSE;

    HMI_showScreen(TXT_STOPPED_1, TXT_STOPPED_2, TXT_STOPPED_3, TXT_STOPPED_4);
    HMI_waitSeconds(HMI_SCREEN_TIME_SEC);
}


int main(void)
{
    uint8 key;

    /* UART: 8 data bits, no parity, 1 stop bit (must match the Control ECU) */
    UART_ConfigType uart_config = {UART_8_BIT_DATA, UART_PARITY_DISABLED,
                                   UART_ONE_STOP_BIT, HMI_UART_BAUD_RATE};

    LCD_init();
    UART_init(&uart_config);


    SREG |= (1<<7);

    while (1)
    {
        HMI_displayMenu();

        key = KEYPAD_getPressedKey();

        switch (key)
        {
        case HMI_KEY_START:
            HMI_startOperation();
            break;
        case HMI_KEY_DISPLAY_VALUES:
            HMI_displayValues();
            break;
        case HMI_KEY_RETRIEVE_FAULTS:
            HMI_retrieveFaults();
            break;
        case HMI_KEY_STOP:
            HMI_stopMonitoring();
            break;
        default:
            /* Other keys: ignore and show the menu again */
            break;
        }
    }
}
