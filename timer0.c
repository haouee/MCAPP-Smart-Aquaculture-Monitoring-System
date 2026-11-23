#include <xc.h>
#include "config.h"

void initSysTimer0(void)
{
    INTCONbits.GIE = 0;

    T0CON0 = 0b10010000;
    T0CON1 = 0b01000100;

    TMR0H = 0x0B;
    TMR0L = 0xDC;

    PIR0bits.TMR0IF = 0;
    PIE0bits.TMR0IE = 1;

    INTCONbits.GIE = 1;
}