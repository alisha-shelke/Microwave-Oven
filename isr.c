/*
 * File:   isr.c
 * Author: Alisha Shelke 
 *
 * Created on 28 November, 2026, 9:49 PM
 */

#include <xc.h>
#include "main.h"

void __interrupt() isr(void)
{
    static unsigned int count = 0;
    
    if (TMR2IF == 1)
    {
        /* 1250 interrupts = 1 sec */
        if (++count == 1250)
        {
            count = 0;
            
            /* reduce time by 1 sec */
            if (sec > 0)
            {
                sec--;
            }
            else if (min > 0)
            {
                min--;
                sec = 59;
            }
        }
        
        TMR2IF = 0;
    }
}