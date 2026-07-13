/*--------------------------------------------------------------------------*\

	Filename       : FWMisc.c
	Description    : conatins common FW required items for stick pointer code
                     to function
  ------------------
	Date           : 2020-02-10
	Copyright	   : (C) 2020 by Cirque Corporation
					 Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "StickPointer_GlobalRamMap.h"
#include "FWMisc.h"

// these elements are not in the Borax FW

//-- 
//void S16_FIR_Filter_1_4(int16_t data, int16_t *dst)
//{
//    *dst = (int16_t)((3 * (int32_t)(*dst) + (int32_t)data) / 4);// 1/4 moving average (4% or less truncation error, does not converge)
//}
//
//void U16_FIR_SUM2(uint16_t data, uint16_t *dst)
//{
//    *dst = *dst - ((*dst) >> 1) + data;						// 1/2 moving average SUM2
//}
//
//void U16_FIR_SUM4(uint16_t data, uint16_t *dst)
//{
//    *dst = *dst - ((*dst) >> 2) + data;						// 1/4 moving average
//}
//
//void U16_FIR_SUM8(uint16_t data, uint16_t *dst)
//{
//    *dst = *dst - ((*dst) >> 3) + data;						// 1/8 moving average
//}
//
//void U16_FIR_SUM16(uint16_t data, uint16_t *dst)
//{
//    *dst = *dst - ((*dst) >> 4) + data;						// 1/16 moving average
//}

void U16_FIR_Filter_1_4(uint16_t data, uint16_t *dst)
{
    *dst = (uint16_t)((3 * (uint32_t)(*dst) + (uint32_t)data) / 4);// 1/4 moving average (4% or less truncation error, does not converge)
}

void U16_FIR_Filter_1_2(uint16_t data, uint16_t *dst)
{
    *dst = (uint16_t)(((uint32_t)(*dst) + (uint32_t)data) / 2);	// 1/2 moving average (2% or less truncation error, does not converge)
}


void S16_FIR_Filter_1_4(int16_t data, int16_t *dst)
{
    *dst = (int16_t)((3 * (int32_t)(*dst) + (int32_t)data) / 4);// 1/4 moving average (4% or less truncation error, does not converge)
}

void U32_FIR_SUM2(uint32_t data, uint32_t *dst)
{
    *dst = *dst - ((*dst) >> 1) + data;						// 1/2 moving average SUM2
}

void U32_FIR_SUM4(uint32_t data, uint32_t *dst)
{
    *dst = *dst - ((*dst) >> 2) + data;						// 1/4 moving average
}

void U32_FIR_SUM8(uint32_t data, uint32_t *dst)
{
    *dst = *dst - ((*dst) >> 3) + data;						// 1/8 moving average
}

void U32_FIR_SUM16(uint32_t data, uint32_t *dst)
{
    *dst = *dst - ((*dst) >> 4) + data;						// 1/16 moving average
}
//--

void U32_FIR_SUM32(uint32_t data, uint32_t *dst)
{
    *dst = *dst - ((*dst) >> 5) + data;						// 1/32 moving average
}

void U32_FIFO_AVG32(uint32_t data, uint16_t *dst1, uint32_t *dst2)
{
    *dst2 = *dst2 - (uint32_t)(*dst1) + data;					// Accumulation of 32 ring buffers
    *dst1 = (uint16_t)data;									// Data set for 32 ring buffers
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  Operation flag clear & set											      	|
+-------------------------------------------------------------------------------+
*********************************************************************************/
void SPGP_CLR_F(uint32_t CLR_bit)
{
    DisableInterrupts;												// Disable interrupts
    g_gp_f &= ~(CLR_bit);											// Clear bit
    EnableInterrupts;												// Enable interrupts
}
void SPGP_SET_F(uint32_t SET_bit)
{
    DisableInterrupts;												// Disable interrupts
    g_gp_f |= SET_bit;												// Set bit
    EnableInterrupts;												// Enable interrupts
}

#if (STICKPOINTERDLL_BUILD == 1)
// The elements below already exist somewhere else in Borax FW

/********************************************************************************
+-------------------------------------------------------------------------------+
|  Moving average filter (Careful of signed significant digits)					|
+-------------------------------------------------------------------------------+
*********************************************************************************/
//void S16_FIR_Filter_1_2(int16_t data, int16_t *dst)
//{
//    *dst = (int16_t)(((int32_t)(*dst) + (int32_t)data) / 2);	// 1/2 moving average (2% or less truncation error, does not converge)
//}

//void S16_FIR_Filter_1_8(int16_t data, int16_t *dst)
//{
//    *dst = (int16_t)((7 * (int32_t)(*dst) + (int32_t)data) / 8);// 1/8 moving average (8% or less truncation error, does not converge)
//}

