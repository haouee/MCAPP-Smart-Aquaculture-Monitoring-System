#include <xc.h>
#include <stdio.h>
#include "config.h"

/* LCD */
void lcdprintf(char message[],
               unsigned int len,
               unsigned char row,
               unsigned char col);

/* Sensors */
unsigned char Waterlvl_value(void);
unsigned char Turbidity_value(void);
float Temperature_value(void);


void LED_UpdateStatus(unsigned char water,
                      unsigned char turbidity,
                      float temp);

void oxygenMotorTaskWithTemp(float temp);


/* Timer0 update flag */
volatile unsigned char updateLCD = 1;


/* Latest readings */
unsigned char waterValue = 1;
unsigned char turbidityValue = 0;
float temperatureValue = -99.0f;


/* Timer0 calls this every 1 second */
void dspTask_OnTimer0Interrupt(void)
{
    updateLCD = 1;
}


/* Read all sensors */
void dspTask_SensorOnLCD(void)
{
    if(updateLCD == 0)
        return;

    updateLCD = 0;

    waterValue = Waterlvl_value();
    turbidityValue = Turbidity_value();
    temperatureValue = Temperature_value();
    
    LED_UpdateStatus(waterValue, turbidityValue, temperatureValue);
    
    oxygenMotorTaskWithTemp(temperatureValue);
}


/* Water Level */
void dspTask_DisplayWater(void)
{
    lcdprintf("Water Level     ", 16, 1, 1);

    if(waterValue == 1)
        lcdprintf("NORMAL          ", 16, 2, 1);

    else if(waterValue == 2)
        lcdprintf("WARNING         ", 16, 2, 1);

    else
        lcdprintf("DANGEROUS       ", 16, 2, 1);
}


/* Turbidity */
void dspTask_DisplayTurbidity(void)
{
    char line[17];

    sprintf(line, "Turb:%3u%%       ",
            turbidityValue);

    lcdprintf("Turbidity       ", 16, 1, 1);
    lcdprintf(line, 16, 2, 1);
}


/* Temperature */
void dspTask_DisplayTemperature(void)
{
    char line[17];

    if(temperatureValue < -90.0f)
        sprintf(line, "Temp:ERR        ");

    else
        sprintf(line, "Temp:%2d C       ",
                (int)temperatureValue);

    lcdprintf("Temperature     ", 16, 1, 1);
    lcdprintf(line, 16, 2, 1);
}


/* Show All */
void dspTask_DisplayAll(void)
{
    char line1[17];
    char line2[17];

    if(waterValue == 1)
        sprintf(line1, "W:NORM Tb:%3u%%  ",
                turbidityValue);

    else if(waterValue == 2)
        sprintf(line1, "W:WARN Tb:%3u%%  ",
                turbidityValue);

    else
        sprintf(line1, "W:DANG Tb:%3u%%  ",
                turbidityValue);


    if(temperatureValue < -90.0f)
        sprintf(line2, "Temp:ERR        ");

    else
        sprintf(line2, "Temp:%2d C       ",
                (int)temperatureValue);


    lcdprintf(line1, 16, 1, 1);
    lcdprintf(line2, 16, 2, 1);
}