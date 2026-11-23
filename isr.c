#include <xc.h>
#include "config.h"

volatile unsigned char emergencyFlag = 0;

void dspTask_OnTimer0Interrupt(void);

void Buzzer_OnTimer1Interrupt(void);

void timeTask_OnTimer0Interrupt(void);


void __interrupt() isr(void)
{
    /* Emergency */
    if(PIR0bits.INTF == 1)
    {
        PIR0bits.INTF = 0;

        emergencyFlag = 1;
    }


    /* Timer0 */
    if(PIR0bits.TMR0IF == 1)
    {
        PIR0bits.TMR0IF = 0;

        TMR0H = 0x0B;
        TMR0L = 0xDC;

       dspTask_OnTimer0Interrupt();
       
       timeTask_OnTimer0Interrupt();
    }
    
    if(PIR4bits.TMR1IF == 1)
    {
        PIR4bits.TMR1IF = 0;

        Buzzer_OnTimer1Interrupt();
    }
}