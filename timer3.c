#include <xc.h>
#include "config.h"

void initSysTimer3(void)
{
    T3CONbits.ON = 0;

    T3CLK = 0x01;          // FOSC/4
    T3CONbits.CKPS = 0;    // 1:1

    TMR3H = 0;
    TMR3L = 0;

    PIR4bits.TMR3IF = 0;
    PIE4bits.TMR3IE = 0;
}