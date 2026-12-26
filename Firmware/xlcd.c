#include "xlcd.h"

void InitXLCD() {
    RS_PIN = 0;
    E_PIN = 0;
    //
    TRIS_RW = 0;
    TRIS_RS = 0;
    TRIS_E = 0;
    //
    DATA_PIN_4 = 0;
    DATA_PIN_5 = 0;
    DATA_PIN_6 = 0;
    DATA_PIN_7 = 0;
    //
    TRIS_DATA_PIN_7 = 0;
    TRIS_DATA_PIN_6 = 0;
    TRIS_DATA_PIN_5 = 0;
    TRIS_DATA_PIN_4 = 0;
    //
    DATA_PIN_4 = 0;
    DATA_PIN_5 = 1;
    DATA_PIN_6 = 0;
    DATA_PIN_7 = 0;
    __delay_us(2000);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;
    //
    DATA_PIN_4 = 0;
    DATA_PIN_5 = 1;
    DATA_PIN_6 = 0;
    DATA_PIN_7 = 0;
    __delay_us(2000);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;
    //
    DATA_PIN_4 = 0;
    DATA_PIN_5 = 0;
    DATA_PIN_6 = 1;
    DATA_PIN_7 = 1;
    __delay_us(2000);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;
    //
    DATA_PIN_4 = 0;
    DATA_PIN_5 = 0;
    DATA_PIN_6 = 0;
    DATA_PIN_7 = 0;
    __delay_us(2000);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;
    //
    DATA_PIN_4 = 1;
    DATA_PIN_5 = 1;
    DATA_PIN_6 = 1;
    DATA_PIN_7 = 1;
    __delay_us(2000);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;
    //
    DATA_PIN_4 = 0;
    DATA_PIN_5 = 0;
    DATA_PIN_6 = 0;
    DATA_PIN_7 = 0;
    __delay_us(2000);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;
    //
    DATA_PIN_4 = 1;
    DATA_PIN_5 = 0;
    DATA_PIN_6 = 0;
    DATA_PIN_7 = 0;
    __delay_us(2000);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;
    //
    DATA_PIN_4 = 0;
    DATA_PIN_5 = 0;
    DATA_PIN_6 = 0;
    DATA_PIN_7 = 0;
    __delay_us(2000);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;
    //
    DATA_PIN_4 = 1;
    DATA_PIN_5 = 1;
    DATA_PIN_6 = 1;
    DATA_PIN_7 = 0;
    __delay_us(2000);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;

}

/*******************************************************************
Function Name:          OpenXLCD
Description:            This function configure the IO pins
                        and initializes the LCD controller
                        the lcdtype should contain data on the type
                        of interface and number of lines of display.
Input parameters:       char lcdtype
Return value:           none
 ********************************************************************/
void OpenXLCD(u8 lcdType) {
    InitXLCD();
    /* Allow a delay for POR.(minimum of 15ms) */
    __delay_ms(20);
    /* First Step  - Function Set as specified by lcdType*/
    WriteCmdXLCD(lcdType);
    /* Second Step - Display ON/OFF CONTROL*/
    WriteCmdXLCD(DON & BLINK_OFF & CURSOR_OFF);
    /* Third Step - LCD Clear	*/
    WriteCmdXLCD(CLEAR_XLCD);
    /*Fourth Step - Entry Mode Set	*/
    WriteCmdXLCD(ENTIRE_SHIFT_OFF); //& INCR_MODE);
} /* end of function */

/*********************************************************************
Function Name:             BusyXLCD
Description:               This function returns the busy status
                           of the LCD Controller.The Busy flag is
                           is MS bit when the Instruction Reg is read
Input parameters:          none
Return value:              char- returns 1 if Busy flag is set, else 0
 *********************************************************************/

