#include <xc.h>
#include "config.h"

/* Initialization */
void initSysPins(void);
void ADC_Init(void);
void initLCD(void);

void initSysTimer0(void);
void initSysTimer1(void);
void initSysTimer3(void);

void initSysPWM(void);
void initSysExtInt(void);
void initServo(void);
void initTM1637(void);
void initSysUart(void);

/* UART / PuTTY */
void puttyStartup(void);
void puttyLogEvent(const char *message);

/* Tasks */
void showLoadingScreen(void);
void showMenu(void);
void menuTask(void);
void usrTask_Emergency(void);
void dspTask_SensorOnLCD(void);
void timeTask_Display(void);


void main(void)
{
    /* Configure PIC pins first */
    initSysPins();

    /* Start UART */
    initSysUart();

    /* Test/startup message to PuTTY */
    puttyStartup();

    ADC_Init();

    initLCD();

    showLoadingScreen();

    initSysPWM();
    initServo();

    initTM1637();

    initSysTimer1();
    initSysTimer3();

    initSysExtInt();
    initSysTimer0();

    puttyLogEvent("System ready");

    showMenu();


    while(1)
    {
        usrTask_Emergency();

        dspTask_SensorOnLCD();

        timeTask_Display();

        menuTask();
    }
}

void initSysPins(void)
{
    ANSELA = 0x00;        // PORTA all digital
    ANSELB = 0x20;        // RB5 analog for turbidity
    ANSELC = 0x00;        // PORTC all digital
    ANSELD = 0x00;        // PORTD all digital
    ANSELE = 0x00;        // PORTE all digital

    TRISA = 0b11000000;         // RA0-RA3 LEDs outputs

    TRISB = 0b00100111;   // RB0, RB1, RB2, RB5 inputs; RB4 buzzer output

    TRISC = 0b10000000;   // RC7 UART RX input; RC2, RC3, RC5, RC6 outputs

    TRISD = 0b00000010;   // RD1 ultrasonic ECHO input; others outputs

    TRISE = 0b00000100;   // RE2 DS18B20 input; RE0/RE1 LCD outputs
}