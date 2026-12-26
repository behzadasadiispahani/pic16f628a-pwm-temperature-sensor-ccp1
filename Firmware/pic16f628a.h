/********************************************************************
 *
 *				pic16f628a.h
 *
 ********************************************************************/

#ifndef ___PIC16F628A_H
#define ___PIC16F628A_H



#define LCD_OUT

//#define SEVEN_SEG_OUT
/****************************
                Include
 *****************************/
#include "def.h"
#include <xc.h>
#ifdef LCD_OUT
#include "xlcd.h"
#endif
//__CONFIG(WDTDIS);

// PIC16F628A Configuration Bit Settings

// 'C' source line config statements


// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

// CONFIG
//#pragma config FOSC = INTOSCCLK // Oscillator Selection bits (INTOSC oscillator: CLKOUT function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config FOSC = XT        // Oscillator Selection bits (XT oscillator: Crystal/resonator on RA6/OSC2/CLKOUT and RA7/OSC1/CLKIN)
//#pragma config FOSC = INTOSCIO  // Oscillator Selection bits (INTOSC oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RA5/MCLR/VPP Pin Function Select bit (RA5/MCLR/VPP pin function is MCLR)
#pragma config BOREN = OFF       // Brown-out Detect Enable bit (BOD enabled)
#pragma config LVP = OFF        // Low-Voltage Programming Enable bit (RB4/PGM pin has digital I/O function, HV on MCLR must be used for programming)
#pragma config CPD = ON        // Data EE Memory Code Protection bit (Data memory code protection off)
#pragma config CP = ON         // Flash Program Memory Code Protection bit (Code protection off)




/**
 *     public variable should be define in c files instead of h files.
 *     After that, can redefine it as extern variable in any h files.
       Can't assign any values while redefining it with extern key.
 */



#ifdef SEVEN_SEG_OUT
#define S_SEG_A                 PORTAbits.RA0
#define S_SEG_B                 PORTAbits.RA1
#define S_SEG_C                 PORTAbits.RA2
#define S_SEG_D                 PORTAbits.RA3
#define S_SEG_P                 PORTAbits.RA4

#define S_SEG_1                 PORTBbits.RB0
#define S_SEG_2                 PORTBbits.RB1
#define S_SEG_3                 PORTBbits.RB2
#define S_SEG_4                 PORTBbits.RB4
#define S_SEG_S                 PORTBbits.RB5

#define TRIS_S_SEG_A                 TRISAbits.TRISA0
#define TRIS_S_SEG_B                 TRISAbits.TRISA1
#define TRIS_S_SEG_C                 TRISAbits.TRISA2
#define TRIS_S_SEG_D                 TRISAbits.TRISA3
#define TRIS_S_SEG_P                 TRISAbits.TRISA4

#define TRIS_S_SEG_1                 TRISBbits.TRISB0
#define TRIS_S_SEG_2                 TRISBbits.TRISB1
#define TRIS_S_SEG_3                 TRISBbits.TRISB2
#define TRIS_S_SEG_4                 TRISBbits.TRISB4
#define TRIS_S_SEG_S                 TRISBbits.TRISB5

#endif


void getTemperature();
void show(u16 which, u16 tem, u16 sign);
#endif		//end if def
