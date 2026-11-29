/*
 * File:   main.c
 * Author: Alisha Shelke 
 *
 * Created on 28 November, 2026, 9:50 PM
 */
#include <xc.h>
#include "main.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "timers.h"

#pragma config FOSC = HS        // 20MHz crystal
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config LVP = OFF

volatile unsigned char min = 0;
volatile unsigned char sec = 0;

/* which mode user selected from menu */
unsigned char mode = 0;

/* temperature for convection */
unsigned int temp = 0;

/* 0 = door closed, 1 = door open */
unsigned char door_open = 0;

/* every press of RB3 changes door open <-> close */
static void check_door(void)
{
    static unsigned char once = 1;

    if (DOOR == 0 && once)
    {
        /* button bounces, so check again after some time */
        __delay_ms(50);
        if (DOOR == 0)
        {
            once = 0;
            door_open = !door_open;
        }
    }
    else if (DOOR == 1 && !once)
    {
        /* same for release, wait till it is really released */
        __delay_ms(50);
        if (DOOR == 1)
        {
            once = 1;
        }
    }
}

/* shows min and sec like MM:SS */
static void display_time(unsigned char addr)
{
    clcd_putch(min / 10 + '0', addr);
    clcd_putch(min % 10 + '0', addr + 1);
    clcd_putch(':', addr + 2);
    clcd_putch(sec / 10 + '0', addr + 3);
    clcd_putch(sec % 10 + '0', addr + 4);
}

/* shows temp in 3 digits like 180 */
static void display_temp(unsigned char addr)
{
    clcd_putch(temp / 100 + '0', addr);
    clcd_putch((temp / 10) % 10 + '0', addr + 1);
    clcd_putch(temp % 10 + '0', addr + 2);
}

/* wait here till some key is pressed */
static unsigned char get_key(void)
{
    unsigned char key;

    do {
        key = read_matrix_keypad(STATE);
    } while (key == ALL_RELEASED);

    return key;
}

/* same as get_key but value on screen blinks while waiting */
static unsigned char get_key_blink(unsigned char field)
{
    unsigned char key;
    unsigned char wait = 0;
    unsigned char hide = 0;

    while (1)
    {
        key = read_matrix_keypad(STATE);

        if (key != ALL_RELEASED)
        {
            break;
        }

        /* 50 x 10ms = around half sec */
        __delay_ms(10);
        if (++wait == 50)
        {
            wait = 0;
            hide = !hide;

            if (field == TIME_FIELD)
            {
                if (hide)
                    clcd_print("     ", LINE2(5));
                else
                    display_time(LINE2(5));
            }
            else
            {
                if (hide)
                    clcd_print("   ", LINE2(7));
                else
                    display_temp(LINE2(7));
            }
        }
    }

    return key;
}

static void power_on_screen(void)
{
    unsigned char i;

    /* first and last line full of blocks */
    for (i = 0; i < 16; i++)
    {
        clcd_putch(BLOCK, LINE1(i));
        clcd_putch(BLOCK, LINE4(i));
    }
    clcd_print("  Powering On", LINE2(0));
    clcd_print(" Microwave Oven", LINE3(0));

    __delay_ms(3000);
}

static unsigned char menu_screen(void)
{
    unsigned char key;

    clear_screen();
    clcd_print("1.Micro", LINE1(0));
    clcd_print("2.Grill", LINE2(0));
    clcd_print("3.Convection", LINE3(0));
    clcd_print("4.Start", LINE4(0));

    /* only 1 to 4 is valid here */
    do {
        key = get_key();
    } while (key < 1 || key > 4);

    return key;
}

static void power_screen(void)
{
    clear_screen();
    clcd_print(" Power = 900W", LINE2(0));
    __delay_ms(2000);
}

/*
 * typing works like real microwave
 * 1 -> 00:01, 13 -> 00:13, 130 -> 01:30
 */
static void set_time(void)
{
    unsigned int time = 0;
    unsigned char count = 0;
    unsigned char key;

    clear_screen();
    clcd_print("SET TIME <MM:SS>", LINE1(0));
    clcd_print("TIME:", LINE2(0));
    clcd_print("*:CLEAR  #:ENTER", LINE4(0));

    while (1)
    {
        min = time / 100;
        sec = time % 100;
        display_time(LINE2(5));

        key = get_key_blink(TIME_FIELD);

        if (key <= 9)
        {
            /* max 4 digits */
            if (count < 4)
            {
                time = time * 10 + key;
                count++;
            }
        }
        else if (key == '*')
        {
            time = 0;
            count = 0;
        }
        else if (key == '#')
        {
            /* if user types 90 sec make it 01:30 */
            if (sec > 59)
            {
                min = min + 1;
                sec = sec - 60;
            }
            if (min > 99)
            {
                min = 99;
                sec = 59;
            }

            /* 00:00 not allowed */
            if (min != 0 || sec != 0)
            {
                return;
            }
        }
    }
}

