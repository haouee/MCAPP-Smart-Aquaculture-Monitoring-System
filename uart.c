#include <xc.h>
#include "config.h"

extern volatile unsigned char time_min;
extern volatile unsigned char time_sec;


/* ================= UART ================= */

void initSysUart(void)
{
    INTCONbits.GIE = 0;

    ANSELCbits.ANSC6 = 0;
    ANSELCbits.ANSC7 = 0;

    TRISCbits.TRISC6 = 0;   // TX
    TRISCbits.TRISC7 = 1;   // RX

    TX1STA  = 0b00100100;
    RC1STA  = 0b10010000;
    BAUD1CON = 0b00001000;

    SP1BRGH = 0x00;
    SP1BRGL = 0x67;         // 9600 baud @ 4 MHz

    RXPPS   = 0x17;         // RX = RC7
    RC6PPS  = 0x10;         // TX = RC6

    PIR3bits.RCIF = 0;
    PIE3bits.RCIE = 0;

    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
}


/* ================= UART WRITE ================= */

void eusartWrite(unsigned char data)
{
    while(TX1STAbits.TRMT == 0);

    TX1REG = data;
}


void eusartWriteString(const char *text)
{
    while(*text)
        eusartWrite(*text++);
}


/* ================= NUMBER OUTPUT ================= */

static void uartWrite2Digits(unsigned char value)
{
    eusartWrite('0' + (value / 10));
    eusartWrite('0' + (value % 10));
}


static void uartWriteNumber(unsigned char value)
{
    if(value >= 100)
    {
        eusartWrite('0' + (value / 100));

        value %= 100;

        eusartWrite('0' + (value / 10));
        eusartWrite('0' + (value % 10));
    }
    else if(value >= 10)
    {
        eusartWrite('0' + (value / 10));
        eusartWrite('0' + (value % 10));
    }
    else
    {
        eusartWrite('0' + value);
    }
}


/* ================= STARTUP ================= */

void puttyStartup(void)
{
    eusartWriteString(
        "\r\n"
        "================================\r\n"
        " AQUACULTURE SYSTEM\r\n"
        " UART CONNECTED - 9600 BAUD\r\n"
        "================================\r\n"
    );
}


/* ================= EVENT LOG ================= */

void puttyLogEvent(const char *message)
{
    eusartWrite('@');

    uartWrite2Digits(time_min);

    eusartWrite(':');

    uartWrite2Digits(time_sec);

    eusartWriteString(" - ");
    eusartWriteString(message);
    eusartWriteString("\r\n");
}


/* ================= LOADING BAR ================= */

void puttyLoadingStep(unsigned char percent)
{
    unsigned char i;
    unsigned char filled;

    if(percent > 100)
        percent = 100;

    filled = (unsigned char)
             (((unsigned int)percent * 10U) / 100U);

    eusartWriteString("\rLoading ");

    uartWriteNumber(percent);

    eusartWriteString("% [");

    for(i = 0; i < 10; i++)
    {
        if(i < filled)
            eusartWrite('#');
        else
            eusartWrite('.');
    }

    eusartWrite(']');

    if(percent >= 100)
        eusartWriteString("\r\n");
}


/* ================= AIR PUMP ================= */

void puttyAirPumpStatus(unsigned char state)
{
    if(state == 1)
        puttyLogEvent("Air pump ON");
    else
        puttyLogEvent("Air pump OFF");
}


void puttyAirPumpSpeed(unsigned char percent)
{
    if(percent == 0)
        puttyLogEvent("Air pump OFF");

    else if(percent == 25)
        puttyLogEvent("Air pump ON - 25%");

    else if(percent == 50)
        puttyLogEvent("Air pump ON - 50%");

    else if(percent == 75)
        puttyLogEvent("Air pump ON - 75%");

    else if(percent == 100)
        puttyLogEvent("Air pump ON - 100%");

    else
    {
        eusartWrite('@');

        uartWrite2Digits(time_min);

        eusartWrite(':');

        uartWrite2Digits(time_sec);

        eusartWriteString(" - Air pump ON - ");

        uartWriteNumber(percent);

        eusartWriteString("%\r\n");
    }
}


/* ================= SERVO / FEEDING ================= */

void puttyServoStatus(unsigned char state)
{
    if(state == 1)
        puttyLogEvent("Fish feeding started");
    else
        puttyLogEvent("Fish feeding completed");
}


/* ================= WATER CYCLING ================= */

void puttyWaterPumpStatus(unsigned char state)
{
    if(state == 1)
        puttyLogEvent(
            "Manual water cycling started - both pumps ON"
        );
    else
        puttyLogEvent(
            "Manual water cycling stopped - both pumps OFF"
        );
}


/* ================= ALARM ================= */

void puttyAlarmStatus(unsigned char mode)
{
    if(mode == 0)
        puttyLogEvent("System normal");

    else if(mode == 1)
        puttyLogEvent("WARNING alarm active");

    else if(mode == 2)
        puttyLogEvent("DANGER alarm active");
}


/* ================= EMERGENCY ================= */

void puttyEmergency(void)
{
    puttyLogEvent("EMERGENCY STOP activated");
}


/* ================= SENSOR WARNINGS ================= */

void puttyWaterWarning(void)
{
    puttyLogEvent("WARNING: Water level abnormal");
}


void puttyTurbidityWarning(void)
{
    puttyLogEvent("WARNING: Turbidity abnormal");
}


void puttyTemperatureWarning(void)
{
    puttyLogEvent("WARNING: Temperature abnormal");
}