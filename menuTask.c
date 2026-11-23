#include <xc.h>
#include "config.h"

#define NEXT_BUTTON    PORTBbits.RB1
#define SELECT_SWITCH  PORTBbits.RB2

#define WATER1         PORTCbits.RC2
#define WATER2         PORTCbits.RC3


void lcdCtrl_ClearDisplay(void);

void lcdprintf(char message[],
               unsigned int len,
               unsigned char row,
               unsigned char col);

void dspTask_SensorOnLCD(void);
void dspTask_DisplayWater(void);
void dspTask_DisplayTurbidity(void);
void dspTask_DisplayTemperature(void);
void dspTask_DisplayAll(void);

void servoFeed(void);
void usrTask_Emergency(void);
void timeTask_Display(void);


/* UART / PuTTY */
void puttyLogEvent(const char *message);
void puttyServoStatus(unsigned char state);
void puttyWaterPumpStatus(unsigned char state);


unsigned char menu = 0;


/* =====================================================
 * SHOW MENU
 * ===================================================== */

void showMenu(void)
{
    lcdCtrl_ClearDisplay();

    lcdprintf("Select Menu:    ", 16, 1, 1);

    if(menu == 0)
    {
        lcdprintf("Water Level     ", 16, 2, 1);
    }
    else if(menu == 1)
    {
        lcdprintf("Turbidity       ", 16, 2, 1);
    }
    else if(menu == 2)
    {
        lcdprintf("Temperature     ", 16, 2, 1);
    }
    else if(menu == 3)
    {
        lcdprintf("Feeding Fish    ", 16, 2, 1);
    }
    else if(menu == 4)
    {
        lcdprintf("Water Cycling   ", 16, 2, 1);
    }
    else
    {
        lcdprintf("Show All        ", 16, 2, 1);
    }
}


/* =====================================================
 * SHOW SELECTED SENSOR
 * ===================================================== */

void showSelected(void)
{
    if(menu == 0)
    {
        dspTask_DisplayWater();
    }
    else if(menu == 1)
    {
        dspTask_DisplayTurbidity();
    }
    else if(menu == 2)
    {
        dspTask_DisplayTemperature();
    }
    else if(menu == 5)
    {
        dspTask_DisplayAll();
    }
}


/* =====================================================
 * MENU TASK
 * ===================================================== */

void menuTask(void)
{
    /* RB2 UP = MENU MODE */
    if(SELECT_SWITCH == 1)
    {
        /* RB1 = NEXT */
        if(NEXT_BUTTON == 0)
        {
            __delay_ms(20);

            if(NEXT_BUTTON == 0)
            {
                menu++;

                if(menu > 5)
                {
                    menu = 0;
                }

                showMenu();

                /* Wait until NEXT button is released */
                while(NEXT_BUTTON == 0)
                {
                    usrTask_Emergency();
                    dspTask_SensorOnLCD();
                    timeTask_Display();
                }
            }
        }
    }

    /* RB2 DOWN = SELECT */
    else
    {
        __delay_ms(20);

        if(SELECT_SWITCH == 0)
        {
            /* Send selected menu to PuTTY */
            if(menu == 0)
            {
                puttyLogEvent("Selected: Water Level");
            }
            else if(menu == 1)
            {
                puttyLogEvent("Selected: Turbidity");
            }
            else if(menu == 2)
            {
                puttyLogEvent("Selected: Temperature");
            }
            else if(menu == 3)
            {
                puttyLogEvent("Selected: Feeding Fish");
            }
            else if(menu == 4)
            {
                puttyLogEvent("Selected: Water Cycling");
            }
            else if(menu == 5)
            {
                puttyLogEvent("Selected: Show All");
            }


            /* =================================================
             * FEEDING FISH
             * ================================================= */

            if(menu == 3)
            {
                lcdCtrl_ClearDisplay();

                lcdprintf("Feeding Fish... ", 16, 1, 1);
                lcdprintf("Please Wait     ", 16, 2, 1);

                puttyServoStatus(1);

                servoFeed();

                puttyServoStatus(0);

                lcdCtrl_ClearDisplay();

                lcdprintf("Feeding Done!   ", 16, 1, 1);
                lcdprintf("SW UP = Menu    ", 16, 2, 1);

                /* Wait until switch goes UP */
                while(SELECT_SWITCH == 0)
                {
                    usrTask_Emergency();
                    dspTask_SensorOnLCD();
                    timeTask_Display();
                }

                __delay_ms(20);

                showMenu();

                return;
            }


            /* =================================================
             * WATER CYCLING
             * ================================================= */

            else if(menu == 4)
            {
                lcdCtrl_ClearDisplay();

                lcdprintf("Water Cycling   ", 16, 1, 1);
                lcdprintf("Both Pumps ON   ", 16, 2, 1);

                /* Turn both pumps ON */
                WATER1 = 1;
                WATER2 = 1;

                puttyWaterPumpStatus(1);

                /* Keep pumps running while RB2 stays DOWN */
                while(SELECT_SWITCH == 0)
                {
                    usrTask_Emergency();
                    dspTask_SensorOnLCD();
                    timeTask_Display();
                }

                /* RB2 UP -> turn both pumps OFF */
                WATER1 = 0;
                WATER2 = 0;

                puttyWaterPumpStatus(0);

                __delay_ms(20);

                showMenu();

                return;
            }


            /* =================================================
             * SENSOR MENUS
             * ================================================= */

            dspTask_SensorOnLCD();

            showSelected();

            /* Stay on selected sensor while RB2 is DOWN */
            while(SELECT_SWITCH == 0)
            {
                usrTask_Emergency();
                dspTask_SensorOnLCD();
                timeTask_Display();

                showSelected();
            }

            /* RB2 back UP */
            __delay_ms(20);

            showMenu();
        }
    }
}