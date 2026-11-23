#include <xc.h>
#include "config.h"

#define BUZZER PORTBbits.RB4

volatile unsigned char buzzerMode = 0;
volatile unsigned int beepCount = 0;
volatile unsigned char beepOn = 1;


void initSysTimer1(void)
{
    T1CONbits.ON = 0;

    T1CLK = 0x01;          // FOSC/4
    T1CONbits.CKPS = 0;    // 1:1

    PIR4bits.TMR1IF = 0;
    PIE4bits.TMR1IE = 1;

    INTCONbits.PEIE = 1;
}


void Buzzer_SetMode(unsigned char mode)
{
    if(mode == buzzerMode)
        return;

    buzzerMode = mode;

    beepCount = 0;
    beepOn = 1;


    /* OFF */
    if(mode == 0)
    {
        T1CONbits.ON = 0;

        BUZZER = 0;
    }

    else
    {
        PIR4bits.TMR1IF = 0;

        TMR1H = 0xFF;
        TMR1L = 0x00;

        T1CONbits.ON = 1;
    }
}


void Buzzer_OnTimer1Interrupt(void)
{
    unsigned int preload;


    /* Yellow warning */
    if(buzzerMode == 1)
        preload = 65536UL - 478U;


    /* Red danger */
    else
        preload = 65536UL - 250U;


    TMR1H = preload >> 8;
    TMR1L = preload;


    /* WARNING */
    if(buzzerMode == 1)
    {
        beepCount++;


        if(beepOn == 1)
            BUZZER = !BUZZER;

        else
            BUZZER = 0;


        if(beepCount >= 418)
        {
            beepCount = 0;

            beepOn = !beepOn;
        }
    }


    /* DANGER */
    else if(buzzerMode == 2)
    {
        BUZZER = !BUZZER;
    }


    else
    {
        BUZZER = 0;
    }
}