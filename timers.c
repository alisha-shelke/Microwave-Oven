/*
 * File:   timers.c
 * Author: Alisha Shelke
 *
 * Created on 28 November, 2026, 9:49 PM
 */

#include <xc.h>

void init_timer2(void)
{
    /* Selecting the scale as 1:16 */
    T2CKPS0 = 1;
    T2CKPS1 = 1;

    /* 0 to 249 = 250 ticks */
    /* 20MHz/4 = 5MHz, 5MHz/16 = 312500, 312500/250 = 1250 interrupts in 1 sec */
    PR2 = 249;
    
    /* The timer interrupt is enabled */
    TMR2IE = 1;
       
    /* timer is off now, it will on only when cooking starts */
    TMR2ON = 0;
}