//void S8_FIR_Filter_1_2(int8_t data, int8_t *dst)
//{
//    *dst = (int8_t)(((int32_t)(*dst) + (int32_t)data) / 2);		// 1/2 moving average (2% or less truncation error, does not converge)
//}

//void S8_FIR_Filter_1_4(int8_t data, int8_t *dst)
//{
//    *dst = (int8_t)((3 * (int32_t)(*dst) + (int32_t)data) / 4);	// 1/4 moving average (4% or less truncation error, does not converge)
//}

//void S8_FIR_Filter_1_8(int8_t data, int8_t *dst)
//{
//    *dst = (int8_t)((7 * (int32_t)(*dst) + (int32_t)data) / 8);	// 1/8 moving average (8% or less truncation error, does not converge)
//}

void S16_FIR_Filter_1_2(int16_t data, int16_t *dst)
{
    *dst = (int16_t)(((int32_t)(*dst) + (int32_t)data) / 2);	// 1/2 moving average (2% or less truncation error, does not converge)
}

/********************************************************************************
+-------------------------------------------------------------------------------+
| Cast 2 Little-Endian formatted bytes as uint16_t						  		|
+-------------------------------------------------------------------------------+
*********************************************************************************/
uint16_t BYTE2UINT16(uint8_t* mem)
{
    return(((uint16_t)(*(mem + 1)) << 8) + (uint16_t)(*mem));
}

//---------------------------------------------------------------------------------
//  WORD_COPY(2byte copy)
//  	num_WORD	: Transfer count (0-254)
//  	*get		: Transfer source start address
//  	*set		: Transfer destination start address
//---------------------------------------------------------------------------------
void WORD_COPY(uint8_t num_word, uint16_t *get, uint16_t *set)
{
    for (; num_word != 0; num_word--, set++, get++)	*set = *get;
}

//---------------------------------------------------------------------------------
//  DWORD_COPY(4bytes copy)
//  	num_DWORD	: Transfer count (0-254)
//  	*get		: Transfer source start address
//  	*set		: Transfer destination start address
//---------------------------------------------------------------------------------
void DWORD_COPY(uint8_t num_dword, uint32_t *get, uint32_t *set)
{
    for (; num_dword != 0; num_dword--, set++, get++)	*set = *get;
}

//---------------------------------------------------------------------------------
//  WORD_X16COPY(2byte copy) Multiply by 16 and copy
//  	num_WORD	: Transfer count(0-65534)
//  	*get		: Transfer source start address
//  	*set		: Transfer destination start address
//---------------------------------------------------------------------------------
void WORD_X16COPY(uint16_t num_word, uint16_t *get, uint16_t *set)
{
    for (; num_word != 0; num_word--, set++, get++)	*set = (*get) << 4;
}

//---------------------------------------------------------------------------------
//  Clear Memory
//  	num	: Transfer count
//  	*mem: Clear start address
//---------------------------------------------------------------------------------
void Clear_UINT32(uint32_t num, uint32_t *mem)
{
    uint32_t *mem_end;
    for (mem_end = mem + num; mem < mem_end; mem++)		*mem = 0;
}

void Clear_UINT16(uint32_t num, uint16_t *mem)
{
    uint16_t *mem_end;
    for (mem_end = mem + num; mem < mem_end; mem++)		*mem = 0;
}

void Clear_UINT8(uint32_t num, uint8_t *mem)
{
    uint8_t *mem_end;
    for (mem_end = mem + num; mem < mem_end; mem++)		*mem = 0;
}

void CLEAR_GLOBAL_MEMORY(void)
{
    uint32_t *mem;
    // After 0x801D00 is the stack area
    for (mem = (uint32_t*)0x800100; mem < (uint32_t*)0x801D00; mem++)	*mem = 0;
}

//---------------------------------------------------------------------------------
//  Memory Count-Up
//---------------------------------------------------------------------------------
void Count_Up_uint8(uint8_t* mem)
{
    if (*mem < 0xFF)		(*mem)++;
}

/********************************************************************************************
+-------------------------------------------------------------------------------------------+
|  High-speed vector operation													       		|
+-------------------------------------------------------------------------------------------+
*********************************************************************************************/
int32_t VectorXY(int32_t x, int32_t y)
{
    int32_t tmp, dist_x, dist_y;

    dist_x = (int32_t)Abs((int16_t)x);
    dist_y = (int32_t)Abs((int16_t)y);
    tmp = dist_x + dist_y;
    if (dist_x < dist_y)
        return(tmp - (2 * dist_x) / 3);
    else
        return(tmp - (2 * dist_y) / 3);
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  Absolute value conversion										      		|
+-------------------------------------------------------------------------------+
*********************************************************************************/
uint16_t Abs(int16_t x)
{
    return (uint16_t)((x >= 0) ? x : -x);
}

#endif
