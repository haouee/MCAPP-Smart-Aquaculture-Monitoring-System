#include <xc.h>
#include "config.h"

#define TM_CLK       PORTCbits.RC0
#define TM_DIO       PORTCbits.RC1

#define TM_CLK_TRIS  TRISCbits.TRISC0
#define TM_DIO_TRIS  TRISCbits.TRISC1

// 7-segment code for 0 to 9
const unsigned char tmDigit[10] =
{
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F  // 9
};

// Function declarations
void tmDelay(void);
void tmStart(void);
void tmStop(void);
void tmWriteByte(unsigned char data);
void initTM1637(void);
void tm1637_DisplayTime(unsigned char min, unsigned char sec);
void tm1637_DisplayNumber(unsigned int number);
void tm1637_Clear(void);

void tmDelay(void)
{
    __delay_us(5);
}

void tmStart(void)
{
    TM_DIO_TRIS = 0;
    TM_CLK_TRIS = 0;

    TM_DIO = 1;
    TM_CLK = 1;
    tmDelay();

    TM_DIO = 0;
    tmDelay();

    TM_CLK = 0;
}

void tmStop(void)
{
    TM_DIO_TRIS = 0;

    TM_CLK = 0;
    TM_DIO = 0;
    tmDelay();

    TM_CLK = 1;
    tmDelay();

    TM_DIO = 1;
    tmDelay();
}

void tmWriteByte(unsigned char data)
{
    unsigned char i;

    TM_DIO_TRIS = 0;

    for(i = 0; i < 8; i++)
    {
        TM_CLK = 0;

        if(data & 0x01)
            TM_DIO = 1;
        else
            TM_DIO = 0;

        tmDelay();

        TM_CLK = 1;
        tmDelay();

        data >>= 1;
    }

    // ACK bit from TM1637
    TM_CLK = 0;
    TM_DIO_TRIS = 1;     // release DIO
    tmDelay();

    TM_CLK = 1;
    tmDelay();

    TM_CLK = 0;
    TM_DIO_TRIS = 0;
}

void initTM1637(void)
{
    TM_CLK_TRIS = 0;
    TM_DIO_TRIS = 0;

    TM_CLK = 1;
    TM_DIO = 1;

    tm1637_Clear();
}

void tm1637_DisplayTime(unsigned char min, unsigned char sec)
{
    unsigned char d0, d1, d2, d3;

    d0 = min / 10;
    d1 = min % 10;
    d2 = sec / 10;
    d3 = sec % 10;

    tmStart();
    tmWriteByte(0x40);     // automatic address mode
    tmStop();

    tmStart();
    tmWriteByte(0xC0);     // start from first digit

    tmWriteByte(tmDigit[d0]);
    tmWriteByte(tmDigit[d1] | 0x80);   // colon ON
    tmWriteByte(tmDigit[d2]);
    tmWriteByte(tmDigit[d3]);

    tmStop();

    tmStart();
    tmWriteByte(0x88 | 0x07);   // display ON, brightness max
    tmStop();
}

void tm1637_DisplayNumber(unsigned int number)
{
    unsigned char d0, d1, d2, d3;

    if(number > 9999)
        number = 9999;

    d0 = (number / 1000) % 10;
    d1 = (number / 100) % 10;
    d2 = (number / 10) % 10;
    d3 = number % 10;

    tmStart();
    tmWriteByte(0x40);
    tmStop();

    tmStart();
    tmWriteByte(0xC0);

    tmWriteByte(tmDigit[d0]);
    tmWriteByte(tmDigit[d1]);
    tmWriteByte(tmDigit[d2]);
    tmWriteByte(tmDigit[d3]);

    tmStop();

    tmStart();
    tmWriteByte(0x88 | 0x07);
    tmStop();
}

void tm1637_Clear(void)
{
    tmStart();
    tmWriteByte(0x40);
    tmStop();

    tmStart();
    tmWriteByte(0xC0);

    tmWriteByte(0x00);
    tmWriteByte(0x00);
    tmWriteByte(0x00);
    tmWriteByte(0x00);

    tmStop();

    tmStart();
    tmWriteByte(0x88 | 0x07);
    tmStop();
}