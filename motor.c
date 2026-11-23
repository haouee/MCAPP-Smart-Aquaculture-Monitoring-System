#include <xc.h>
#include "config.h"

#define MOTOR_IN1 PORTDbits.RD2

/* UART / PuTTY */
void puttyAirPumpSpeed(unsigned char percent);

/* 255 means no state has been reported yet */
static unsigned char lastAirPumpPercent = 255U;

static void reportAirPumpIfChanged(unsigned char percent)
{
    if(percent != lastAirPumpPercent)
    {
        lastAirPumpPercent = percent;
        puttyAirPumpSpeed(percent);
    }
}

void motorOff(void)
{
    MOTOR_IN1 = 0;

    PWM6DCH = 0x00;
    PWM6DCL = 0x00;
    
    reportAirPumpIfChanged(0U);
}


void oxygenMotorTaskWithTemp(float temp)
{
    /* Temperature sensor error */
    if(temp < -90.0f)
    {
        motorOff();
    }

    /* Below 28C = OFF */
    else if(temp < 28.0f)
    {
        motorOff();
    }

    /* 28C - 30C = 25% */
    else if(temp < 30.0f)
    {
        MOTOR_IN1 = 1;

        PWM6DCH = 0x1F;
        PWM6DCL = 0x40;
        reportAirPumpIfChanged(25U);
    }

    /* 30C - 31C = 50% */
    else if(temp < 31.0f)
    {
        MOTOR_IN1 = 1;

        PWM6DCH = 0x3E;
        PWM6DCL = 0x80;
        reportAirPumpIfChanged(50U);
    }

    /* 31C and above = 75% */
    else
    {
        MOTOR_IN1 = 1;

        PWM6DCH = 0x5D;
        PWM6DCL = 0xC0;
        reportAirPumpIfChanged(75U);
    }
}