u8 BusyXLCD(void) {
    u8 status;
    /* Configure all pins as input */
    TRIS_DATA_PIN_7 = 1;
    TRIS_DATA_PIN_6 = 1;
    TRIS_DATA_PIN_5 = 1;
    TRIS_DATA_PIN_4 = 1;

    RS_PIN = 0; /* for selecting AC for read */
    RW_PIN = 1; /* for read operation */
    /* delay tSU - specified setup time RS/CSU */
    __delay_us(200);

    E_PIN = 1; /* for enabling read/write */

    /* delay for data out */
    __delay_us(200);

    /* read the busy bit */
    if (DATA_PIN_7) /* busy flag */ {
        status = 1;
    } else {
        status = 0;
    }
    E_PIN = 0;

    /* minimum E pulse low */
    __delay_us(200);
    RS_PIN = 0;
    RW_PIN = 0;
    return status;
} /* end of function */

/*******************************************************************
Function Name:            WriteDataXLCD
Description:              This function writes a data byte into the
                          DDRam/CGRam of the LCD controller.The user
                          must first check the busy  status of the
                          LCD controller  by calling the BusyXLCD()
                          function.The data written can go to the
                          DDRam or CGRam depending on the previous
                          SetXXRamAddr( char) that was  called.
Input parameters:         char data
Return value:             void
 ********************************************************************/
void WriteDataXLCD(u8 data) {
    TRIS_E = 0;
    TRIS_RW = 0;
    TRIS_RS = 0;

    E_PIN = 0;
    RW_PIN = 0; /* enable write */
    RS_PIN = 1; /* select Data Reg */

    /* configure the common data pins as output */
    TRIS_DATA_PIN_7 = 0;
    TRIS_DATA_PIN_6 = 0;
    TRIS_DATA_PIN_5 = 0;
    TRIS_DATA_PIN_4 = 0;
    //
    DATA_PIN_7 = ((data & 0x80) >> 7);
    DATA_PIN_6 = ((data & 0x40) >> 6);
    DATA_PIN_5 = ((data & 0x20) >> 5);
    DATA_PIN_4 = ((data & 0x10) >> 4);
    __delay_us(40);
    E_PIN = 1;
    __delay_us(40);//need 37usec
    E_PIN = 0;
    //
    DATA_PIN_7 = ((data & 0x08) >> 3);
    DATA_PIN_6 = ((data & 0x04) >> 2);
    DATA_PIN_5 = ((data & 0x02) >> 1);
    DATA_PIN_4 = ((data & 0x01));
    __delay_us(40);
    E_PIN = 1;
    __delay_us(40);
    E_PIN = 0;

    RS_PIN = 0;
} /* end of function */

/*******************************************************************
Function Name :         WriteCmdXLCD
Description:            This function write a command to the
                        Instruction Register of the LCD controller.
                        The user must first check if the controller
                        is busy or not by calling the BusyXLCD()
                        function.
Input parameters:       char cmd
Return value:           void
 ********************************************************************/
void WriteCmdXLCD(u8 cmd) {
    E_PIN = 0;
    RW_PIN = 0; /* enable write */
    RS_PIN = 0; /* select Instruction Reg */

    TRIS_E = 0;
    TRIS_RW = 0;
    TRIS_RS = 0;
    /* configure the common data pins as output */
    TRIS_DATA_PIN_7 = 0;
    TRIS_DATA_PIN_6 = 0;
    TRIS_DATA_PIN_5 = 0;
    TRIS_DATA_PIN_4 = 0;

    DATA_PIN_7 = ((cmd & 0x80) >> 7);
    DATA_PIN_6 = ((cmd & 0x40) >> 6);
    DATA_PIN_5 = ((cmd & 0x20) >> 5);
    DATA_PIN_4 = ((cmd & 0x10) >> 4);
    __delay_us(40);
    E_PIN = 1;
    __delay_us(2000);//some commands need more than 1.52msec
    E_PIN = 0;
    //
    DATA_PIN_7 = ((cmd & 0x08) >> 3);
    DATA_PIN_6 = ((cmd & 0x04) >> 2);
    DATA_PIN_5 = ((cmd & 0x02) >> 1);
    DATA_PIN_4 = ((cmd & 0x01));
    //
    __delay_us(40);
    E_PIN = 1;
    __delay_us(2000);
    E_PIN = 0;


} /* end of function */

