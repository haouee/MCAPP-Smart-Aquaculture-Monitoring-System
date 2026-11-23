#include <xc.h>
#include "config.h"

void initSysPWM(void)
{
    /* PWM6 uses Timer2 */
    CCPTMRS1 = 0x25;

    PWM6CON = 0x00;

    T2PR = 0x7C;

    T2CON = 0b11110000;
    T2CLKCON = 0b00000001;

    /* PWM6 output -> RD3 */
    RD3PPS = 0x0E;

    /* Motor initially OFF */
    PWM6DCH = 0x00;
    PWM6DCL = 0x00;

    PWM6CONbits.EN = 1;
}