static void set_temp(void)
{
    unsigned char count = 0;
    unsigned char key;

    temp = 0;

    clear_screen();
    clcd_print("SET TEMP (C)", LINE1(0));
    clcd_print("TEMP = ", LINE2(0));
    clcd_print("*:CLEAR  #:ENTER", LINE4(0));

    while (1)
    {
        display_temp(LINE2(7));

        key = get_key_blink(TEMP_FIELD);

        if (key <= 9)
        {
            if (count < 3)
            {
                temp = temp * 10 + key;
                count++;
            }
        }
        else if (key == '*')
        {
            temp = 0;
            count = 0;
            clcd_print("                ", LINE3(0));
        }
        else if (key == '#')
        {
            if (temp > 0 && temp <= 250)
            {
                return;
            }
            clcd_print("Invalid! 1-250", LINE3(0));
        }
    }
}

static void preheat(void)
{
    clear_screen();
    clcd_print("  Pre-Heating", LINE1(0));
    clcd_print("Temp = ", LINE2(0));
    display_temp(LINE2(7));
    clcd_putch('C', LINE2(10));
    clcd_print("Time = ", LINE3(0));

    /* 3 min preheat */
    min = 3;
    sec = 0;

    HEATER = ON;
    TMR2ON = 1;

    while (min != 0 || sec != 0)
    {
        display_time(LINE3(7));
    }

    TMR2ON = 0;
    HEATER = OFF;

    clear_screen();
    clcd_print("Pre-Heating Done", LINE2(0));
    __delay_ms(2000);
}

/* buzzer needs on/off signal to make sound, so toggle it */
/* 500us on + 500us off = 1ms = 1kHz sound */
static void beep(unsigned int ms)
{
    unsigned int i;

    for (i = 0; i < ms; i++)
    {
        BUZZER = BUZZER_ON;
        __delay_us(500);
        BUZZER = BUZZER_OFF;
        __delay_us(500);
    }
}

static void time_up_screen(void)
{
    clear_screen();
    clcd_print("   Time Up !!", LINE2(0));
    clcd_print("Enjoy your meal", LINE3(0));

    /* beep for 1 sec */
    beep(1000);

    __delay_ms(2000);
}

/* fan always on, heater only for grill and convection */
static void cooking_on(void)
{
    FAN = ON;
    if (mode == GRILL || mode == CONVECTION)
    {
        HEATER = ON;
    }
    TMR2ON = 1;
}

static void cooking_off(void)
{
    TMR2ON = 0;
    FAN = OFF;
    HEATER = OFF;
}

static void run_screen(void)
{
    clear_screen();
    clcd_print("TIME = ", LINE1(0));
    clcd_print("4.START/RESUME", LINE2(0));
    clcd_print("5.PAUSE", LINE3(0));
    clcd_print("6.STOP", LINE4(0));

    /* show mode name at end of line 4 */
    if (mode == MICRO)
        clcd_print("MICRO", LINE4(11));
    else if (mode == GRILL)
        clcd_print("GRILL", LINE4(11));
    else if (mode == CONVECTION)
        clcd_print(" CONV", LINE4(11));
    else
        clcd_print("START", LINE4(11));
}

static void run_mode(void)
{
    unsigned char key;

    run_screen();
    cooking_on();

    while (min != 0 || sec != 0)
    {
        check_door();

        if (door_open)
        {
            /* door opened so stop cooking */
            cooking_off();

            clear_screen();
            clcd_print("  DOOR OPEN !!", LINE2(0));
            clcd_print(" Please Close", LINE3(0));

            /* wait till door is closed */
            while (door_open)
            {
                check_door();
            }

            /* door closed, stay paused till user press 4 */
            run_screen();
            clcd_print("PAUSED", LINE3(10));
        }

        display_time(LINE1(7));

        key = read_matrix_keypad(STATE);

        if (key == 4)
        {
            if (TMR2ON == 0)
            {
                /* resume */
                cooking_on();
                clcd_print("      ", LINE3(10));
            }
            else if (min < 99)
            {
                /* already running so add 30 sec */
                /* stop isr while changing time */
                GIE = 0;
                sec = sec + 30;
                if (sec > 59)
                {
                    min++;
                    sec = sec - 60;
                }
                GIE = 1;
            }
        }
        else if (key == 5)
        {
            /* pause */
            cooking_off();
            clcd_print("PAUSED", LINE3(10));
        }
        else if (key == 6)
        {
            /* stop and go back to menu */
            cooking_off();
            return;
        }
    }

    /* time over */
    cooking_off();
    time_up_screen();
}

static void init_config(void)
{
    /* make porta and porte digital, lcd uses RE1 and RE2 */
    ADCON1 = 0x06;

    FAN_DDR = 0;
    BUZZER_DDR = 0;
    HEATER_DDR = 0;
    DOOR_DDR = 1;

    FAN = OFF;
    HEATER = OFF;
    BUZZER = BUZZER_OFF;

    init_clcd();
    init_matrix_keypad();
    init_timer2();

    /* Peripheral Interrupt Enable Bit (For Timer2) */
    PEIE = 1;

    /* Enable all the Global Interrupts */
    GIE = 1;
}

void main(void)
{
    init_config();
    power_on_screen();

    while (1)
    {
        mode = menu_screen();

        switch (mode)
        {
            case MICRO:
                power_screen();
                set_time();
                run_mode();
                break;

            case GRILL:
                set_time();
                run_mode();
                break;

            case CONVECTION:
                set_temp();
                preheat();
                set_time();
                run_mode();
                break;

            case START:
                /* quick start 30 sec */
                min = 0;
                sec = 30;
                run_mode();
                break;
        }
    }
    return;
}