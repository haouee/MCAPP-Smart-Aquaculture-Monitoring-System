#include <xc.h>
#include "config.h"

#define LED_GREEN   PORTAbits.RA1
#define LED_YELLOW  PORTAbits.RA2
#define LED_RED     PORTAbits.RA3

void Buzzer_SetMode(unsigned char mode);
void puttyAlarmStatus(unsigned char mode);

/* 255 = not reported yet */
static unsigned char lastAlarmMode = 255U;

static void reportAlarmIfChanged(unsigned char mode)
{
    if(mode != lastAlarmMode)
    {
        lastAlarmMode = mode;
        puttyAlarmStatus(mode);
    }
}


void LED_UpdateStatus(unsigned char water,
                      unsigned char turbidity,
                      float temp)
{
    unsigned char mode;
    
    LED_GREEN = 0;
    LED_YELLOW = 0;
    LED_RED = 0;


    /* DANGER */
    if((water == 3) ||
       (turbidity > 80) ||
       (temp > 32))
    {
        LED_RED = 1;

        Buzzer_SetMode(2);
        reportAlarmIfChanged(2);
    }


    /* WARNING */
    else if((water == 2) ||
            (turbidity > 60) ||
            (temp > 30))
    {
        LED_YELLOW = 1;

        Buzzer_SetMode(1);
        reportAlarmIfChanged(1);
    }


    /* NORMAL */
    else
    {
        LED_GREEN = 1;

        Buzzer_SetMode(0);
        reportAlarmIfChanged(0);
    }
}