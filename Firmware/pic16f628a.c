/********************************************************************
 *
 *				pic16f628a.c
 *
 ********************************************************************/

#include "pic16f628a.h"


u16 period = 0, pulseWidth = 0;
s16 Temperature = 0;
#ifdef SEVEN_SEG_OUT
u16 tem1 = 0;
u16 sign = 0, tem2 = 0;
#endif
#ifdef LCD_OUT
u8 len = 0;
u8 buf[18];
u8 tmp[2];
#endif

s16 main(void) {
    PCON = 0x0B; //4MHz,
    CMCON = 0x07; //Comprator multipexed with PORTA
    VRCON = 0x00; //Voltage ref multipexed with PORTA

    TRISA = 0x80;
    PORTA = 0x00;
    TRISB = 0x08;
    PORTB = 0x00;
    TRISBbits.TRISB3 = 1; //CCP1 input

#ifdef SEVEN_SEG_OUT
    TRIS_S_SEG_A = 0;
    TRIS_S_SEG_B = 0;
    TRIS_S_SEG_C = 0;
    TRIS_S_SEG_D = 0;
    TRIS_S_SEG_P = 0;

    TRIS_S_SEG_1 = 0;
    TRIS_S_SEG_2 = 0;
    TRIS_S_SEG_3 = 0;
    TRIS_S_SEG_4 = 0;
    TRIS_S_SEG_S = 0;
#endif

#ifdef LCD_OUT
    /* Set 8bit interface and two line display */
    OpenXLCD(FOUR_BIT & TWO_LINE & SEG1_50_SEG51_100 & COM1_COM16);
    /* Turn on the display */
    //    WriteCmdXLCD(DON & CURSOR_OFF & BLINK_OFF);
    PutsXLCD((u8*) "Period");
#endif


    while (1) {
        getTemperature();

#ifdef LCD_OUT

        WriteCmdXLCD(CLEAR_XLCD);
        WriteCmdXLCD(RETURN_CURSOR_HOME);

        memset(buf, 0, 18);
        len = sprintf(buf, "Pr:%u,Pw:%u", period, pulseWidth);

        PutsXLCD((u8*) buf);

        SetDDRamAddr(0x40);
        memset(buf, 0, 18);
        len = sprintf(buf, "Temp: %i", Temperature);
        //Setting point and symbols
        tmp[0] = buf[len - 2];
        tmp[1] = buf[len - 1];
        buf[len - 2] = '.';
        buf[len - 1] = tmp[0];
        buf[len ] = tmp[1];
        buf[len + 1] = 0xDF;
        buf[len + 2] = 'C';
        buf[len + 3] = '\0';

        PutsXLCD((u8*) buf);

        __delay_ms(500);
#endif

#ifdef SEVEN_SEG_OUT
        sign = (u16) (Temperature & 0x8000);
        //        tem1 = (!Temperature) + 1;
        tem1 = 8790;
        tem2 = tem1 % 10;
        tem1 /= 10;
        show(4, tem2, sign);
        tem2 = tem1 % 10;
        tem1 /= 10;
        show(3, tem2, sign);
        tem2 = tem1 % 10;
        tem1 /= 10;
        show(2, tem2, sign);
        tem2 = tem1 % 10;
        show(1, tem2, sign);
#endif

    }
}

void getTemperature() {

    CCP1CON = 0x00;
    TMR1L = 0x00;
    TMR1H = 0x00;
    T1CON = 0x00;
    //
    CCP1CON = 0x06;
    T1CON |= 0x01;
    while (!(PIR1 & 0x04)); //        while (!CCP1IF);


    CCP1CON = 0x00;
    TMR1L = 0x00;
    TMR1H = 0x00;
    //
    CCP1CON = 0x06;
    PIR1 &= 0xF3; //                  CCP1IF = 0;
    while (!(PIR1 & 0x04)); //        while (!CCP1IF);


    CCP1CON = 0x00;
    T1CON = 0x00;
    period = (CCPR1H * 256 + CCPR1L) >> 2;
    //
    TMR1L = 0x00;
    TMR1H = 0x00;
    //
    CCP1CON = 0x05;
    T1CON |= 0x01;

    PIR1 &= 0xF3; //                  CCP1IF = 0;
    while (!(PIR1 & 0x04)); //        while (!CCP1IF);

    CCP1CON = 0x00;
    TMR1L = 0x00;
    TMR1H = 0x00;


    CCP1CON = 0x04;

    PIR1 &= 0xF3; //                  CCP1IF = 0;
    while (!(PIR1 & 0x04)); //        while (!CCP1IF);
    CCP1CON = 0x00;
    T1CON = 0x00;

    pulseWidth = (CCPR1H * 256 + CCPR1L);
    PIR1 &= 0xF3; //                  CCP1IF = 0;


    Temperature = (s16) (((s32) (((s32) ((s32) pulseWidth * 10000) / period) - 3200) * 100) / 47); // it's OK

    //        while (pulseWidth > period) {
    //            pulseWidth -= period;
    //        }


}

void show(u16 which, u16 tem, u16 sign) {
    //TODO: Negative Sign shows by an Dashed LED
#ifdef SEVEN_SEG_OUT
    if (sign)S_SEG_S = 1;
    else if (!sign)S_SEG_S = 0;

    switch (which) {
        case 1:
            S_SEG_1 = 1;
            S_SEG_2 = 0;
            S_SEG_3 = 0;
            S_SEG_4 = 0;
            break;
        case 2:
            S_SEG_1 = 0;
            S_SEG_2 = 1;
            S_SEG_3 = 0;
            S_SEG_4 = 0;
            break;
        case 3:
            S_SEG_1 = 0;
            S_SEG_2 = 0;
            S_SEG_3 = 1;
            S_SEG_4 = 0;
            break;
        case 4:
            S_SEG_1 = 0;
            S_SEG_2 = 0;
            S_SEG_3 = 0;
            S_SEG_4 = 1;
            break;
    }
    switch (tem) {
        case 0:
            S_SEG_A = 0;
            S_SEG_B = 0;
            S_SEG_C = 0;
            S_SEG_D = 0;
            break;
        case 1:
            S_SEG_A = 1;
            S_SEG_B = 0;
            S_SEG_C = 0;
            S_SEG_D = 0;
            break;
        case 2:
            S_SEG_A = 0;
            S_SEG_B = 1;
            S_SEG_C = 0;
            S_SEG_D = 0;
            break;
        case 3:
            S_SEG_A = 1;
            S_SEG_B = 1;
            S_SEG_C = 0;
            S_SEG_D = 0;
            break;
        case 4:
            S_SEG_A = 0;
            S_SEG_B = 0;
            S_SEG_C = 1;
            S_SEG_D = 0;
            break;
        case 5:
            S_SEG_A = 1;
            S_SEG_B = 0;
            S_SEG_C = 1;
            S_SEG_D = 0;
            break;
        case 6:
            S_SEG_A = 0;
            S_SEG_B = 1;
            S_SEG_C = 1;
            S_SEG_D = 0;
            break;
        case 7:
            S_SEG_A = 1;
            S_SEG_B = 1;
            S_SEG_C = 1;
            S_SEG_D = 0;
            break;
        case 8:
            S_SEG_A = 0;
            S_SEG_B = 0;
            S_SEG_C = 0;
            S_SEG_D = 1;
            break;
        case 9:
            S_SEG_A = 1;
            S_SEG_B = 0;
            S_SEG_C = 0;
            S_SEG_D = 1;
            break;

    }
    __delay_ms(5);
    return;
#endif
}

void interrupt ISR() {
}




