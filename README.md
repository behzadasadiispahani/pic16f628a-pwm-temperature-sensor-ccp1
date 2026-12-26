Bare-Metal PWM Temperature Measurement & Custom Display Drivers (PIC16F628A)

Archived Independent Bare-Metal Firmware Project (2014) — MPLAB X / XC8
A register-level Embedded C project for the Microchip PIC16F628A microcontroller designed to decode ratiometric PWM/duty-cycle temperature sensors (such as Analog Devices TMP03 / TMP04) without an ADC, utilizing the hardware CCP1 Capture module and custom from-scratch 4-bit HD44780 LCD and multiplexed 7-segment drivers.

⚙️ Technical Architecture & Key Features

1. Hardware CCP1 Duty-Cycle & Period Capture (RB3/CCP1):
	• Measures the incoming sensor waveform strictly in hardware using Timer1 (1:1 prescaler) and dynamic reconfiguration of the CCP1 control register (CCP1CON):
		• Period Measurement (CCP1CON = 0x06): Captures every 4th rising edge (CCPR1H:CCPR1L >> 2) to compute an averaged, jitter-free signal period.
		• Pulse-Width Measurement (CCP1CON = 0x05 → 0x04): Switches dynamically between rising-edge and falling-edge capture modes to isolate the exact high-time (pulseWidth) of the sensor signal.
2. Fixed-Point Ratiometric Temperature Calculation:
	• Computes temperature in degrees Celsius using 32-bit integer arithmetic (avoiding floating-point overhead on an 8-bit MCU) based on the standard TMP03/TMP04 transfer function:
\(T(^{\circ }\text{C})=\frac{\left(\frac{\text{PulseWidth}}{\text{Period}}\times 10000-3200\right)\times 100}{47}\)
	• Formats the resulting fixed-point integer into a human-readable string with two decimal places (XX.XX°C).
3. Custom Bare-Metal Display Drivers (Compile-Time Selectable):
	• 4-Bit HD44780 Character LCD (xlcd.c / xlcd.h): Custom bit-banged 4-bit parallel driver (RB4–RB7 data lines, RA0–RA2 control pins) implementing HD44780 initialization sequences, DDRAM/CGRAM addressing, and busy-flag polling.
	• Multiplexed 4-Digit 7-Segment Support (#ifdef SEVEN_SEG_OUT): Compile-time macro switching enabling BCD output (RA0–RA3), digit multiplexing (RB0–RB2, RB4), and negative sign LED control (RB5).

💻 Repository Structure

Show Code
(Note: Before uploading PIC30F4011.c and PIC30F4011.h into the Firmware/ folder, rename them to main.c and main.h and update #include "PIC30F4011.h" accordingly to match the target PIC16F628A architecture.)

🛠 Key Technologies & Skills Demonstrated

• Microcontroller & Registers: Microchip PIC16F628A, Bare-Metal Register Manipulation (CCP1CON, T1CON, PIR1, CMCON), MPLAB X & XC8 Compiler
• Signal Processing: Hardware Input Capture (Period & Duty-Cycle Measurement), 32-bit Fixed-Point Math on 8-bit MCUs
• Peripheral Drivers: Custom 4-Bit HD44780 LCD Driver (xlcd
