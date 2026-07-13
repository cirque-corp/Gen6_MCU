/*--------------------------------------------------------------------------*\

	Filename       : FWMisc.h
	Description    : conatins common FW required items from the U1 code
  ------------------
	Date           : 2020-02-10
	Copyright	   : (C) 2020 by Cirque Corporation
					 Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __FWMISC_H__
#define __FWMISC_H__

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define	cFalse					(0)
#define	cTrue					(1)

#define	cCLR					(0)
#define	cSET					(1)

#define	cBIT0					(0x01)
#define	cBIT1					(0x02)
#define	cBIT2					(0x04)
#define	cBIT3					(0x08)
#define	cBIT4					(0x10)
#define	cBIT5					(0x20)
#define	cBIT6					(0x40)
#define	cBIT7					(0x80)
#define	cBIT8					(0x0100)
#define	cBIT9					(0x0200)
#define	cBIT10  				(0x0400)
#define	cBIT11  				(0x0800)
#define	cBIT12  				(0x1000)
#define	cBIT13  				(0x2000)
#define	cBIT14  				(0x4000)
#define	cBIT15  				(0x8000)
#define	cBIT16  				(0x010000)
#define	cBIT17  				(0x020000)
#define	cBIT18  				(0x040000)
#define	cBIT19  				(0x080000)
#define	cBIT20  				(0x100000)
#define	cBIT21  				(0x200000)
#define	cBIT22  				(0x400000)
#define	cBIT23  				(0x800000)
#define	cBIT24  				(0x01000000)
#define	cBIT25  				(0x02000000)
#define	cBIT26  				(0x04000000)
#define	cBIT27  				(0x08000000)
#define	cBIT28  				(0x10000000)
#define	cBIT29  				(0x20000000)
#define	cBIT30  				(0x40000000)
#define	cBIT31  				(0x80000000)

#define EnableInterrupts {}
#define DisableInterrupts {}

void SPGP_CLR_F(uint32_t CLR_bit);
void SPGP_SET_F(uint32_t SET_bit);

//void S16_FIR_Filter_1_2(int16_t data, int16_t *dst);
//void S16_FIR_Filter_1_4(int16_t data, int16_t *dst);
//void S16_FIR_Filter_1_8(int16_t data, int16_t *dst);
//void S8_FIR_Filter_1_2(int8_t data, int8_t *dst);
//void S8_FIR_Filter_1_4(int8_t data, int8_t *dst);
//void S8_FIR_Filter_1_8(int8_t data, int8_t *dst);

//--
//void U16_FIR_SUM2(uint16_t data, uint16_t *dst);
//void U16_FIR_SUM4(uint16_t data, uint16_t *dst);
//void U16_FIR_SUM8(uint16_t data, uint16_t *dst);
//void U16_FIR_SUM16(uint16_t data, uint16_t *dst);

void S16_FIR_Filter_1_2(int16_t data, int16_t *dst);
void S16_FIR_Filter_1_4(int16_t data, int16_t *dst);

void U16_FIR_Filter_1_2(uint16_t data, uint16_t *dst);
void U16_FIR_Filter_1_4(uint16_t data, uint16_t *dst);

void U32_FIR_SUM2(uint32_t data, uint32_t *dst);
void U32_FIR_SUM4(uint32_t data, uint32_t *dst);
void U32_FIR_SUM8(uint32_t data, uint32_t *dst);
void U32_FIR_SUM16(uint32_t data, uint32_t *dst);
//--

void U32_FIR_SUM32(uint32_t data, uint32_t *dst);
void U32_FIFO_AVG32(uint32_t data, uint16_t *dst1, uint32_t *dst2);

void Clear_UINT16(uint32_t num, uint16_t *mem);

//-------------------------------------------------------------------------------

#if (STICKPOINTERDLL_BUILD == 1)

///** Stores a 16-bit value in little endian order */
#define STORE_LITTLE_ENDIAN_16(x) ((uint16_t)((((uint16_t)(x) << 8) & 0xFF00) | (((uint16_t)(x) >> 8) & 0x00FF)))
///** Stores a 32-bit value in little endian order */
#define STORE_LITTLE_ENDIAN_32(x) ((uint32_t)((((uint32_t)(x) << 24) & 0xFF000000) | (((uint32_t)(x) << 8) & 0x00FF0000) | (((uint32_t)(x) >> 8) & 0x0000FF00) | (((uint32_t)(x) >> 24) & 0x000000FF)))

#endif

uint16_t Abs(int16_t x);

/********************************************************************************
+-------------------------------------------------------------------------------+
| Cast 2 Little-Endian formatted bytes as uint16_t						  		|
+-------------------------------------------------------------------------------+
*********************************************************************************/
uint16_t BYTE2UINT16(uint8_t* mem);

//---------------------------------------------------------------------------------
//  WORD_COPY(2byte copy)
//  	num_WORD	: Transfer count (0-254)
//  	*get		: Transfer source start address
//  	*set		: Transfer destination start address
//---------------------------------------------------------------------------------
void WORD_COPY(uint8_t num_word, uint16_t *get, uint16_t *set);

//---------------------------------------------------------------------------------
//  DWORD_COPY(4bytes copy)
//  	num_DWORD	: Transfer count (0-254)
//  	*get		: Transfer source start address
//  	*set		: Transfer destination start address
//---------------------------------------------------------------------------------
void DWORD_COPY(uint8_t num_dword, uint32_t *get, uint32_t *set);

//---------------------------------------------------------------------------------
//  WORD_X16COPY(2byte copy) Multiply by 16 and copy
//  	num_WORD	: Transfer count(0-65534)
//  	*get		: Transfer source start address
//  	*set		: Transfer destination start address
//---------------------------------------------------------------------------------
void WORD_X16COPY(uint16_t num_word, uint16_t *get, uint16_t *set);

//---------------------------------------------------------------------------------
//  Clear Memory
//  	num	: Transfer count
//  	*mem: Clear start address
//---------------------------------------------------------------------------------
void Clear_UINT32(uint32_t num, uint32_t *mem);

//void Clear_UINT16(uint32_t num, uint16_t *mem);

void Clear_UINT8(uint32_t num, uint8_t *mem);

void CLEAR_GLOBAL_MEMORY(void);

//---------------------------------------------------------------------------------
//  Memory Count-Up
//---------------------------------------------------------------------------------
void Count_Up_uint8(uint8_t* mem);

/********************************************************************************************
+-------------------------------------------------------------------------------------------+
|  High-speed vector operation													       		|
+-------------------------------------------------------------------------------------------+
*********************************************************************************************/
int32_t VectorXY(int32_t x, int32_t y);

/********************************************************************************
+-------------------------------------------------------------------------------+
|  Absolute value conversion										      		|
+-------------------------------------------------------------------------------+
*********************************************************************************/
uint16_t Abs(int16_t x);

#endif //__FWMISC_H__

#ifdef __cplusplus
}
#endif
