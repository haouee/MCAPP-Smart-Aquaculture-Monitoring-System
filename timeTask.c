#include <xc.h>
#include "config.h"

// Function from tm1637.c
void tm1637_DisplayTime(unsigned char min, unsigned char sec);

volatile unsigned char time_sec = 0;
volatile unsigned char time_min = 0;
volatile unsigned char updateTimeDisplay = 0;

void timeTask_OnTimer0Interrupt(void)
{
    time_sec++;

    if(time_sec >= 60)
    {
        time_sec = 0;
        time_min++;
    }

    if(time_min >= 60)
    {
        time_min = 0;
    }

    updateTimeDisplay = 1;
}

void timeTask_Display(void)
{
    if(updateTimeDisplay == 1)
    {
        updateTimeDisplay = 0;

        tm1637_DisplayTime(time_min, time_sec);
    }
}