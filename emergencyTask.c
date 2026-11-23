#include <xc.h>
#include "config.h"

#define LED_RUN     PORTAbits.RA0
#define LED_GREEN   PORTAbits.RA1
#define LED_YELLOW  PORTAbits.RA2
#define LED_RED     PORTAbits.RA3

#define BUZZER      PORTBbits.RB4
#define WATER1      PORTCbits.RC2
#define WATER2      PORTCbits.RC3

extern volatile unsigned char emergencyFlag;

void lcdCtrl_ClearDisplay(void);

void lcdprintf(char message[],
               unsigned int len,
               unsigned char row,
               unsigned char col);

/* UART / PuTTY */
void puttyEmergency(void);


void usrTask_Emergency(void)
{
    unsigned int i;

    if(emergencyFlag == 0)
        return;


    /* Disable another emergency interrupt */
    PIE0bits.INTE = 0;

    emergencyFlag = 0;
    
     /* Send emergency message to PuTTY */
    puttyEmergency();


    
    lcdCtrl_ClearDisplay();

    lcdprintf("EMERGENCY STOP! ", 16, 1, 1);
    lcdprintf("RESET REQUIRED  ", 16, 2, 1);


    /* Stay here until hardware reset */
    while(1)
    {
        
        WATER1 = 0;
        WATER2 = 0;
        
        
        /* LEDs ON */
        LED_RUN = 1;
        LED_GREEN = 1;
        LED_YELLOW = 1;
        LED_RED = 1;


        /* Buzzer for about 200 ms */
        for(i = 0; i < 200; i++)
        {
            BUZZER = 1;
            __delay_us(500);

            BUZZER = 0;
            __delay_us(500);
        }


        /* LEDs OFF */
        LED_RUN = 0;
        LED_GREEN = 0;
        LED_YELLOW = 0;
        LED_RED = 0;


        /* Keep buzzer sounding */
        for(i = 0; i < 200; i++)
        {
            BUZZER = 1;
            __delay_us(500);

            BUZZER = 0;
            __delay_us(500);
        }
    }
}