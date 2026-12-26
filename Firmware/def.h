/************************************************************
 *
 *				def.h
 *
 *************************************************************/

#ifndef _def_H
#define _def_H
/****************************
                Defenition
 *****************************/
//#define SYS_FREQ        4000000
//#define FCY             SYS_FREQ/4

//TODO:         Xtal freq should be more than 12MHz

#define _XTAL_FREQ           12000000     //12MHz//4MHz internal
//#define Fcy                  _XTAL_FREQ /// 4
#define __TCY__                  1 / _XTAL_FREQ / 4
/****************************
                Include
 *****************************/
#include <xc.h>
#include <string.h>
#include <stdio.h>
/****************************
                Data types
 *****************************/
typedef unsigned char u8;
typedef unsigned int u16;
typedef unsigned short long int u24; //
typedef unsigned long int u32; //4294967295UL

typedef signed char s8;
typedef signed int s16;
typedef signed short long int s24; //
typedef signed long int s32; //-2147483648L ~~ 2147483647L

typedef float f16;
typedef double d32;



#endif		//end if def