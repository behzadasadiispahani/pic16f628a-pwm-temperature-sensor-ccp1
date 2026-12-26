



#ifndef __XLCD_H
#define __XLCD_H

#include "def.h"
#include <xc.h>

/* 4-bit */
/* DATA_PORT defines the port to which the LCD data lines are connected */
#define RS_PIN              PORTAbits.RA0
#define E_PIN               PORTAbits.RA1
#define RW_PIN              PORTAbits.RA2
//
#define TRIS_RS             TRISAbits.TRISA0
#define TRIS_E              TRISAbits.TRISA1
#define TRIS_RW             TRISAbits.TRISA2
//
#define DATA_PIN_4          PORTBbits.RB4
#define DATA_PIN_5          PORTBbits.RB5
#define DATA_PIN_6          PORTBbits.RB6
#define DATA_PIN_7          PORTBbits.RB7
//
#define TRIS_DATA_PIN_4     TRISBbits.TRISB4
#define TRIS_DATA_PIN_5     TRISBbits.TRISB5
#define TRIS_DATA_PIN_6     TRISBbits.TRISB6
#define TRIS_DATA_PIN_7     TRISBbits.TRISB7
/* Display ON/OFF Control defines */
#define DON         0x0f  /* Display on      */
#define DOFF        0x0b  /* Display off     */
#define CURSOR_ON   0x0f  /* Cursor on       */
#define CURSOR_OFF  0x0d  /* Cursor off      */
#define BLINK_ON    0x0f  /* Cursor Blink    */
#define BLINK_OFF   0x0e  /* Cursor No Blink */
/* Cursor or Display Shift defines */
#define SHIFT_CUR_LEFT    0x13  /* Cursor shifts to the left   */
#define SHIFT_CUR_RIGHT   0x17  /* Cursor shifts to the right  */
#define SHIFT_DISP_LEFT   0x1b  /* Display shifts to the left  */
#define SHIFT_DISP_RIGHT  0x1f  /* Display shifts to the right */
/* Function Set defines */
#define FOUR_BIT   0x2f  /* 4-bit Interface               */
//#define EIGHT_BIT  0x3f  /* 8-bit Interface               */
/* defines for no of lines */
#define SINGLE_LINE           0x37  /* Single line display  */
#define TWO_LINE              0x3F  /* Two line display  */
/* defines for segment data transfer direction */
#define SEG1_50_SEG51_100     0x39  /* SEG1->SEG50 ,SEG51->SEG100 */
//#define SEG1_50_SEG100_51     0x3d  /* SEG1->SEG50 ,SEG100->SEG51 */
//#define SEG100_51_SEG50_1     0x3b  /* SEG100->SEG51,SEG50->SEG1 */
//#define SEG100_51_SEG1_50     0x3f  /* SEG100->SEG51,SEG1->SEG50 */
/* Some Command Type defines							*/
#define CLEAR_XLCD		0x01		/* Clears the LCD		*/
#define RETURN_CURSOR_HOME	0x02		/* Returns the cursor to the HOME position	*/
/* Entry Mode Options	*/
#define INCR_MODE		0x07		/* Increment mode		*/
#define DECR_MODE		0x05		/* Decrement Mode	*/
#define ENTIRE_SHIFT_OFF	0x06		/* Shift Entire Display 	*/
#define ENTIRE_SHIFT_ON	0x07		/* Dont Shift Entire Display	*/
/* defines for COM data transfer direction */
#define COM1_COM16            0x3e  /* Data transfer direction is COM1 to COM16 */
#define COM16_COM1            0x3f  /* Data transfer direction is COM16 to COM1 */

/* OpenXLCD
 * Configures I/O pins for external LCD
 */
void OpenXLCD(u8); // __attribute__((section(".libperi")));

/* SetCGRamAddr
 * Sets the character generator address
 */
void SetCGRamAddr(u8); // __attribute__((section(".libperi")));

/* SetDDRamAddr
 * Sets the display data address
 */
void SetDDRamAddr(u8); // __attribute__((section(".libperi")));

/* BusyXLCD
 * Returns the busy status of the LCD
 */
u8 BusyXLCD(void); // __attribute__((section(".libperi")));

/* WriteCmdXLCD
 * Writes a command to the LCD
 */
void WriteCmdXLCD(u8); // __attribute__((section(".libperi")));

/* WriteDataXLCD
 * Writes a data byte to the LCD
 */
void WriteDataXLCD(u8); // __attribute__((section(".libperi")));

/* putsXLCD
 * Writes a string of characters to the LCD
 */
void PutsXLCD(u8 *); // __attribute__((section(".libperi")));

#define putrsXLCD   putsXLCD
#define getcXLCD    ReadDataXLCD
#define putcXLCD    WriteDataXLCD

#endif
