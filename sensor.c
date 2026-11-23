#include <xc.h>
#include "config.h"

#define TRIG PORTDbits.RD0
#define ECHO PORTDbits.RD1

#define TANK_HEIGHT_US 870U     // 15cm x 58us
#define NO_ECHO        65535U

unsigned int ADC_Read(unsigned char channel);

#define TURBIDITY_CHANNEL 0x0D

#define DQ       PORTEbits.RE2
#define DQ_TRIS  TRISEbits.TRISE2


unsigned int Ultrasonic_Read(void)
{
    unsigned int pulse;
    unsigned int timeout;

    TRIG = 0;
    __delay_us(2);

    TRIG = 1;
    __delay_us(10);
    TRIG = 0;


    /* Wait for ECHO HIGH */
    timeout = 30000;

    while((ECHO == 0) && (timeout > 0))
    {
        __delay_us(1);
        timeout--;
    }

    if(timeout == 0)
        return NO_ECHO;


    /* Start Timer3 */
    T3CONbits.ON = 0;

    TMR3H = 0;
    TMR3L = 0;

    T3CONbits.ON = 1;


    /* Wait for ECHO LOW */
    timeout = 30000;

    while((ECHO == 1) && (timeout > 0))
    {
        __delay_us(1);
        timeout--;
    }

    T3CONbits.ON = 0;

    if(timeout == 0)
        return NO_ECHO;


    pulse = ((unsigned int)TMR3H << 8) | TMR3L;

    return pulse;
}


/*
 * Return:
 *
 * 1 = NORMAL
 * 2 = WARNING
 * 3 = DANGER
 */
unsigned char Waterlvl_value(void)
{
    unsigned int pulse;
    unsigned int waterPercent;

    pulse = Ultrasonic_Read();

    if(pulse == NO_ECHO)
        return 3;


    if(pulse >= TANK_HEIGHT_US)
        waterPercent = 0;

    else
        waterPercent =
            ((TANK_HEIGHT_US - pulse) * 100UL)
            / TANK_HEIGHT_US;


    if(waterPercent < 55)
        return 1;

    else if(waterPercent <= 80)
        return 2;

    else
        return 3;
}

unsigned char Turbidity_value(void)
{
    unsigned int adc;

    adc = ADC_Read(TURBIDITY_CHANNEL);

    return (unsigned char)
           (((1023U - adc) * 100UL) / 1023U);
}

unsigned char DS_Reset(void)
{
    unsigned char ok;

    DQ_TRIS = 0;
    DQ = 0;
    __delay_us(480);

    DQ_TRIS = 1;
    __delay_us(70);

    ok = !DQ;

    __delay_us(410);

    return ok;
}


void DS_WriteByte(unsigned char data)
{
    unsigned char i;

    for(i = 0; i < 8; i++)
    {
        DQ_TRIS = 0;
        DQ = 0;

        if(data & 1)
        {
            __delay_us(6);
            DQ_TRIS = 1;
            __delay_us(64);
        }
        else
        {
            __delay_us(60);
            DQ_TRIS = 1;
            __delay_us(10);
        }

        data >>= 1;
    }
}


unsigned char DS_ReadByte(void)
{
    unsigned char i;
    unsigned char data = 0;

    for(i = 0; i < 8; i++)
    {
        DQ_TRIS = 0;
        DQ = 0;
        __delay_us(6);

        DQ_TRIS = 1;
        __delay_us(9);

        if(DQ)
            data |= (1U << i);

        __delay_us(55);
    }

    return data;
}


float Temperature_value(void)
{
    static unsigned char started = 0;
    static float temp = -99.0f;

    unsigned char low;
    unsigned char high;
    unsigned char oldTimer1IE;
    int raw;

    /* Stop Timer1 interrupt during DS18B20 communication */
    oldTimer1IE = PIE4bits.TMR1IE;
    PIE4bits.TMR1IE = 0;


    /* First call: start conversion */
    if(started == 0)
    {
        if(!DS_Reset())
        {
            PIE4bits.TMR1IE = oldTimer1IE;
            return -99.0f;
        }

        DS_WriteByte(0xCC);
        DS_WriteByte(0x44);

        started = 1;

        PIR4bits.TMR1IF = 0;
        PIE4bits.TMR1IE = oldTimer1IE;

        return temp;
    }


    /* Read previous conversion */
    if(!DS_Reset())
    {
        started = 0;

        PIR4bits.TMR1IF = 0;
        PIE4bits.TMR1IE = oldTimer1IE;

        return -99.0f;
    }

    DS_WriteByte(0xCC);
    DS_WriteByte(0xBE);

    low = DS_ReadByte();
    high = DS_ReadByte();

    raw = ((int)high << 8) | low;

    temp = raw * 0.0625f;


    /* Start next conversion */
    if(DS_Reset())
    {
        DS_WriteByte(0xCC);
        DS_WriteByte(0x44);
        started = 1;
    }
    else
    {
        started = 0;
    }


    PIR4bits.TMR1IF = 0;
    PIE4bits.TMR1IE = oldTimer1IE;

    return temp;
}
