#include <xc.h>
#include "config.h"

#define BUZZER PORTBbits.RB4

void lcdCtrl_ClearDisplay(void);
void lcdCtrl_SetPos(unsigned char row, unsigned char col);
void lcdWriteDspData(unsigned char data);

void lcdprintf(char message[],
               unsigned int len,
               unsigned char row,
               unsigned char col);

/* UART / PuTTY */
void puttyLoadingStep(unsigned char percent);
void puttyLogEvent(const char *message);

void showLoadingScreen(void)
{
    unsigned char bar;
    unsigned char i;
    unsigned char percent;

    BUZZER = 0;

    puttyLogEvent("Startup loading started");
    puttyLoadingStep(0);

    /* Welcome */
    lcdCtrl_ClearDisplay();
    lcdprintf("Welcome         ", 16, 1, 1);
    lcdprintf("Aquaculture Sys ", 16, 2, 1);

    /* Welcome sound */
    for(i = 0; i < 100; i++)
    {
        BUZZER = 1;
        __delay_us(500);
        BUZZER = 0;
        __delay_us(500);
    }

    __delay_ms(500);

    /* Loading */
    lcdCtrl_ClearDisplay();
    lcdprintf("Loading...      ", 16, 1, 1);
    lcdCtrl_SetPos(2, 1);

    /* Loading bar */
    for(bar = 0; bar < 16; bar++)
    {
        lcdWriteDspData(0xFF);

        /* Sound for every loading block */
        for(i = 0; i < 30; i++)
        {
            BUZZER = 1;
            __delay_us(400);
            BUZZER = 0;
            __delay_us(400);
        }

        percent = (unsigned char)(((unsigned int)(bar + 1U) * 100U) / 16U);
        puttyLoadingStep(percent);

        __delay_ms(70);
    }

    /* Loading complete sound */
    for(i = 0; i < 150; i++)
    {
        BUZZER = 1;
        __delay_us(250);
        BUZZER = 0;
        __delay_us(250);
    }

    BUZZER = 0;

    /* Ready */
    lcdCtrl_ClearDisplay();
    lcdprintf("System Ready!   ", 16, 1, 1);
    lcdprintf("Opening Menu... ", 16, 2, 1);

    puttyLogEvent("Startup loading completed");

    __delay_ms(800);

    lcdCtrl_ClearDisplay();
}
