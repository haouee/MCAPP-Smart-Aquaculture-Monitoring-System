#include <xc.h>
#include "config.h"

extern volatile unsigned char emergencyFlag;


void initSysExtInt(void)
{
    INTCONbits.GIE = 0;

    PIE0bits.INTE = 0;

    emergencyFlag = 0;

    /* External INT = RB0 */
    INTPPS = 0x08;

    /* Falling edge */
    INTCONbits.INTEDG = 0;

    PIR0bits.INTF = 0;

    PIE0bits.INTE = 1;

    INTCONbits.GIE = 1;
}