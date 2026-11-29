/*
 * VFDLS.h
 *
 *  Created on: Nov 14, 2026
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




#define HMI_UART_BAUD_RATE              9600

#define HMI_LCD_COLUMNS                 16
#define HMI_LCD_ROWS                    4

#define HMI_SCREEN_TIME_SEC             10  /* every screen stays 10 seconds       */
#define HMI_MESSAGE_TIME_SEC            2   /* short warning message               */
#define HMI_MAX_FAULTS                  20  /* max DTCs kept for the display       */

/* 1: "Display Values" is refused until monitoring is started with key 1 */
#define HMI_REQUIRE_MONITORING_FOR_VALUES   1

/* Timer1 compare mode: 1 second tick = (F_CPU / prescaler) - 1 (prescaler 256) */
#define HMI_TIMER_COMPARE_VALUE         ((uint16)((F_CPU / 256UL) - 1UL))

/* Keypad keys */
#define HMI_KEY_START                   1
#define HMI_KEY_DISPLAY_VALUES          2
#define HMI_KEY_RETRIEVE_FAULTS         3
#define HMI_KEY_STOP                    4

/* LCD texts  */
#define TXT_MENU_1                      "1.Start Oper."
#define TXT_MENU_2                      "2.Display Values"
#define TXT_MENU_3                      "3.Get Faults"
#define TXT_MENU_4                      "4.Stop Monitor"

#define TXT_STARTED_1                   "Operation"
#define TXT_STARTED_2                   "Started!"
#define TXT_STARTED_3                   "Monitoring"
#define TXT_STARTED_4                   "Active..."

#define TXT_STOPPED_1                   "System"
#define TXT_STOPPED_2                   "Monitoring"
#define TXT_STOPPED_3                   "Stopped!"
#define TXT_STOPPED_4                   "Returning..."

#define TXT_NOT_ACTIVE_1                "Monitoring is"
#define TXT_NOT_ACTIVE_2                "not active!"
#define TXT_NOT_ACTIVE_3                "Press 1 first"

#define TXT_AGAIN_1                     "Display again?"
#define TXT_AGAIN_VALUES_2              "Press 2 = YES"
#define TXT_AGAIN_FAULTS_2              "Press 3 = YES"
#define TXT_AGAIN_3                     "Other key = MENU"

#define TXT_FAULTS_TITLE                "Logged Faults:"
#define TXT_FAULTS_NONE                 "No faults logged"
#define TXT_FAULTS_END                  "--End of List--"
#define TXT_FAULT_P001                  "Accident"
#define TXT_FAULT_P002                  "Overheat"
#define TXT_FAULT_UNKNOWN               "Unknown"

#define TXT_WIN_OPEN                    "Open  "
#define TXT_WIN_CLOSED                  "Closed"



static volatile uint8 g_seconds = 0;            /* incremented every second by Timer1 */
static boolean g_monitoringActive = FALSE;      /* set by key 1, cleared by key 4     */




#endif /* VFDLS_PROTOCOL_H_ */