/*******************************************************************
Function Name :         setDDRamAddr
Description   :         This function sets the display data address
                        of the LCD controller.
                        The user must first check if the controller
                        is busy or not by calling the busyXLCD()
                        function.
Input parameters:       char address
Return value:           void
 ********************************************************************/
void SetDDRamAddr(u8 address) {
    RW_PIN = 0; /* enable write */
    RS_PIN = 0; /* select Instruction Reg */

    /* configure the common data pins as output */
    TRIS_DATA_PIN_7 = 0;
    TRIS_DATA_PIN_6 = 0;
    TRIS_DATA_PIN_5 = 0;
    TRIS_DATA_PIN_4 = 0;

    /*DB7 must be 1 for setting DDRam ADDR */
    DATA_PIN_7 = 1;

    /* address is only of 7 bits in length */
    DATA_PIN_6 = ((address & 0x40) >> 6);
    DATA_PIN_5 = ((address & 0x20) >> 5);
    DATA_PIN_4 = ((address & 0x10) >> 4);

    __delay_us(40);
    E_PIN = 1;
    __delay_us(40);
    E_PIN = 0;
    //
    DATA_PIN_7 = ((address & 0x08) >> 3);
    DATA_PIN_6 = ((address & 0x04) >> 2);
    DATA_PIN_5 = ((address & 0x02) >> 1);
    DATA_PIN_4 = ((address & 0x01));

    __delay_us(40);
    E_PIN = 1;
    __delay_us(40);
    E_PIN = 0;

} /*  end of function */

/*******************************************************************
Function Name:          setCGRamAddr
Description:            This function sets the character generator
                        address of the LCD controller.The user must
                        first check if the controller is busy or not
                        by calling the busyXLCD() function.
Input parametes:        char address
Return value:           void
 ********************************************************************/
void SetCGRamAddr(u8 address) {
    RW_PIN = 0; /* enable write */
    RS_PIN = 0; /* Select Instruction Reg */

    /* configure the common data pins as output */
    TRIS_DATA_PIN_7 = 0;
    TRIS_DATA_PIN_6 = 0;
    TRIS_DATA_PIN_5 = 0;
    TRIS_DATA_PIN_4 = 0;

    DATA_PIN_7 = 0;
    /* DB6 must be 1 for setting CGRam ADDR */
    DATA_PIN_6 = 1;
    /* address is only of 6 bits in length */
    DATA_PIN_5 = ((address & 0x20) >> 5);
    DATA_PIN_4 = ((address & 0x10) >> 4);
    //
    __delay_us(40);
    E_PIN = 1;
    __delay_us(40);
    E_PIN = 0;
    //
    DATA_PIN_7 = ((address & 0x08) >> 3);
    DATA_PIN_6 = ((address & 0x04) >> 2);
    DATA_PIN_5 = ((address & 0x02) >> 1);
    DATA_PIN_4 = ((address & 0x01));
    //
    __delay_us(40);
    E_PIN = 1;
    __delay_us(40);
    E_PIN = 0;


} /* end of function */

/*******************************************************************
Function Name:          PutsXLCD
Description:            This function writes a string of characters
                        into the LCD controller.it stops transmission
                        before the null character.(which is not sent).
Input parameters:       char  *buffer
Return value:           void
 ********************************************************************/
void PutsXLCD(u8 *buffer) {
    __delay_us(1520);
    while (*buffer != '\0') {
        /* wait for command completion */
        //        while (BusyXLCD());

        WriteDataXLCD(*buffer); /* calling another function */
        /* to write each char to the lcd module */
        /* check next char */
        buffer++;
    }
    /* wait for command completion */
    //    while (BusyXLCD());

} /* end of function */

