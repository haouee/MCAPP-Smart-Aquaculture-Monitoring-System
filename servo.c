#include <xc.h>
#include "config.h"


void initServo(void)
{
    ANSELCbits.ANSC5 = 0;
    TRISCbits.TRISC5 = 0;

    /* RC5 LOW while servo control is OFF */
    LATCbits.LATC5 = 0;

    /* PWM6 = Timer2, PWM7 = Timer4 */
    CCPTMRS1 = 0x25;

    /* Timer4 setup */
    T4CLKCON = 0x01;
    T4HLT = 0x00;

    T4PR = 155;
    T4TMR = 0;

    /* Timer4 ON */
    T4CON = 0xF0;

    /* PWM7 OFF */
    PWM7CON = 0x00;

    /* Disconnect PWM7 from RC5 */
    RC5PPS = 0x00;
}


void servoFeed(void)
{
    /* Connect PWM7 to RC5 */
    RC5PPS = 0x0F;

    /* Open position */
    PWM7DCH = 15;
    PWM7DCL = 0xC0;

    /* Turn servo PWM ON */
    PWM7CON = 0x80;

    __delay_ms(1000);


    /* Close position */
    PWM7DCH = 7;
    PWM7DCL = 0xC0;

    __delay_ms(1000);


    /* Turn servo PWM OFF */
    PWM7CON = 0x00;

    /* Disconnect PWM from RC5 */
    RC5PPS = 0x00;

    /* Keep signal LOW */
    LATCbits.LATC5 = 0;
}