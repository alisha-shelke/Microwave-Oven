/* 
 * File:   main.h
 * Author: Alisha Shelke
 *
 * Created on 28 November, 2026, 9:37 PM
 */
#ifndef MAIN_H
#define	MAIN_H

#define FAN                 RC2
#define BUZZER              RC1
#define HEATER              RC5

#define FAN_DDR             TRISC2
#define BUZZER_DDR          TRISC1
#define HEATER_DDR          TRISC5

/* RB3 button is used as door */
#define DOOR                RB3
#define DOOR_DDR            TRISB3

#define ON                  1
#define OFF                 0 

/* buzzer works on 1 (active high) */
#define BUZZER_ON           1
#define BUZZER_OFF          0

#define BLOCK               0xFF

/* menu options (same as key number) */
#define MICRO               1
#define GRILL               2
#define CONVECTION          3
#define START               4

/* which value is blinking while typing */
#define TIME_FIELD          0
#define TEMP_FIELD          1

/* time is changed in isr also so volatile */
extern volatile unsigned char min;
extern volatile unsigned char sec;

#endif	/* MAIN_H */