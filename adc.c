#include <xc.h>
#include "config.h"

void ADC_Init(void)
{
    ADREF  = 0x00;
    ADCLK  = 0x03;
    ADACQ  = 0x00;
    ADCON0 = 0b10000100;
}


unsigned int ADC_Read(unsigned char channel)
{
    unsigned int result;

    ADPCH = channel;

    __delay_us(5);

    ADCON0bits.ADGO = 1;

    while(ADCON0bits.ADGO == 1);

    result = ((unsigned int)ADRESH << 8) | ADRESL;

    return result;
}