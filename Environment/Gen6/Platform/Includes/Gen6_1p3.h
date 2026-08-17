#ifndef __GEN6_1P3_H__
#define __GEN6_1P3_H__

#include <stdint.h>
#include <stdbool.h>

#if !defined(__GNUC__) && defined(WIN32)
#define _ESI_COMPILER_H // Prevent compiler.h from being included in other files
/* #defines usually provided by EnSilica's compiler.h but these are needed to make cross-compile with Visual Studio possible. */
#define ESI_ALIGN(N)            __declspec(align(N))                           
#define ESI_ALIGN_2             ESI_ALIGN(2) 
#define ESI_ALIGN_4             ESI_ALIGN(4)  
#define ESI_NOINLINE            __declspec(noinline)
#define ESI_WEAK                //__attribute__ ((weak))
#define ESI_SECTION(name)       //__attribute__ ((section (name)))
#define ESI_EXCEPTION_HANDLER   //__attribute__((interrupt))
#define ESI_VECTOR_EXCEPTION_HANDLER   //__attribute__((interrupt("vector")))
/*#ifdef __nested_interrupts_enabled__
#define ESI_NESTED_INTERRUPT_HANDLER   __attribute__((interrupt))
#elif __interrupt_priorities__ > 0
#define ESI_NESTED_INTERRUPT_HANDLER   __attribute__((interrupt("nest")))
#endif
#ifdef __nested_interrupts_enabled__
#define ESI_NESTED_VECTOR_INTERRUPT_HANDLER   __attribute__((interrupt("vector")))
#elif __interrupt_priorities__ > 0
#define ESI_NESTED_VECTOR_INTERRUPT_HANDLER   __attribute__((interrupt("vector", "nest")))
#endif*/

#define __SIZE_TYPE__         4
//#define __PTRDIFF_TYPE__      4
//#define __WCHAR_TYPE__        2
//#define __WINT_TYPE__         
//#define __INTMAX_TYPE__       
//#define __UINTMAX_TYPE__      
//#define __SIG_ATOMIC_TYPE__   
#define __INT8_TYPE__         1
#define __INT16_TYPE__        2
#define __INT32_TYPE__        4
#define __INT64_TYPE__        8
#define __UINT8_TYPE__        1
#define __UINT16_TYPE__       2
#define __UINT32_TYPE__       4
#define __UINT64_TYPE__       8
#define __INT_LEAST8_TYPE__   1
#define __INT_LEAST16_TYPE__  2
#define __INT_LEAST32_TYPE__  4
#define __INT_LEAST64_TYPE__  8
#define __UINT_LEAST8_TYPE__  1
#define __UINT_LEAST16_TYPE__ 2
#define __UINT_LEAST32_TYPE__ 4
#define __UINT_LEAST64_TYPE__ 8
#define __INT_FAST8_TYPE__    1
#define __INT_FAST16_TYPE__   2
#define __INT_FAST32_TYPE__   4
#define __INT_FAST64_TYPE__   8
#define __UINT_FAST8_TYPE__   1
#define __UINT_FAST16_TYPE__  2
#define __UINT_FAST32_TYPE__  4
#define __UINT_FAST64_TYPE__  8
#define __INTPTR_TYPE__       4
//#define __UINTPTR_TYPE__      

#define __inline__ __inline
#endif //!defined(__GNUC__) && defined(WIN32)

#include <esirisc/compiler.h>
#include <esirisc/i2c.h>
#include <esirisc/multichannel_timer.h>
#include <esirisc/uart.h>
#include <esirisc/watchdog.h>


// Register abstraction macros
#if (REAL_HW == 1)
#define GEN6_REG_WRITE(structure, reg, val) structure = val
#define GEN6_REG_READ(structure, reg) structure

/* define 8 bit types */
typedef unsigned char           UINT8;
typedef signed char             SINT8;

/* define 16 bit types */
typedef unsigned short          UINT16;
typedef signed short            SINT16;

/* define 32 bit types */
typedef unsigned long           UINT32;
typedef signed long             SINT32;

#else
#include "..\Environment\Virtual\Platform\Includes\VirtualAfe_Gen6.h"
#include <basetsd.h>
#define GEN6_REG_WRITE(structure, reg, val) VirtualAfe_Gen6.write(NULL, (void*)(reg), val, sizeof(*(reg)))
#define GEN6_REG_READ(structure, reg)       VirtualAfe_Gen6.read(NULL, (void*)(reg), sizeof(*(reg)))

typedef volatile INT8 SINT8;
typedef volatile INT16 SINT16;
typedef volatile INT32 SINT32;
#endif

typedef volatile UINT8 VUINT8;
typedef volatile UINT16 VUINT16;
typedef volatile UINT32 VUINT32;

#define VectorNumber_Vtimer0        0
#define VectorNumber_Vtimer1        1
#define VectorNumber_Vuart0         2
#define VectorNumber_Vuart1		    3
#define VectorNumber_Vafe           4
#define VectorNumber_VdotProduct    5
#define VectorNumber_VdmaUart0      6
#define VectorNumber_VdmaUart1      7
#define VectorNumber_VdmaI2c        8
#define VectorNumber_Vgpio          9
#define VectorNumber_Vpwm0          10
#define VectorNumber_Vpwm1234       11
#define VectorNumber_Vi2cSlave      12
#define VectorNumber_Vshutdown      13
#define VectorNumber_Vps2c          14
#define VectorNumber_Vps2h          15
#define VectorNumber_Vi2cMaster     16


#define A_FLASH_DCT_BASE		((VUINT32 *)0x01F000)
#define     A_FLASH_DCT_LENGTH (0x200)
#define A_FLASH_RED_BASE		((VUINT32 *)0x01F200)
#define     A_FLASH_RED_LENGTH (0x200)
#define A_FLASH_LDT0_BASE		((VUINT32 *)0x01F400)
#define     A_FLASH_LDT0_LENGTH (0x200)
#define A_FLASH_LDT1_BASE		((VUINT32 *)0x01F600)
#define     A_FLASH_LDT1_LENGTH (0x200)
#define A_FLASH_VECT_SADD       ((VUINT32 *)0x01F800) // FLASH vector address start
#define     A_FLASH_INFO_LENGTH (0x800)
#define A_FLASH_MAIN_SADD       ((VUINT32 *)0x020000) // FLASH main address start
#define     A_FLASH_MAIN_LENGTH (0x20000)
#define A_SRAM_BASE             ((VUINT32 *)0x040000) // Local 12k SRAM
#define     A_SRAM_LENGTH (0x3000)
#define A_QRAM_BASE             ((VUINT32 *)0x043000) // Local 4k SRAM
#define     A_QRAM_LENGTH (0x1000)

#define A_INFOFLASH_SADD			((VUINT32 *)0x01F800)
#define A_INFOFLASH_INT_VECT_TABLE	((VUINT32 *)0x01F800)

#define A_DCT0_SECURITY_BITS		((VUINT32 *)0x01F400)
#define A_DCT0_OSC_LDO_TRIM			((VUINT32 *)0x01F404)
#define A_DCT0_WAFER_ID_TEST_DATE	((VUINT32 *)0x01F408)
#define A_DCT0_IC_REV_AND_PKG     	((VUINT32 *)0x01F40C)
#define A_DCT0_WAFER_LOT_AND_LOC   	((VUINT32 *)0x01F410)
#define A_DCT0_WAFER_ID			   	((VUINT32 *)0x01F418)
#define A_DCT0_MODULE_MFG_DATA	   	((VUINT32 *)0x01F41C)

// SRAM
#define A_SRAM_SADD             ((VUINT32 *)0x043000) // Local SRAM start
#define A_SRAM_EADD             ((VUINT32 *)0x043FFC) // Local SRAM end

// Peripherals
#define A_PERIPHERAL_START_ADDR (0x4B000) // General Timer
#define A_PERIPHERAL_END_ADDR   (0x5403F) // Data Flow Controller
#define A_PERIPHERAL_TOTAL_LENGTH (A_PERIPHERAL_END_ADDR - A_PERIPHERAL_START_ADDR + 1) // Gaps with invalid addresses exist.

// FLASH_CTRL
typedef struct GEN6_FlashController_t {
	ESI_ALIGN_4 volatile unsigned int protect;
	ESI_ALIGN_4 volatile unsigned int ptr;
	ESI_ALIGN_4 volatile unsigned int data;
	ESI_ALIGN_4 volatile unsigned int ctl;
	ESI_ALIGN_4 volatile unsigned int access;
	ESI_ALIGN_4 volatile unsigned int testMode0;
	ESI_ALIGN_4 volatile unsigned int treg;
	ESI_ALIGN_4 volatile unsigned int bist0;
	ESI_ALIGN_4 volatile unsigned int bist1;
} GEN6_FlashController_t;
extern GEN6_FlashController_t _Flash;
extern VUINT32 GEN6_FL_PROTECT; // 0x050000
extern VUINT32 GEN6_FL_PTR; // 0x050004
extern VUINT32 GEN6_FL_DATA; // 0x050008
extern VUINT32 GEN6_FL_CTL; // 0x05000C
extern VUINT32 GEN6_FL_ACC; // 0x050010
extern VUINT32 GEN6_FL_TREG; // 0x050018
extern VUINT32 GEN6_FL_BIST0; // 0x05001C
extern VUINT32 GEN6_FL_BIST1; // 0x050020

#define A_FL_PROTECT            ((VUINT32 *)0x050000) // FL PROTECT 
#define		A_FL_PROTECT__ENABLE_COOKIE	(0xD89B62C0)
#define		A_FL_PROTECT__MAIN_ARRAY	(1)
#define		A_FL_PROTECT__INFO_ARRAY	(2)
#define		A_FL_PROTECT__BOTH_ARRAY	(A_FL_PROTECT__MAIN_ARRAY | A_FL_PROTECT__INFO_ARRAY)
#define A_FL_PTR                ((VUINT32 *)0x050004) // FL Pointer 
#define		A_FL_PTR__CLEAR_BUFF		(0x80000000)
#define		A_FL_PTR__FL_PTR_SHIFT		(0)
#define		A_FL_PTR__FL_PTR_MASK		(0x0003FFFF)
#define A_FL_DATA               ((VUINT32 *)0x050008) // FL DATA 
#define A_FL_CTL                ((VUINT32 *)0x05000C) // FL control 
#define		A_FL_CTL__FL_ST_ACTIVE		(0x800)
#define		A_FL_CTL__DCT_OVRD			(0x400)
#define		A_FL_CTL__WR_BUFF_NOT_EMPTY	(0x200)
#define		A_FL_CTL__EXT_ACTIVE		(0x100)
#define		A_FL_CTL__AUTO_ON_DATA		(0x80)
#define		A_FL_CTL__SEC_ERR			(0x40)
#define		A_FL_CTL__WR_BUFF_FULL		(0x20)
#define		A_FL_CTL__AUTO_INC			(0x10)
#define		A_FL_CTL__FL_EWR_MASK		(0x0F)
#define		A_FL_CTL__PAGE_ERASE		(0x01)
#define		A_FL_CTL__SECTOR_ERASE		(0x02)
#define		A_FL_CTL__BLOCK_ERASE		(0x03)
#define		A_FL_CTL__WORD_WRITE		(0x04)
#define		A_FL_CTL__WORD_READ			(0x05)
#define		A_FL_CTL__ERASE_ALL			(0x07)
#define A_FL_ACC                ((VUINT32 *)0x050010) // FL Access 
#define 	A_FL_ACC__RD_WAIT			(0x00000001)
#define 	A_FL_ACC__RD_WAIT_OVR_EN	(0x000000010)
//#define A_FL_TMOD0              ((VUINT32 *)0x050014) // FL TestMode0 
#define A_FL_TREG               ((VUINT32 *)0x050018) // FL Test Register
#define A_FL_BIST0              ((VUINT32 *)0x05001C) // FL BIST0 
#define A_FL_BIST1              ((VUINT32 *)0x050020) // FL BIST1 

// SYS
typedef struct GEN6_SysController_t {
	ESI_ALIGN_4 volatile unsigned int OSC1;
	ESI_ALIGN_4 volatile unsigned int OSC2;
	ESI_ALIGN_4 volatile unsigned int CPUCLK;
	ESI_ALIGN_4 volatile unsigned int reserved1[1];
	ESI_ALIGN_4 volatile unsigned int GPIO_MUX0;
	ESI_ALIGN_4 volatile unsigned int GPIO_MUX1;
	ESI_ALIGN_4 volatile unsigned int GPIO_MUX2;
	ESI_ALIGN_4 volatile unsigned int SECURITY;
	ESI_ALIGN_4 volatile unsigned int SENSCLK;
	ESI_ALIGN_4 volatile unsigned int reserved2[3];
	ESI_ALIGN_4 volatile unsigned int AFECLK;
	ESI_ALIGN_4 volatile unsigned int reserved3[7];
	ESI_ALIGN_4 volatile unsigned int LDO;
	ESI_ALIGN_4 volatile unsigned int LIMIT;
	ESI_ALIGN_4 volatile unsigned int reserved4[2];
	ESI_ALIGN_4 volatile unsigned int FW_RST;
	ESI_ALIGN_4 volatile unsigned int RST_STAT;
	ESI_ALIGN_4 volatile unsigned int RST_CNTR;
	ESI_ALIGN_4 volatile unsigned int OSC_FINE_TRIM;
	ESI_ALIGN_4 volatile unsigned int OSC_TRIM1;
	ESI_ALIGN_4 volatile unsigned int OSC_TRIM2;
	ESI_ALIGN_4 volatile unsigned int reserved5[2];
	ESI_ALIGN_4 volatile unsigned int LDO_TRIM;
	ESI_ALIGN_4 volatile unsigned int reserved6[3];
	ESI_ALIGN_4 volatile unsigned int TEST_MODE;
	ESI_ALIGN_4 volatile unsigned int reserved7[3];
	ESI_ALIGN_4 volatile unsigned int RAM_BIST0;
	ESI_ALIGN_4 volatile unsigned int RAM_BIST1;
	ESI_ALIGN_4 volatile unsigned int RAM_BIST2;
	ESI_ALIGN_4 volatile unsigned int reserved8[1];
	ESI_ALIGN_4 volatile unsigned int OSC_ATRIM_CTRL;
	ESI_ALIGN_4 volatile unsigned int reserved9[1];
	ESI_ALIGN_4 volatile unsigned int OSC_ATRIM75_RSLT;
	ESI_ALIGN_4 volatile unsigned int OSC_ATRIM64_RSLT;
	ESI_ALIGN_4 volatile unsigned int reserved10[2];
	ESI_ALIGN_4 volatile unsigned int CLKS_DISABLE;
} GEN6_SysController_t;
extern GEN6_SysController_t _SysController;
extern VUINT32 GEN6_SYS_OSC1; // 0x050800
extern VUINT32 GEN6_SYS_OSC2; // 0x050804
extern VUINT32 GEN6_SYS_CPUCLK; // 0x050808
extern VUINT32 GEN6_SYS_GPIO_MUX0; // 0x050810
extern VUINT32 GEN6_SYS_GPIO_MUX1; // 0x050814
extern VUINT32 GEN6_SYS_GPIO_MUX2; // 0x050818
extern VUINT32 GEN6_SYS_SECURITY; // 0x05081C
extern VUINT32 GEN6_SYS_SENSCLK; // 0x050820
extern VUINT32 GEN6_SYS_AFECLK; // 0x050830
extern VUINT32 GEN6_SYS_LDO; // 0x050850
extern VUINT32 GEN6_SYS_LIMIT; // 0x050854
extern VUINT32 GEN6_SYS_FW_RST; // 0x050860
extern VUINT32 GEN6_SYS_RST_STAT; // 0x050864
extern VUINT32 GEN6_SYS_RST_CNTR; // 0x050868
extern VUINT32 GEN6_SYS_OSC_FINE_TRIM; // 0x05086C
extern VUINT32 GEN6_SYS_OSC_TRIM1; // 0x050870
extern VUINT32 GEN6_SYS_OSC_TRIM2; // 0x050874
extern VUINT32 GEN6_SYS_LDO_TRIM; // 0x050880
extern VUINT32 GEN6_SYS_TEST_MODE; // 0x050890
extern VUINT32 GEN6_SYS_RAM_BIST0; // 0x0508A0
extern VUINT32 GEN6_SYS_RAM_BIST1; // 0x0508A4
extern VUINT32 GEN6_SYS_RAM_BIST2; // 0x0508A8
extern VUINT32 GEN6_SYS_OSC_ATRIM_CTRL; // 0x0508B0
extern VUINT32 GEN6_SYS_OSC_ATRIM75_RSLT; // 0x0508B8
extern VUINT32 GEN6_SYS_OSC_ATRIM64_RSLT; // 0x0508BC
extern VUINT32 GEN6_SYS_CLKS_DISABLE; // 0x0508C8

#define A_SYS_OSC1              ((VUINT32 *)0x050800) // SYS OSC1 
#define 	A_SYS_OSC1__OSC75M_AUTO_DIS_B	(0x00000004)
#define 	A_SYS_OSC1__OSC75M_STATE	(0x00000002)
#define 	A_SYS_OSC1__OSC75M_DISABLE	(0x00000001)
#define A_SYS_OSC2              ((VUINT32 *)0x050804) // SYS OSC2 
#define A_SYS_CPUCLK            ((VUINT32 *)0x050808) // SYS CPUCLK 
#define 	A_SYS_CPUCLK__CPUCLK_CFG_MASK (0x0000000F)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_37_5_MHz (0x00000002)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_25_MHz (0x00000003)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_18_75_MHz (0x00000004)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_15_MHz (0x00000005)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_12_5_MHz (0x00000006)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_10_7_MHz (0x00000007)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_9_3_MHz (0x00000008)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_8_3_MHz (0x00000009)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_7_5_MHz (0x0000000A)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_6_8_MHz (0x0000000B)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_6_25_MHz (0x0000000C)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_5_7_MHz (0x0000000D)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_5_3_MHz (0x0000000E)
#define 	A_SYS_CPUCLK__CPUCLK_CFG_5_MHz (0x0000000F)

#define		A_SYS_CPUCLK__CPUCLK_SEL_75MHzOSC (0x00000000)
#define		A_SYS_CPUCLK__CPUCLK_SEL_64KHzOSC (0x00000010)
#define		A_SYS_CPUCLK__CPUCLK_SEL_EXT (0x00000030)
#define		A_SYS_CPUCLK__CPUCLK_SEL_MASK (0x00000030)

#define		A_SYS_CPUCLK__CPUCLK_SEL_ST_75MHzOSC (0x00000000)
#define		A_SYS_CPUCLK__CPUCLK_SEL_ST_64KHzOSC (0x00000040)
#define		A_SYS_CPUCLK__CPUCLK_SEL_ST_EXT (0x000000C0)
#define		A_SYS_CPUCLK__CPUCLK_SEL_ST_MASK (0x000000C0)

#define		A_SYS_CPUCLK__CPUCLK_AUTO_SW (0x00000100)
#define A_SYS_GPIO_MUX0         ((VUINT32 *)0x050810) // SYS muxing of gpio alternate function assignments
#define     A_SYS_GPIO_MUX0__SEL_MASK 0xF
#define     A_SYS_GPIO_MUX0__PWM0_SEL_SHIFT 0
#define     A_SYS_GPIO_MUX0__PWM1_SEL_SHIFT 4
#define     A_SYS_GPIO_MUX0__PWM2_SEL_SHIFT 8
#define     A_SYS_GPIO_MUX0__PWM3_SEL_SHIFT 12
#define     A_SYS_GPIO_MUX0__PWM4_SEL_SHIFT 16
#define A_SYS_GPIO_MUX1         ((VUINT32 *)0x050814) // SYS muxing of gpio alternate function assignments
#define     A_SYS_GPIO_MUX1__SEL_MASK 0xF
#define     A_SYS_GPIO_MUX1__UART0Tx_SEL_SHIFT 0
#define     A_SYS_GPIO_MUX1__UART0Rx_SEL_SHIFT 4
#define     A_SYS_GPIO_MUX1__UART1Tx_SEL_SHIFT 8
#define     A_SYS_GPIO_MUX1__UART1Rx_SEL_SHIFT 12
#define     A_SYS_GPIO_MUX1__I2Cs_SCL_SEL_SHIFT 16
#define     A_SYS_GPIO_MUX1__I2Cs_SDA_SEL_SHIFT 20
#define     A_SYS_GPIO_MUX1__I2Cm_SCL_SEL_SHIFT 24
#define     A_SYS_GPIO_MUX1__I2Cm_SDA_SEL_SHIFT 28
#define A_SYS_GPIO_MUX2         ((VUINT32 *)0x050818) // SYS muxing of gpio alternate PS2 function assignments
#define     A_SYS_GPIO_MUX2__SEL_MASK 0xF
#define     A_SYS_GPIO_MUX2__PS2C_CLK_SEL_SHIFT 0
#define     A_SYS_GPIO_MUX2__PS2C_DAT_SEL_SHIFT 4
#define     A_SYS_GPIO_MUX2__PS2H_CLK_SEL_SHIFT 8
#define     A_SYS_GPIO_MUX2__PS2H_DAT_SEL_SHIFT 12
#define     A_SYS_GPIO_MUX2__SYNC_SEL_SHIFT 16
#define     A_SYS_GPIO_MUX2__EXT_CLK_EN (1 << 20)
#define A_SYS_SECURITY          ((VUINT32 *)0x05081C) // SYS security 
#define     A_SYS_PROT_CODE               (0x7F7E0000)
#define		A_SYS_SECURITY_JTAG_ELECTRODE_PINS (1u << 12)
#define		A_SYS_SECURITY_JTAG_GPIO_PINS (0)
#define     A_SYS_SECURITY_RESET_DIS_MASK (0x00000800)
#define     A_SYS_SECURITY_JTAG_DIS_SHIFT (10)
#define     A_SYS_SECURITY_JTAG_DIS_MASK (0x00000400)
#define		A_SYS_SECURITY_FLASH_TOP_PROTECT (0x00000100)
#define		A_SYS_SECURITY_FLASH_MAIN_PROTECT_MASK (0x000000FE)
#define		A_SYS_SECURITY_FLASH_MAIN_PROTECT_SHIFT (1u)
#define		A_SYS_SECURITY_FLASH_INFO_PROTECT (0x00000001)
#define A_SYS_SENSCLK           ((VUINT32 *)0x050820) // SYS SENSCLK 
#define A_SYS_AFECLK            ((VUINT32 *)0x050830) // SYS AFECLK 
#define A_SYS_LDO               ((VUINT32 *)0x050850) // SYS LDO 
#define     A_SYS_LDO__RESERVED_MASK    (0x11E00000)
#define     A_SYS_LDO__POR_IO_EN        (0x80000000)
#define     A_SYS_LDO__DFT_POR_OUT_EN   (0x40000000)
#define     A_SYS_LDO__AVREF_EN         (0x20000000)
#define     A_SYS_LDO__POR_IO_B         (0x00008000)
#define     A_SYS_LDO__RST33_B          (0x00004000)
#define     A_SYS_LDO__SHTD_REQ_IRQ_EN  (0x00002000)
#define     A_SYS_LDO__SHTD_REQ_IRQ     (0x00001000)
#define     A_SYS_LDO__POR15_B          (0x00000800)
#define     A_SYS_LDO__PORA_EN          (0x00000400)
#define     A_SYS_LDO__LDO15_EN         (0x00000200)
#define     A_SYS_LDO__BG_POR15_EN      (0x00000100)
#define     A_SYS_LDO__TMON_EN          (0x00000080)
#define     A_SYS_LDO__LDOA_REF_SEL     (0x00000040)
#define     A_SYS_LDO__RST33_EN         (0x00000020)
#define     A_SYS_LDO__POR15_MASK_EN    (0x00000010)
#define     A_SYS_LDO__SHTD_REQ         (0x00000008)
#define     A_SYS_LDO__PORA_B           (0x00000004)
#define     A_SYS_LDO__ADC_REF_EN_G     (0x00000002)
#define     A_SYS_LDO__LDOA_EN          (0x00000001)
#define A_SYS_LIMIT             ((VUINT32 *)0x050854) // SYS LIMIT 
#define A_SYS_FW_RST            ((VUINT32 *)0x050860) // SYS FW_RST 
#define		A_SYS_FW_RST__FW_RST_COOKIE	(0x3BC4)
#define A_SYS_RST_STAT          ((VUINT32 *)0x050864) // SYS RST_STAT 
#define 	A_SYS_RST_STAT__SEC_RAM_RST	(0x00000040)
#define 	A_SYS_RST_STAT__DBG_RST		(0x00000010)
#define 	A_SYS_RST_STAT__WDT_RST		(0x00000008)
#define 	A_SYS_RST_STAT__SW_RST		(0x00000004)
#define 	A_SYS_RST_STAT__PAD_RST		(0x00000002)
#define 	A_SYS_RST_STAT__PO_RST		(0x00000001)
#define A_SYS_RST_CNTR          ((VUINT32 *)0x050868) // SYS reset counter 
#define A_SYS_OSC_FINE_TRIM     ((VUINT32 *)0x05086C) // SYS osc75m fine trim (SSCG & ss_ratio)
#define A_SYS_OSC_TRIM1         ((VUINT32 *)0x050870) // SYS OSC_TRIM1 
#define A_SYS_OSC_TRIM2         ((VUINT32 *)0x050874) // SYS OSC_TRIM2 
#define A_SYS_LDO_TRIM          ((VUINT32 *)0x050880) // SYS LDO_TRIM 
#define A_SYS_TEST_MODE         ((VUINT32 *)0x050890) // SYS TEST_MODE 
#define A_SYS_RAM_BIST0         ((VUINT32 *)0x0508A0) // SYS RAM_BIST0
#define A_SYS_RAM_BIST1         ((VUINT32 *)0x0508A4) // SYS RAM_BIST1 
#define A_SYS_RAM_BIST2         ((VUINT32 *)0x0508A8) // SYS RAM_BIST2 
#define A_SYS_OSC_ATRIM_CTRL    ((VUINT32 *)0x0508B0) // SYS Oscillator Auto Trimming Control 
#define A_SYS_OSC_ATRIM75_RSLT  ((VUINT32 *)0x0508B8) // SYS Oscillator Auto Trimming (75MHz) Result 
#define A_SYS_OSC_ATRIM64_RSLT  ((VUINT32 *)0x0508BC) // SYS Oscillator Auto Trimming (64kHz) Result 
#define A_SYS_CLKS_DISABLE      ((VUINT32 *)0x0508C8) // SYS disables various clock domains
#define   A_SYS_CLKS_DISABLE__DFC        (0x01)
#define   A_SYS_CLKS_DISABLE__AFE_CTRL   (0x02)
#define   A_SYS_CLKS_DISABLE__DOT_PROD   (0x04)
#define   A_SYS_CLKS_DISABLE__PS2        (0x08)
#define   A_SYS_CLKS_DISABLE__I2C        (0x10)
#define   A_SYS_CLKS_DISABLE__GPIO       (0x20)
#define   A_SYS_CLKS_DISABLE__PWM        (0x40)
#define   A_SYS_CLKS_DISABLE__FLASH_CTRL (0x80)

// AFE
typedef struct GEN6_AfeController_t {
	ESI_ALIGN_4 volatile unsigned int DEC_FILT_CFG;
	ESI_ALIGN_4 volatile unsigned int FILT_ACC_START;
	ESI_ALIGN_4 volatile unsigned int ADC_MEAS_CONFIG;
	ESI_ALIGN_4 volatile unsigned int LFSR_SEED;
	ESI_ALIGN_4 volatile unsigned int LFSR_MASK;
	ESI_ALIGN_4 volatile unsigned int WF_START;
	ESI_ALIGN_4 volatile unsigned int WF_CONFIG;
	ESI_ALIGN_4 volatile unsigned int DESC_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int ELEC_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int PAT_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int OS_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int OS2_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int MISC_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int RSLT_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int RSLT2_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int ADC_CONTROL;
	ESI_ALIGN_4 volatile signed short ADC_RESULT[16];
	ESI_ALIGN_4 volatile unsigned int IDX_STATUS;
	ESI_ALIGN_4 volatile unsigned int reserved1[7];
	ESI_ALIGN_4 volatile unsigned int E_SEL_SHIFT[6];
	ESI_ALIGN_4 volatile unsigned int CFG_SHIFT[2];
	ESI_ALIGN_4 volatile unsigned int reserved2[87];
	ESI_ALIGN_4 volatile unsigned int RF_ADDR;
	ESI_ALIGN_4 volatile unsigned int RF_DATA_BASE;
} GEN6_AfeController_t;
extern GEN6_AfeController_t _AFE;
extern VUINT32 GEN6_AFE_DEC_FILT_CFG; // 0x051000
extern VUINT32 GEN6_AFE_FILT_ACC_START; // 0x051004
extern VUINT32 GEN6_AFE_ADC_MEAS_CONFIG; // 0x051008
extern VUINT32 GEN6_AFE_LFSR_SEED; // 0x05100C
extern VUINT32 GEN6_AFE_LFSR_MASK; // 0x051010
extern VUINT32 GEN6_AFE_WF_START; // 0x051014
extern VUINT32 GEN6_AFE_WF_CONFIG; // 0x051018
extern VUINT32 GEN6_AFE_DESC_BASE_ADDR; // 0x05101C
extern VUINT32 GEN6_AFE_ELEC_BASE_ADDR; // 0x051020
extern VUINT32 GEN6_AFE_PAT_BASE_ADDR; // 0x051024
extern VUINT32 GEN6_AFE_OS_BASE_ADDR; // 0x051028
extern VUINT32 GEN6_AFE_OS2_BASE_ADDR; // 0x05102C
extern VUINT32 GEN6_AFE_MISC_BASE_ADDR; // 0x051030
extern VUINT32 GEN6_AFE_RSLT_BASE_ADDR; // 0x051034
extern VUINT32 GEN6_AFE_RSLT2_BASE_ADDR; // 0x051038
extern VUINT32 GEN6_AFE_ADC_CONTROL; // 0x05103C
extern VUINT32 GEN6_AFE_ADC_RESULT0; // 0x051040
extern VUINT32 GEN6_AFE_ADC_RESULT1; // 0x051044
extern VUINT32 GEN6_AFE_ADC_RESULT2; // 0x051048
extern VUINT32 GEN6_AFE_ADC_RESULT3; // 0x05104C
extern VUINT32 GEN6_AFE_ADC_RESULT4; // 0x051050
extern VUINT32 GEN6_AFE_ADC_RESULT5; // 0x051054
extern VUINT32 GEN6_AFE_ADC_RESULT6; // 0x051058
extern VUINT32 GEN6_AFE_ADC_RESULT7; // 0x05105C
extern VUINT32 GEN6_AFE_IDX_STATUS; // 0x051060
extern VUINT32 GEN6_AFE_E_SEL_SHIFT0; // 0x051080
extern VUINT32 GEN6_AFE_E_SEL_SHIFT1; // 0x051084
extern VUINT32 GEN6_AFE_E_SEL_SHIFT2; // 0x051088
extern VUINT32 GEN6_AFE_E_SEL_SHIFT3; // 0x05108C
extern VUINT32 GEN6_AFE_E_SEL_SHIFT4; // 0x051090
extern VUINT32 GEN6_AFE_E_SEL_SHIFT5; // 0x051094
extern VUINT32 GEN6_AFE_CFG_SHIFT; // 0x051098
extern VUINT32 GEN6_AFE_CFG_SHIFT2; // 0x05109C
extern VUINT32 GEN6_AFE_RF_ADDR; // 0x0511FC
extern VUINT32 GEN6_AFE_RF_DATA_BASE; // 0x051200

#define A_AFE_DEC_FILT_CFG      ((VUINT32 *)0x051000) // AFE DEC_FILT_CFG 
#define A_AFE_FILT_ACC_START    ((VUINT32 *)0x051004) // AFE FILT_ACC_START 
#define A_AFE_ADC_MEAS_CONFIG   ((VUINT32 *)0x051008) // AFE ADC_MEAS_CONFIG 
#define A_AFE_LFSR_SEED         ((VUINT32 *)0x05100C) // AFE LFSR_SEED 
#define A_AFE_LFSR_MASK         ((VUINT32 *)0x051010) // AFE LFSR_MASK 
#define A_AFE_WF_START          ((VUINT32 *)0x051014) // AFE WF_START 
#define     A_AFE_WF_START__WFSA0_MASK  (0x000000FF)
#define     A_AFE_WF_START__WFSA0_SHIFT (0x0)
#define A_AFE_WF_CONFIG         ((VUINT32 *)0x051018) // AFE WF_CONFIG 
#define     A_AFE_WF_CONFIG__FEEM_MASK  (0x00030000)
#define     A_AFE_WF_CONFIG__FEEM_SHIFT (16)
#define     A_AFE_WF_CONFIG__FEEC_MASK  (0x001C0000)
#define     A_AFE_WF_CONFIG__FEEC_SHIFT (18)
#define A_AFE_DESC_BASE_ADDR    ((VUINT32 *)0x05101C) // AFE DESC_BASE_ADDR 
#define A_AFE_ELEC_BASE_ADDR    ((VUINT32 *)0x051020) // AFE ELEC_BASE_ADDR 
#define A_AFE_PAT_BASE_ADDR     ((VUINT32 *)0x051024) // AFE PAT_BASE_ADDR 
#define A_AFE_OS_BASE_ADDR      ((VUINT32 *)0x051028) // AFE OS_BASE_ADDR 
#define A_AFE_OS2_BASE_ADDR     ((VUINT32 *)0x05102C) // AFE OS2_BASE_ADDR 
#define A_AFE_MISC_BASE_ADDR    ((VUINT32 *)0x051030) // AFE MISC_BASE_ADDR 
#define A_AFE_RSLT_BASE_ADDR    ((VUINT32 *)0x051034) // AFE RSLT_BASE_ADDR 
#define     A_AFE_RSLT_BASE_ADDR__ADDR_MASK (0x00FFFFFF)
#define     A_AFE_RSLT_BASE_ADDR__MATRIX_SIZE_MASK (0x07000000)
#define     A_AFE_RSLT_BASE_ADDR__MATRIX_SIZE_SHIFT (24)
#define A_AFE_RSLT2_BASE_ADDR   ((VUINT32 *)0x051038) // AFE RSLT2_BASE_ADDR 
#define     A_AFE_RSLT2_BASE_ADDR__ADDR_MASK (0x00FFFFFF)
#define     A_AFE_RSLT2_BASE_ADDR__LEN_MASK (0x1F000000)
#define     A_AFE_RSLT2_BASE_ADDR__LEN_SHIFT (24)
#define A_AFE_ADC_CONTROL       ((VUINT32 *)0x05103C) // AFE ADC_CONTROL 
#define     A_AFE_ADC_CONTROL__RESERVED_MASK     (0xFFF0F0C4)
#define     A_AFE_ADC_CONTROL__AFE_CLK__MASK     (0x000C0000)
#define     A_AFE_ADC_CONTROL__AFE_CLK__DISABLED (0)
#define     A_AFE_ADC_CONTROL__AFE_CLK__INTERNAL (0x00040000)
#define     A_AFE_ADC_CONTROL__AFE_CLK__EXTERNAL (0x00080000)
#define     A_AFE_ADC_CONTROL__AFE_CLK__IPS      (0x000C0000)
#define     A_AFE_ADC_CONTROL__SYNC_MASTER       (0x00020000)
#define     A_AFE_ADC_CONTROL__SYNC_SLAVE        (0)
#define     A_AFE_ADC_CONTROL__SYNC_EN           (0x00010000)
#define     A_AFE_ADC_CONTROL__RSLT_RDY          (0x00000800)
#define     A_AFE_ADC_CONTROL__WAV_GEN_BUSY      (0x00000400)
#define     A_AFE_ADC_CONTROL__SHIFT_BUSY        (0x00000200)
#define     A_AFE_ADC_CONTROL__PAT_GEN_BUSY      (0x00000100)
#define     A_AFE_ADC_CONTROL__MEAS_END_INT      (0x00000020)
#define     A_AFE_ADC_CONTROL__INT_EN            (0x00000010)
#define     A_AFE_ADC_CONTROL__AUTO_STORE        (0x00000008)
#define     A_AFE_ADC_CONTROL__MEAS_PAUSED_CONT  (0x00000002)
#define     A_AFE_ADC_CONTROL__MEAS_STRT_STP     (0x00000001)
#define A_AFE_ADC_RESULT0       ((VUINT32 *)0x051040) // AFE ADC_RESULT0 
#define A_AFE_ADC_RESULT1       ((VUINT32 *)0x051044) // AFE ADC_RESULT1 
#define A_AFE_ADC_RESULT2       ((VUINT32 *)0x051048) // AFE ADC_RESULT2 
#define A_AFE_ADC_RESULT3       ((VUINT32 *)0x05104C) // AFE ADC_RESULT3 
#define A_AFE_ADC_RESULT4       ((VUINT32 *)0x051050) // AFE ADC_RESULT4 
#define A_AFE_ADC_RESULT5       ((VUINT32 *)0x051054) // AFE ADC_RESULT5 
#define A_AFE_ADC_RESULT6       ((VUINT32 *)0x051058) // AFE ADC_RESULT6 
#define A_AFE_ADC_RESULT7       ((VUINT32 *)0x05105C) // AFE ADC_RESULT7 
#define A_AFE_IDX_STATUS        ((VUINT32 *)0x051060) // AFE IDX STATUS
#define A_AFE_E_SEL_SHIFT0      ((VUINT32 *)0x051080) // AFE E_SEL_SHIFT0
#define A_AFE_E_SEL_SHIFT1      ((VUINT32 *)0x051084) // AFE E_SEL_SHIFT1
#define A_AFE_E_SEL_SHIFT2      ((VUINT32 *)0x051088) // AFE E_SEL_SHIFT2
#define A_AFE_E_SEL_SHIFT3      ((VUINT32 *)0x05108C) // AFE E_SEL_SHIFT3
#define A_AFE_E_SEL_SHIFT4      ((VUINT32 *)0x051090) // AFE E_SEL_SHIFT4
#define A_AFE_E_SEL_SHIFT5      ((VUINT32 *)0x051094) // AFE E_SEL_SHIFT5
#define A_AFE_CFG_SHIFT         ((VUINT32 *)0x051098) // AFE CFG_SHIFT
#define     A_AFE_CFG_SHIFT__MANUAL_LOAD     (0x80000000)
#define     A_AFE_CFG_SHIFT__MANUAL_SHIFT    (0x40000000)
#define     A_AFE_CFG_SHIFT__CAPTURE_SHIFT   (0x20000000)
#define A_AFE_CFG_SHIFT2        ((VUINT32 *)0x05109C) // AFE CFG_SHIFT2
#define A_AFE_RF_ADDR           ((VUINT32 *)0x0511FC) // AFE RF ADDR
#define A_AFE_RF_WADDR			A_AFE_RF_ADDR // Backward compatible with 1p1
#define A_AFE_RF_DATA_BASE      ((VUINT32 *)0x051200) // AFE RF DATA BASE 
#define A_AFE_RF_WDATA			A_AFE_RF_DATA_BASE // Backward compatible with 1p1
#define     A_AFE_RF__FILTER_START_ADDR (0)

// Dot Product
typedef struct GEN6_DotProduct_t {
	ESI_ALIGN_4 volatile unsigned int COMP_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int OMTRX_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int RSLT_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int DMUX_BASE_ADDR;
	ESI_ALIGN_4 volatile unsigned int CONFIG;
	ESI_ALIGN_4 volatile unsigned int STATUS;
	ESI_ALIGN_4 volatile unsigned int MAX_PRE_DMUX;
	ESI_ALIGN_4 volatile unsigned int MIN_PRE_DMUX;
	ESI_ALIGN_4 volatile unsigned int MAX_POST_DMUX;
	ESI_ALIGN_4 volatile unsigned int MIN_POST_DMUX;
} GEN6_DotProduct_t;
extern GEN6_DotProduct_t _DotProduct;
extern VUINT32 GEN6_DP_COMP_BASE_ADDR; // 0x051800
extern VUINT32 GEN6_DP_OMTRX_BASE_ADDR; // 0x051804
extern VUINT32 GEN6_DP_RSLT_BASE_ADDR; // 0x051808
extern VUINT32 GEN6_DP_DMUX_BASE_ADDR; // 0x05180C
extern VUINT32 GEN6_DP_CONFIG; // 0x051810
extern VUINT32 GEN6_DP_STATUS; // 0x051814
extern VUINT32 GEN6_DP_MAX_PRE_DMUX; // 0x051820
extern VUINT32 GEN6_DP_MIN_PRE_DMUX; // 0x051824
extern VUINT32 GEN6_DP_MAX_POST_DMUX; // 0x051828
extern VUINT32 GEN6_DP_MIN_POST_DMUX; // 0x05182C

#define A_DP_COMP_BASE_ADDR     ((VUINT32 *)0x051800) // Dot Product Comp Base Address 
#define A_DP_OMTRX_BASE_ADDR    ((VUINT32 *)0x051804) // Dot Product Orthogonal Matrix Base Address 
#define A_DP_RSLT_BASE_ADDR     ((VUINT32 *)0x051808) // Dot Product Result Base Address 
#define     A_DP_RSLT_BASE_ADDR__NUM_ADC_MASK   (0x1F000000)
#define     A_DP_RSLT_BASE_ADDR__NUM_ADC_SHIFT  (24)
#define     A_DP_RSLT_BASE_ADDR__RSLT_ADDR_MASK (0x00FFFFFF)
#define A_DP_DMUX_BASE_ADDR     ((VUINT32 *)0x05180C) // Dot Product De-Multiplexed Base Address 
#define A_DP_CONFIG             ((VUINT32 *)0x051810) // Dot Product Config 
#define     A_DP_CONFIG__RESUME_SEL             (0x80000000)
#define     A_DP_CONFIG__LOCK_RELEASE_EN        (0x40000000)
#define     A_DP_CONFIG__LOCK_RELEASE_NUM_MASK  (0x1F000000)
#define     A_DP_CONFIG__LOCK_RELEASE_NUM_SHIFT (24)
#define     A_DP_CONFIG__DMUX_SHIFT_DOWN_MASK   (0x00F00000)
#define     A_DP_CONFIG__DMUX_SHIFT_DOWN_SHIFT  (20)
#define     A_DP_CONFIG__COMP_SHIFT_UP_MASK     (0x000F0000)
#define     A_DP_CONFIG__COMP_SHIFT_UP_SHIFT    (16)
#define     A_DP_CONFIG__RUNNING                (0x00008000)
#define     A_DP_CONFIG__INT_STAT               (0x00004000)
#define     A_DP_CONFIG__START_SEL              (0x00002000)
#define     A_DP_CONFIG__NUM_BEFORE_DMUX_MASK   (0x00001F00)
#define     A_DP_CONFIG__NUM_BEFORE_DMUX_SHIFT  (8)
#define     A_DP_CONFIG__O_MATRIX_SIZE_MASK     (0x00000070)
#define     A_DP_CONFIG__O_MATRIX_SIZE_SHIFT    (4)
#define     A_DP_CONFIG__USE_COMP               (0x00000008)
#define     A_DP_CONFIG__INT_EN                 (0x00000004)
#define     A_DP_CONFIG__DOT_PROD_EN            (0x00000002)
#define     A_DP_CONFIG__START                  (0x00000001)
#define A_DP_STATUS             ((VUINT32 *)0x051814) // Dot Product Status 
#define A_DP_MAX_PRE_DMUX       ((VUINT32 *)0x051820) // Dot Product Max Pre DMux 
#define A_DP_MIN_PRE_DMUX       ((VUINT32 *)0x051824) // Dot Product Min Pre DMux 
#define A_DP_MAX_POST_DMUX      ((VUINT32 *)0x051828) // Dot Product Max Post DMux 
#define A_DP_MIN_POST_DMUX      ((VUINT32 *)0x05182C) // Dot Product Min Post DMux 

// GPIO
typedef struct GEN6_GPIO_t {
	ESI_ALIGN_4 volatile unsigned int DATA_OUT;
	ESI_ALIGN_4 volatile unsigned int DATA_IN;
	ESI_ALIGN_4 volatile unsigned int IE;
	ESI_ALIGN_4 volatile unsigned int OE;
	ESI_ALIGN_4 volatile unsigned int OD;
	ESI_ALIGN_4 volatile unsigned int PULL_EN;
	ESI_ALIGN_4 volatile unsigned int PULL_POL;
	ESI_ALIGN_4 volatile unsigned int DIO_DS0;
	ESI_ALIGN_4 volatile unsigned int DIO_DS1;
	ESI_ALIGN_4 volatile unsigned int ALT_FUNCT;
	ESI_ALIGN_4 volatile unsigned int reserved[2];
	ESI_ALIGN_4 volatile unsigned int INT_EN;
	ESI_ALIGN_4 volatile unsigned int INT_MASK;
	ESI_ALIGN_4 volatile unsigned int INT_TYPE;
	ESI_ALIGN_4 volatile unsigned int INT_BOTH_EDGE;
	ESI_ALIGN_4 volatile unsigned int INT_POL;
	ESI_ALIGN_4 volatile unsigned int INT_MSK_FLGS;
	ESI_ALIGN_4 volatile unsigned int INT_RAW_FLGS;
	ESI_ALIGN_4 volatile unsigned int SYNC_EN;
} GEN6_GPIO_t;
extern GEN6_GPIO_t _GPIO;
extern VUINT32 GEN6_GPIO_DATA_OUT; // 0x052000
extern VUINT32 GEN6_GPIO_DATA_IN; // 0x052004
extern VUINT32 GEN6_GPIO_IE; // 0x052008
extern VUINT32 GEN6_GPIO_OE; // 0x05200C
extern VUINT32 GEN6_GPIO_OD; // 0x052010
extern VUINT32 GEN6_GPIO_PULL_EN; // 0x052014
extern VUINT32 GEN6_GPIO_PULL_POL; // 0x052018
extern VUINT32 GEN6_GPIO_DIO_DS0; // 0x05201C
extern VUINT32 GEN6_GPIO_DIO_DS1; // 0x052020
extern VUINT32 GEN6_GPIO_ALT_FUNCT; // 0x052024
extern VUINT32 GEN6_GPIO_INT_EN; // 0x052030
extern VUINT32 GEN6_GPIO_INT_MASK; // 0x052034
extern VUINT32 GEN6_GPIO_INT_TYPE; // 0x052038
extern VUINT32 GEN6_GPIO_INT_BOTH_EDGE; // 0x05203C
extern VUINT32 GEN6_GPIO_INT_POL; // 0x052040
extern VUINT32 GEN6_GPIO_INT_MSK_FLGS; // 0x052044
extern VUINT32 GEN6_GPIO_INT_RAW_FLGS; // 0x052048
extern VUINT32 GEN6_GPIO_SYNC_EN; // 0x05204C

#define A_GPIO_TDO_PIN          (10)
#define A_GPIO_RSTB_PIN         (11)

#define A_GPIO_DATA_OUT         ((VUINT32 *)0x052000) // GPIO Port output data 
#define     A_GPIO_DATA_IN__MAX_OUTPUT_COUNT (12)
#define A_GPIO_DATA_IN          ((VUINT32 *)0x052004) // GPIO Port input data 
#define     A_GPIO_DATA_IN__MAX_INPUT_COUNT (18)
#define A_GPIO_IE               ((VUINT32 *)0x052008) // GPIO Input enable 
#define A_GPIO_OE               ((VUINT32 *)0x05200C) // GPIO output enable 
#define A_GPIO_OD               ((VUINT32 *)0x052010) // GPIO open drain enable 
#define A_GPIO_PULL_EN          ((VUINT32 *)0x052014) // GPIO pull up/down enable 
#define A_GPIO_PULL_POL         ((VUINT32 *)0x052018) // GPIO pull up/down select 
#define A_GPIO_DIO_DS0          ((VUINT32 *)0x05201C) // GPIO Digital IO Drive Strength 
#define A_GPIO_DIO_DS1          ((VUINT32 *)0x052020) // GPIO Digital IO Drive Strength 
#define A_GPIO_ALT_FUNCT        ((VUINT32 *)0x052024) // GPIO alternate function enable 
#define   A_GPIO_ALT_FUNCT__ELECT_MASK (0x0003F000)
#define A_GPIO_INT_EN           ((VUINT32 *)0x052030) // GPIO interrupt enable 
#define A_GPIO_INT_MASK         ((VUINT32 *)0x052034) // GPIO interrupt mask 
#define A_GPIO_INT_TYPE         ((VUINT32 *)0x052038) // GPIO interrupt type 
#define A_GPIO_INT_BOTH_EDGE    ((VUINT32 *)0x05203C) // GPIO interrupt both edges
#define A_GPIO_INT_POL          ((VUINT32 *)0x052040) // GPIO interrupt polarity 
#define A_GPIO_INT_MSK_FLGS     ((VUINT32 *)0x052044) // GPIO interrupt status 
#define A_GPIO_INT_RAW_FLGS     ((VUINT32 *)0x052048) // GPIO interrupt raw status 
#define A_GPIO_SYNC_EN          ((VUINT32 *)0x05204C) // GPIO sync 

// I2C
typedef struct GEN6_I2cSlave_t {
	ESI_ALIGN_4 volatile unsigned int CTL;
	ESI_ALIGN_4 volatile unsigned int SLV_ADDR;
	ESI_ALIGN_4 volatile unsigned int RXD;
	ESI_ALIGN_4 volatile unsigned int TXD;
	ESI_ALIGN_4 volatile unsigned int FLAG;
	ESI_ALIGN_4 volatile unsigned int IRQ_MASK;
	ESI_ALIGN_4 volatile unsigned int FLAG_CLR;
	ESI_ALIGN_4 volatile unsigned int MODE;
	ESI_ALIGN_4 volatile unsigned int ALT_ADDR;
	ESI_ALIGN_4 volatile unsigned int IRQ_QUEUE;
} GEN6_I2cSlave_t;
extern GEN6_I2cSlave_t _I2cSlave;
extern VUINT32 GEN6_I2C_CTL; // 0x052800
extern VUINT32 GEN6_I2C_SLV_ADDR; // 0x052804
extern VUINT32 GEN6_I2C_RXD; // 0x052808
extern VUINT32 GEN6_I2C_TXD; // 0x05280C
extern VUINT32 GEN6_I2C_FLAG; // 0x052810
extern VUINT32 GEN6_I2C_IRQ_MASK; // 0x052814
extern VUINT32 GEN6_I2C_FLAG_CLR; // 0x052818
extern VUINT32 GEN6_I2C_MODE; // 0x05281C
extern VUINT32 GEN6_I2C_ALT_ADDR; // 0x052820
extern VUINT32 GEN6_I2C_IRQ_QUEUE; // 0x052824

#define A_I2C_CTL               ((VUINT32 *)0x052800) // I2C control
#define 	A_I2C_CTL__SDA_filter_sel_mask	(0x00001800)
#define 	A_I2C_CTL__SDA_filter_sel_0ns	(0x00000000)
#define 	A_I2C_CTL__SDA_filter_sel_50ns	(0x00000800)
#define 	A_I2C_CTL__SDA_filter_sel_100ns	(0x00001000)
#define 	A_I2C_CTL__SDA_filter_sel_150ns	(0x00001800)
#define 	A_I2C_CTL__SCL_filter_sel_mask	(0x00000600)
#define 	A_I2C_CTL__SCL_filter_sel_0ns	(0x00000000)
#define 	A_I2C_CTL__SCL_filter_sel_50ns	(0x00000200)
#define 	A_I2C_CTL__SCL_filter_sel_100ns	(0x00000400)
#define 	A_I2C_CTL__SCL_filter_sel_150ns	(0x00000600)
#define 	A_I2C_CTL__SDA_dly_out_en	(0x00000100)
#define 	A_I2C_CTL__SCL_VAL	(0x00000080)
#define 	A_I2C_CTL__SCL_man_lo	(0x00000040)
#define 	A_I2C_CTL__SDA_VAL	(0x00000020)
#define 	A_I2C_CTL__SDA_man_lo	(0x00000010)
#define 	A_I2C_CTL__BUSY	(0x00000008)
#define 	A_I2C_CTL__IRQ	(0x00000004)
#define 	A_I2C_CTL__RST	(0x00000002)
#define 	A_I2C_CTL__EN	(0x00000001)
#define A_I2C_SLV_ADDR          ((VUINT32 *)0x052804) // I2C slave address
#define 	A_I2C_SLV_ADDR__SLV_ADDR_MASK (0x0000007F)
#define A_I2C_RXD               ((VUINT32 *)0x052808) // I2C Rx address
#define A_I2C_TXD               ((VUINT32 *)0x05280C) // I2C Rx address
#define A_I2C_FLAG              ((VUINT32 *)0x052810) // I2C event flags
#define 	A_I2C_FLAG__ALT_ADDR (0x00000040)
#define 	A_I2C_FLAG__STOP	(0x00000020)
#define 	A_I2C_FLAG__TX_DATA	(0x00000010)
#define 	A_I2C_FLAG__RX_DATA	(0x00000008)
#define 	A_I2C_FLAG__ADDR	(0x00000004)
#define 	A_I2C_FLAG__START	(0x00000002)
#define 	A_I2C_FLAG__NACK	(0x00000001)
#define A_I2C_IRQ_MASK          ((VUINT32 *)0x052814) // I2C IRQ masks
#define 	A_I2C_IRQ_MASK__DMA_AUTO (0x00000100)
#define 	A_I2C_IRQ_MASK__ALT_ADDR (0x00000040)
#define 	A_I2C_IRQ_MASK__STOP	(0x00000020)
#define 	A_I2C_IRQ_MASK__TX_DATA	(0x00000010)
#define 	A_I2C_IRQ_MASK__RX_DATA	(0x00000008)
#define 	A_I2C_IRQ_MASK__ADDR	(0x00000004)
#define 	A_I2C_IRQ_MASK__START	(0x00000002)
#define A_I2C_FLAG_CLR          ((VUINT32 *)0x052818) // I2C all flags clear
#define A_I2C_MODE              ((VUINT32 *)0x05281C) // I2C fast/slow mode
#define 	A_I2C_MODE__FMP_EN		(0x00000001)
#define A_I2C_ALT_ADDR          ((VUINT32 *)0x052820) // I2C alternate address
#define 	A_I2C_ALT_ADDR__ALT_ADDR_EN   (0x00000080)
#define 	A_I2C_ALT_ADDR__ALT_ADDR_MASK (0x0000007F)
#define A_I2C_IRQ_QUEUE         ((VUINT32 *)0x052824) // I2C history of irq sources
					 				 

#define I2C_FLAGS_THAT_CLOCK_STRETCH (A_I2C_FLAG__ALT_ADDR | A_I2C_FLAG__TX_DATA | A_I2C_FLAG__RX_DATA | A_I2C_FLAG__ADDR)

// PWM					 				 
typedef struct GEN6_PwmTimer_t {
	ESI_ALIGN_4 volatile unsigned int VAL0;
	ESI_ALIGN_4 volatile unsigned int VAL1;
	ESI_ALIGN_4 volatile unsigned int COUNT;
	ESI_ALIGN_4 volatile unsigned int CTL;
	ESI_ALIGN_4 volatile unsigned int EOI;
	ESI_ALIGN_4 volatile unsigned int IS;
} GEN6_PwmTimer_t;
extern GEN6_PwmTimer_t _PwmTimer0;
extern GEN6_PwmTimer_t _PwmTimer1;
extern VUINT32 GEN6_PWM_TMR0_VAL0; // 0x053000
extern VUINT32 GEN6_PWM_TMR0_VAL1; // 0x053004
extern VUINT32 GEN6_PWM_TMR0_COUNT; // 0x053008
extern VUINT32 GEN6_PWM_TMR0_CTL; // 0x05300C
extern VUINT32 GEN6_PWM_TMR0_EOI; // 0x053010
extern VUINT32 GEN6_PWM_TMR0_IS; // 0x053014
extern VUINT32 GEN6_PWM_TMR1_VAL0; // 0x053020
extern VUINT32 GEN6_PWM_TMR1_VAL1; // 0x053024
extern VUINT32 GEN6_PWM_TMR1_COUNT; // 0x053028
extern VUINT32 GEN6_PWM_TMR1_CTL; // 0x05302C
extern VUINT32 GEN6_PWM_TMR1_EOI; // 0x053030
extern VUINT32 GEN6_PWM_TMR1_IS; // 0x053034
extern VUINT32 GEN6_PWM234_CTL; // 0x053040
extern VUINT32 GEN6_PWM234_IRQ_FLAG; // 0x053044
extern VUINT32 GEN6_PWM234_CNTR_VAL; // 0x053048
extern VUINT32 GEN6_PWM234_CNTR_SET; // 0x05304c
extern VUINT32 GEN6_PWM234_HI2; // 0x053050
extern VUINT32 GEN6_PWM234_HI3; // 0x053054
extern VUINT32 GEN6_PWM234_HI4; // 0x053058
extern VUINT32 GEN6_PWM234_STEP; // 0x05305c
extern VUINT32 GEN6_PWM234_THRESH; // 0x053060

#define A_PWM_TMR0_VAL0         ((VUINT32 *)0x053000) // PWM TIMER VAL0 
#define A_PWM_TMR0_VAL1         ((VUINT32 *)0x053004) // PWM TIMER VAL1 
#define A_PWM_TMR0_COUNT        ((VUINT32 *)0x053008) // PWM TIMER COUNT 
#define A_PWM_TMR0_CTL          ((VUINT32 *)0x05300C) // PWM TIMER CONTROL 
#define		A_PWM_TMR_CTL__PWM_EN	(0x00000004)
#define		A_PWM_TMR_CTL__ITR_MASK	(0x00000002)
#define		A_PWM_TMR_CTL__ENABLE	(0x00000001)
#define A_PWM_TMR0_EOI          ((VUINT32 *)0x053010) // PWM TIMER end of interrupt 
#define A_PWM_TMR0_IS           ((VUINT32 *)0x053014) // PWM TIMER interrupt status 
#define A_PWM_TMR1_VAL0         ((VUINT32 *)0x053020) // PWM TIMER VAL0 
#define A_PWM_TMR1_VAL1         ((VUINT32 *)0x053024) // PWM TIMER VAL1 
#define A_PWM_TMR1_COUNT        ((VUINT32 *)0x053028) // PWM TIMER COUNT 
#define A_PWM_TMR1_CTL          ((VUINT32 *)0x05302C) // PWM TIMER CONTROL 
#define A_PWM_TMR1_EOI          ((VUINT32 *)0x053030) // PWM TIMER end of interrupt 
#define A_PWM_TMR1_IS           ((VUINT32 *)0x053034) // PWM TIMER interrupt status 
#define A_PWM234_CTL            ((VUINT32 *)0x053040) // PWM TIMER234 control
#define A_PWM234_IRQ_FLAG       ((VUINT32 *)0x053044) // PWM TIMER234 irq flags
#define A_PWM234_CNTR_VAL       ((VUINT32 *)0x053048) // PWM TIMER234 counter value
#define A_PWM234_CNTR_SET       ((VUINT32 *)0x05304c) // PWM TIMER234 counter max
#define A_PWM234_HI2            ((VUINT32 *)0x053050) // PWM TIMER234 hightime2
#define A_PWM234_HI3            ((VUINT32 *)0x053054) // PWM TIMER234 hightime3
#define A_PWM234_HI4            ((VUINT32 *)0x053058) // PWM TIMER234 hightime4
#define A_PWM234_STEP           ((VUINT32 *)0x05305c) // PWM TIMER234 step size
#define A_PWM234_THRESH         ((VUINT32 *)0x053060) // PWM TIMER234 threshold


// PS2
typedef struct GEN6_PS2_t {
	ESI_ALIGN_4 volatile unsigned int C_DATA;
	ESI_ALIGN_4 volatile unsigned int C_CNTL;
	ESI_ALIGN_4 volatile unsigned int H_DATA;
	ESI_ALIGN_4 volatile unsigned int H_CNTL;
	ESI_ALIGN_4 volatile unsigned int H_TAP32K_HI;
	ESI_ALIGN_4 volatile unsigned int H_TAP32K_LO;
	ESI_ALIGN_4 volatile unsigned int H_DATA_DLY;
	ESI_ALIGN_4 volatile unsigned int reserved;
	ESI_ALIGN_4 volatile unsigned int BAUD_TMR;
	ESI_ALIGN_4 volatile unsigned int BAUD_PRESCALE;
	ESI_ALIGN_4 volatile unsigned int CONFIG;
	ESI_ALIGN_4 volatile unsigned int GLITCH;
} GEN6_PS2_t;
extern GEN6_PS2_t _PS2;
extern VUINT32 GEN6_PS2C_DATA; // 0x053800
extern VUINT32 GEN6_PS2C_CNTL; // 0x053804
extern VUINT32 GEN6_PS2H_DATA; // 0x053808
extern VUINT32 GEN6_PS2H_CNTL; // 0x05380C
extern VUINT32 GEN6_PS2H_TAP32K_HI; // 0x053810
extern VUINT32 GEN6_PS2H_TAP32K_LO; // 0x053814
extern VUINT32 GEN6_PS2H_DATA_DLY; // 0x053818
extern VUINT32 GEN6_PS2_BAUD_TMR; // 0x053820
extern VUINT32 GEN6_PS2_BAUD_PRESCALE; // 0x053824
extern VUINT32 GEN6_PS2_CONFIG; // 0x053828
extern VUINT32 GEN6_PS2_GLITCH; // 0x05382C

#define A_PS2C_DATA             ((VUINT32 *)0x053800) // PS2 Client Data
#define A_PS2C_CNTL             ((VUINT32 *)0x053804) // PS2 Client Control
#define		A_PS2C_CNTL__RX_INT		(0x00000001)
#define		A_PS2C_CNTL__TX_INT		(0x00000002)
#define		A_PS2C_CNTL__RX_BUS_ERR (0x00000004)
#define		A_PS2C_CNTL__TX_WCOL	(0x00000008)
#define		A_PS2C_CNTL__INH_COND	(0x00000010)
#define		A_PS2C_CNTL__BUSY		(0x00000020)
#define		A_PS2C_CNTL__RSVD		(0x00000040)
#define		A_PS2C_CNTL__ENABLE		(0x00000080)
#define A_PS2H_DATA             ((VUINT32 *)0x053808) // PS2 Host Data
#define A_PS2H_CNTL             ((VUINT32 *)0x05380C) // PS2 Host Control
#define		A_PS2H_CNTL__RX_INT		(0x00000001)
#define		A_PS2H_CNTL__TX_INT		(0x00000002)
#define		A_PS2H_CNTL__BUS_ERR 	(0x00000004)
#define		A_PS2H_CNTL__TX_WCOL	(0x00000008)
#define		A_PS2H_CNTL__FORCE_INH	(0x00000010)
#define		A_PS2H_CNTL__BUSY		(0x00000020)
#define		A_PS2H_CNTL__RSVD		(0x00000040)
#define		A_PS2H_CNTL__ENABLE		(0x00000080)
#define A_PS2H_TAP32K_HI        ((VUINT32 *)0x053810) // PS2 Host Tap32K Hi
#define A_PS2H_TAP32K_LO        ((VUINT32 *)0x053814) // PS2 Host Tap32K Lo
#define A_PS2H_DATA_DLY         ((VUINT32 *)0x053818) // PS2 Host Data Delay
#define A_PS2_BAUD_TMR          ((VUINT32 *)0x053820) // PS2 BAUD_TMR
#define A_PS2_BAUD_PRESCALE     ((VUINT32 *)0x053824) // PS2 BAUD_PRESCALE
#define A_PS2_CONFIG            ((VUINT32 *)0x053828) // PS2 CONFIG
#define A_PS2_GLITCH            ((VUINT32 *)0x05382C) // PS2 GLITCH

// Data Flow Controller
typedef struct GEN6_DataFlowController_t {
	ESI_ALIGN_4 volatile unsigned int DAT_MEM_LOCK_STAT;
	ESI_ALIGN_4 volatile unsigned int CPU_DAT_MEM_REQ;
	ESI_ALIGN_4 volatile unsigned int CPU_DAT_MEM_GNT;
	ESI_ALIGN_4 volatile unsigned int DMA_FLAGS;
	ESI_ALIGN_4 volatile unsigned int DMA_UART0_TX_ADDR;
	ESI_ALIGN_4 volatile unsigned int DMA_UART0_TX_CTL;
	ESI_ALIGN_4 volatile unsigned int DMA_UART0_RX_ADDR;
	ESI_ALIGN_4 volatile unsigned int DMA_UART0_RX_CTL;
	ESI_ALIGN_4 volatile unsigned int DMA_UART1_TX_ADDR;
	ESI_ALIGN_4 volatile unsigned int DMA_UART1_TX_CTL;
	ESI_ALIGN_4 volatile unsigned int DMA_UART1_RX_ADDR;
	ESI_ALIGN_4 volatile unsigned int DMA_UART1_RX_CTL;
	ESI_ALIGN_4 volatile unsigned int DMA_I2C_TX_ADDR;
	ESI_ALIGN_4 volatile unsigned int DMA_I2C_TX_CTL;
	ESI_ALIGN_4 volatile unsigned int DMA_I2C_RX_ADDR;
	ESI_ALIGN_4 volatile unsigned int DMA_I2C_RX_CTL;
} GEN6_DataFlowController_t;
extern GEN6_DataFlowController_t _DataFlow;
extern VUINT32 GEN6_DFC_DAT_MEM_LOCK_STAT; // 0x054000
extern VUINT32 GEN6_DFC_CPU_DAT_MEM_REQ; // 0x054004
extern VUINT32 GEN6_DFC_CPU_DAT_MEM_GNT; // 0x054008
extern VUINT32 GEN6_DFC_DMA_FLAGS; // 0x05400C
extern VUINT32 GEN6_DFC_DMA_UART0_TX_ADDR; // 0x054010
extern VUINT32 GEN6_DFC_DMA_UART0_TX_CTL; // 0x054014
extern VUINT32 GEN6_DFC_DMA_UART0_RX_ADDR; // 0x054018
extern VUINT32 GEN6_DFC_DMA_UART0_RX_CTL; // 0x05401C
extern VUINT32 GEN6_DFC_DMA_UART1_TX_ADDR; // 0x054020
extern VUINT32 GEN6_DFC_DMA_UART1_TX_CTL; // 0x054024
extern VUINT32 GEN6_DFC_DMA_UART1_RX_ADDR; // 0x054028
extern VUINT32 GEN6_DFC_DMA_UART1_RX_CTL; // 0x05402C
extern VUINT32 GEN6_DFC_DMA_I2C_TX_ADDR; // 0x054030
extern VUINT32 GEN6_DFC_DMA_I2C_TX_CTL; // 0x054034
extern VUINT32 GEN6_DFC_DMA_I2C_RX_ADDR; // 0x054038
extern VUINT32 GEN6_DFC_DMA_I2C_RX_CTL; // 0x05403c

#define A_DFC_DAT_MEM_LOCK_STAT ((VUINT32 *)0x054000) // DFC Data Mem Locks Stat 
#define A_DFC_CPU_DAT_MEM_REQ   ((VUINT32 *)0x054004) // DFC CPU Data Mem Req 
#define A_DFC_CPU_DAT_MEM_GNT   ((VUINT32 *)0x054008) // DFC CPU Data Mem Grant 
#define A_DFC_DMA_FLAGS         ((VUINT32 *)0x05400C) // DFC DMA Flags 
#define A_DFC_DMA_UART0_TX_ADDR ((VUINT32 *)0x054010) // DFC DMA UART0 Tx Addr 
#define A_DFC_DMA_UART0_TX_CTL  ((VUINT32 *)0x054014) // DFC DMA UART0 Tx Length & control 
#define A_DFC_DMA_UART0_RX_ADDR ((VUINT32 *)0x054018) // DFC DMA UART0 Rx Addr 
#define A_DFC_DMA_UART0_RX_CTL  ((VUINT32 *)0x05401C) // DFC DMA UART0 Rx Length & control 
#define A_DFC_DMA_UART1_TX_ADDR ((VUINT32 *)0x054020) // DFC DMA UART1 Tx Addr 
#define A_DFC_DMA_UART1_TX_CTL  ((VUINT32 *)0x054024) // DFC DMA UART1 Tx Length & control 
#define A_DFC_DMA_UART1_RX_ADDR ((VUINT32 *)0x054028) // DFC DMA UART1 Rx Addr 
#define A_DFC_DMA_UART1_RX_CTL  ((VUINT32 *)0x05402C) // DFC DMA UART1 Rx Length & control 
#define A_DFC_DMA_I2C_TX_ADDR   ((VUINT32 *)0x054030) // DFC DMA I2C Tx Addr 
#define A_DFC_DMA_I2C_TX_CTL    ((VUINT32 *)0x054034) // DFC DMA I2C Tx Length & control 
#define A_DFC_DMA_I2C_RX_ADDR   ((VUINT32 *)0x054038) // DFC DMA I2C Rx Addr 
#define A_DFC_DMA_I2C_RX_CTL    ((VUINT32 *)0x05403c) // DFC DMA I2C Rx Length & control 

//A_DFC_DMA_FLAGS
#define DMA_UART0_TX_FLAG   0x0001 //Write 1 to clear
#define DMA_UART0_RX_FLAG   0x0002 //Write 1 to clear
#define DMA_UART1_TX_FLAG   0x0004 //Write 1 to clear
#define DMA_UART1_RX_FLAG   0x0008 //Write 1 to clear
#define DMA_I2C_TX_FLAG     0x0010 //Write 1 to clear
#define DMA_I2C_RX_FLAG     0x0020 //Write 1 to clear

//use for the following registers:
//A_DFC_DMA_UART0_TX_CTL
//A_DFC_DMA_UART0_RX_CTL
//A_DFC_DMA_UART1_TX_CTL
//A_DFC_DMA_UART1_RX_CTL
#define DMA_UART_LENGTH     0x1FFF
#define DMA_UART_EN         0x2000
#define DMA_UART_DIS        0x0000
#define DMA_UART_INT_EN     0x4000
#define DMA_UART_INT_DIS    0x0000
#define DMA_UART_LOOP       0x8000
#define DMA_UART_ONE_SHOT   0x0000

//use for the following registers:
//A_DFC_DMA_I2C_TX_CTL
//A_DFC_DMA_I2C_RX_CTL
#define DMA_I2C_LENGTH           0x1FFF
#define DMA_I2C_EN               0x2000
#define DMA_I2C_DIS              0x0000
#define DMA_I2C_INT_EN           0x4000
#define DMA_I2C_INT_DIS          0x0000
#define DMA_I2C_LOOP             0x8000
#define DMA_I2C_ONE_SHOT         0x0000
#define DMA_I2C_MS_SEL_MASTER    0x10000
#define DMA_I2C_MS_SEL_SLAVE     0x00000

//UART0
extern esi_uart_t _uart0;
extern esi_uart_t _uart1;
extern VUINT32 GEN6_UART0_TXDATA; // 0x04D000
extern VUINT32 GEN6_UART0_RXDATA; // 0x04D004
extern VUINT32 GEN6_UART0_STATUS; // 0x04D008
extern VUINT32 GEN6_UART0_CONTROL; // 0x04D00C
extern VUINT32 GEN6_UART0_CYCPERBIT; // 0x04D010
extern VUINT32 GEN6_UART0_TXAE_THRESH; // 0x04D018
extern VUINT32 GEN6_UART0_RXAF_THRESH; // 0x04D01C
extern VUINT32 GEN6_UART0_TX_COUNT; // 0x04D030
extern VUINT32 GEN6_UART0_RX_COUNT; // 0x04D034
extern VUINT32 GEN6_UART1_TXDATA; // 0x04E000
extern VUINT32 GEN6_UART1_RXDATA; // 0x04E004
extern VUINT32 GEN6_UART1_STATUS; // 0x04E008
extern VUINT32 GEN6_UART1_CONTROL; // 0x04E00C
extern VUINT32 GEN6_UART1_CYCPERBIT; // 0x04E010
extern VUINT32 GEN6_UART1_TXAE_THRESH; // 0x04E018
extern VUINT32 GEN6_UART1_RXAF_THRESH; // 0x04E01C
extern VUINT32 GEN6_UART1_TX_COUNT; // 0x04E030
extern VUINT32 GEN6_UART1_RX_COUNT; // 0x04E034

#define A_UART0_TXDATA          ((VUINT32 *)0x04D000) // UART 0 Tx Data 
#define A_UART0_RXDATA          ((VUINT32 *)0x04D004) // UART 0 Rx data
#define A_UART0_STATUS          ((VUINT32 *)0x04D008) // UART 0 status
#define A_UART_STATUS__TXE      0x0001  // Transmit FIFO empty
#define A_UART_STATUS__TXF      0x0002  // Transmit FIFO full
#define A_UART_STATUS__TXO      0x0004  // Transmit FIFO overflow. Write 1 to clear
#define A_UART_STATUS__RXE      0x0008  // Receive FIFO empty
#define A_UART_STATUS__RXF      0x0010  // Receive FIFO full
#define A_UART_STATUS__RXO      0x0020  // Receive FIFO overflow. Write 1 to clear
#define A_UART_STATUS__RXP      0x0040  // Receive parity bit
#define A_UART_STATUS__RXB      0x0080  // Receive break. Write 1 to clear
#define A_UART_STATUS__FE       0x0100  // Framing error. Write 1 to clear
#define A_UART_STATUS__PE       0x0200  // Parity error. Write 1 to clear
#define A_UART_STATUS__TXAE     0x4000  // Transmit FIFO almost empty
#define A_UART_STATUS__RXAF     0x8000  // Receive FIFO almost full
#define A_UART0_CONTROL         ((VUINT32 *)0x04D00C) // UART 0 control
#define A_UART_CONTROL__E       0x0001  // Enable UART
#define A_UART_CONTROL__SB      0x0002  // Number of stop bits (0 == 1 stop bit, 1 == 2 stop bits)
#define A_UART_CONTROL__DB      0x0004  // Number of data bits (0 == 8 data bits, 1 == 7 data bits)
#define A_UART_CONTROL__PB_MASK 0x0038  // Parity bit control
#define A_UART_CONTROL__PB_NONE 0x0000
#define A_UART_CONTROL__PB_EVEN 0x0008
#define A_UART_CONTROL__PB_ODD  0x0010
#define A_UART_CONTROL__PB_MARK 0x0018
#define A_UART_CONTROL__PB_SPACE 0x0020
#define A_UART_CONTROL__FC      0x0040  // Flow control (0 == none, 1 -- RTS/CTS)
#define A_UART_CONTROL__TXB     0x0080  // Transmit break
#define A_UART_CONTROL__TXIE    0x0100  // Transmit interrupt enable
#define A_UART_CONTROL__RXIE    0x0200  // Receive interrupt enable
#define A_UART_CONTROL__RXBIE   0x0400  // Receive break interrupt enable
#define A_UART_CONTROL__RF      0x2000  // Reset FIFOs    
#define A_UART0_CYCPERBIT       ((VUINT32 *)0x04D010) // UART 0 clk cycles per bit
#define A_UART0_TXAE_THRESH     ((VUINT32 *)0x04D018) // UART 0 Tx Almost Empty Threshold
#define A_UART0_RXAF_THRESH     ((VUINT32 *)0x04D01C) // UART 0 Rx Almost Full threshold
#define A_UART0_TX_COUNT        ((VUINT32 *)0x04D030) // UART 0 Tx FIFO entries
#define A_UART0_RX_COUNT        ((VUINT32 *)0x04D034) // UART 0 Rx FIFO entries
					 		 	    
//UART1					 		 	    
#define A_UART1_TXDATA          ((VUINT32 *)0x04E000) // UART 0 Tx Data 
#define A_UART1_RXDATA          ((VUINT32 *)0x04E004) // UART 0 Rx data
#define A_UART1_STATUS          ((VUINT32 *)0x04E008) // UART 0 status
#define A_UART1_CONTROL         ((VUINT32 *)0x04E00C) // UART 0 control
#define A_UART1_CYCPERBIT       ((VUINT32 *)0x04E010) // UART 0 clk cycles per bit
#define A_UART1_TXAE_THRESH     ((VUINT32 *)0x04E018) // UART 0 Tx Almost Empty Threshold
#define A_UART1_RXAF_THRESH     ((VUINT32 *)0x04E01C) // UART 0 Rx Almost Full threshold
#define A_UART1_TX_COUNT        ((VUINT32 *)0x04E030) // UART 0 Tx FIFO entries
#define A_UART1_RX_COUNT        ((VUINT32 *)0x04E034) // UART 0 Rx FIFO entries

// TIMERS
extern esi_multichannel_timer_t _timer0;
extern esi_multichannel_timer_t _timer1;
extern VUINT32 GEN6_TMR0_COUNT; // 0x04B000
extern VUINT32 GEN6_TMR0_COMP; // 0x04B004
extern VUINT32 GEN6_TMR0_STAT; // 0x04B008
extern VUINT32 GEN6_TMR0_CTRL; // 0x04B00C
extern VUINT32 GEN6_TMR1_COUNT; // 0x04B010
extern VUINT32 GEN6_TMR1_COMP; // 0x04B014
extern VUINT32 GEN6_TMR1_STAT; // 0x04B018
extern VUINT32 GEN6_TMR1_CTRL; // 0x04B01C

#define A_TMR0_COUNT            ((VUINT32 *)0x04B000) // DMA Timer 0 counter value
#define A_TMR0_COMP             ((VUINT32 *)0x04B004) // DMA Timer 0 compare when to reset count
#define A_TMR0_STAT             ((VUINT32 *)0x04B008) // DMA Timer 0 status
#define A_TMR0_CTRL             ((VUINT32 *)0x04B00C) // DMA Timer 0 control
#define A_TMR1_COUNT            ((VUINT32 *)0x04B010) // DMA Timer 1 counter value
#define A_TMR1_COMP             ((VUINT32 *)0x04B014) // DMA Timer 1 compare
#define A_TMR1_STAT             ((VUINT32 *)0x04B018) // DMA Timer 1 status
#define A_TMR1_CTRL             ((VUINT32 *)0x04B01C) // DMA Timer 1 control
   
// WDT 
extern esi_watchdog_t _watchdog;
extern VUINT32 GEN6_WDT_COUNT; // 0x04C000
extern VUINT32 GEN6_WDT_CTRL; // 0x04C004
extern VUINT32 GEN6_WDT_UNLK1; // 0x04C008
extern VUINT32 GEN6_WDT_UNLK2; // 0x04C00C

#define A_WDT_COUNT             ((VUINT32 *)0x04C000) // WDT count value
#define A_WDT_CTRL              ((VUINT32 *)0x04C004) // WDT enable bit
#define A_WDT_UNLK1             ((VUINT32 *)0x04C008) // WDT unlock reg 1
#define A_WDT_UNLK2             ((VUINT32 *)0x04C00C) // WDT unlock reg 2

// I2Cm
extern esi_i2c_t _i2c_master;
extern VUINT32 GEN6_I2CM_TXD; // 0x04F000
extern VUINT32 GEN6_I2CM_RXD; // 0x04F004
extern VUINT32 GEN6_I2CM_STAT; // 0x04F008
extern VUINT32 GEN6_I2CM_CTRL; // 0x04F00c
extern VUINT32 GEN6_I2CM_CYCLES; // 0x04F010
extern VUINT32 GEN6_I2CM_ADDR; // 0x04F014
extern VUINT32 GEN6_I2CM_TX_HLD_CYC; // 0x04F018
extern VUINT32 GEN6_I2CM_RX_HLD_CYC; // 0x04F01c
extern VUINT32 GEN6_I2CM_FLTR_CYC; // 0x04F020
extern VUINT32 GEN6_I2CM_TXAE_THRSH; // 0x04F024
extern VUINT32 GEN6_I2CM_RXAF_THRSH; // 0x04F028
extern VUINT32 GEN6_I2CM_TX_CNT; // 0x04F02c
extern VUINT32 GEN6_I2CM_RX_CNT; // 0x04F030

#define A_I2CM_TXD              ((VUINT32 *)0x04F000) // Tx data
#define A_I2CM_RXD              ((VUINT32 *)0x04F004) // Rx data
#define A_I2CM_STAT             ((VUINT32 *)0x04F008) // status
#define A_I2CM_CTRL             ((VUINT32 *)0x04F00c) // controls
#define A_I2CM_CYCLES           ((VUINT32 *)0x04F010) // sys_clk cycles/bit
#define A_I2CM_ADDR             ((VUINT32 *)0x04F014) // address as slave
#define A_I2CM_TX_HLD_CYC       ((VUINT32 *)0x04F018) // Tx hold sys_clks
#define A_I2CM_RX_HLD_CYC       ((VUINT32 *)0x04F01c) // Rx hold sys_clks
#define A_I2CM_FLTR_CYC         ((VUINT32 *)0x04F020) // data filter clks
#define A_I2CM_TXAE_THRSH       ((VUINT32 *)0x04F024) // Tx Almost Empty threshold
#define A_I2CM_RXAF_THRSH       ((VUINT32 *)0x04F028) // Rx Almost Full thrshold
#define A_I2CM_TX_CNT           ((VUINT32 *)0x04F02c) // Tx FIFO used count
#define A_I2CM_RX_CNT           ((VUINT32 *)0x04F030) // Rx FIFO used cound

//===========================================================================================================
//===========================================================================================================
//===========================================================================================================
//===========================================================================================================

// smaller accesses
#define A_FL_PROTECT_B          ((VUINT8          *)0x050000)     // Flash Ctrl PROTECT .. other bytes are not allowed
#define A_FL_PTR_B              ((VUINT8          *)0x050006)     // Flash Ctrl PTR
#define A_FL_DATA_B             ((VUINT8          *)0x050008)     // Flash Ctrl DATA
#define A_FL_CTL_B              ((VUINT8          *)0x05000C)     // Flash Ctrl Control
#define A_FL_ACC_B              ((VUINT8          *)0x050013)     // Flash Ctrl Access
//#define A_FL_TMOD0_B            ((VUINT8          *)0x050014)     // Flash Ctrl TestMode0
#define A_FL_TREG_B             ((VUINT8          *)0x050018)     // Flash Ctrl TestReg
#define A_FL_BIST1_B            ((VUINT8          *)0x050020)     // Flash Ctrl BIST1
#define A_FL_PROTECT_W0         ((VUINT16 *)0x050000) // (16bit, R/W)   : FL PROTECT register
#define A_FL_PROTECT_W1         ((VUINT16 *)0x050002) // (16bit, R/W)   : FL PROTECT register
#define A_FL_PROTECT_B0         ((VUINT8  *)0x050000) // (8bit,  R/W)   : FL PROTECT register
#define A_FL_PROTECT_B1         ((VUINT8  *)0x050001) // (8bit,  R/W)   : FL PROTECT register
#define A_FL_PROTECT_B2         ((VUINT8  *)0x050002) // (8bit,  R/W)   : FL PROTECT register
#define A_FL_PROTECT_B3         ((VUINT8  *)0x050003) // (8bit,  R/W)   : FL PROTECT register
#define A_FL_PTR_W0             ((VUINT16 *)0x050004) // (16bit, R/W)   : FL PTR register
#define A_FL_PTR_W1             ((VUINT16 *)0x050006) // (16bit, R/W)   : FL PTR register
#define A_FL_PTR_B0             ((VUINT8  *)0x050004) // (8bit,  R/W)   : FL PTR register
#define A_FL_PTR_B1             ((VUINT8  *)0x050005) // (8bit,  R/W)   : FL PTR register
#define A_FL_PTR_B2             ((VUINT8  *)0x050006) // (8bit,  R/W)   : FL PTR register
#define A_FL_PTR_B3             ((VUINT8  *)0x050007) // (8bit,  R/W)   : FL PTR register
#define A_FL_DATA_W0            ((VUINT16 *)0x050008) // (16bit, R/W)   : FL DATA register
#define A_FL_DATA_W1            ((VUINT16 *)0x05000A) // (16bit, R/W)   : FL DATA register
#define A_FL_DATA_B0            ((VUINT8  *)0x050008) // (8bit,  R/W)   : FL DATA register
#define A_FL_DATA_B1            ((VUINT8  *)0x050009) // (8bit,  R/W)   : FL DATA register
#define A_FL_DATA_B2            ((VUINT8  *)0x05000A) // (8bit,  R/W)   : FL DATA register
#define A_FL_DATA_B3            ((VUINT8  *)0x05000B) // (8bit,  R/W)   : FL DATA register
#define A_FL_CTL_W0             ((VUINT16 *)0x05000C) // (16bit, R/W)   : FL CTL register
#define A_FL_CTL_W1             ((VUINT16 *)0x05000E) // (16bit, R/W)   : FL CTL register
#define A_FL_CTL_B0             ((VUINT8  *)0x05000C) // (8bit,  R/W)   : FL CTL register
#define A_FL_CTL_B1             ((VUINT8  *)0x05000D) // (8bit,  R/W)   : FL CTL register
#define A_FL_CTL_B2             ((VUINT8  *)0x05000E) // (8bit,  R/W)   : FL CTL register
#define A_FL_CTL_B3             ((VUINT8  *)0x05000F) // (8bit,  R/W)   : FL CTL register
#define A_FL_ACC_W0             ((VUINT16 *)0x050010) // (16bit, R/W)   : FL ACC register
#define A_FL_ACC_W1             ((VUINT16 *)0x050012) // (16bit, R/W)   : FL ACC register
#define A_FL_ACC_B0             ((VUINT8  *)0x050010) // (8bit,  R/W)   : FL ACC register
#define A_FL_ACC_B1             ((VUINT8  *)0x050011) // (8bit,  R/W)   : FL ACC register
#define A_FL_ACC_B2             ((VUINT8  *)0x050012) // (8bit,  R/W)   : FL ACC register
#define A_FL_ACC_B3             ((VUINT8  *)0x050013) // (8bit,  R/W)   : FL ACC register
//#define A_FL_TMOD0_W0           ((VUINT16 *)0x050014) // (16bit, R/W)   : FL TMOD0 register
//#define A_FL_TMOD0_W1           ((VUINT16 *)0x050016) // (16bit, R/W)   : FL TMOD0 register
//#define A_FL_TMOD0_B0           ((VUINT8  *)0x050014) // (8bit,  R/W)   : FL TMOD0 register
//#define A_FL_TMOD0_B1           ((VUINT8  *)0x050015) // (8bit,  R/W)   : FL TMOD0 register
//#define A_FL_TMOD0_B2           ((VUINT8  *)0x050016) // (8bit,  R/W)   : FL TMOD0 register
//#define A_FL_TMOD0_B3           ((VUINT8  *)0x050017) // (8bit,  R/W)   : FL TMOD0 register
#define A_FL_TREG_W0            ((VUINT16 *)0x050018) // (16bit, R/W)   : FL TREG register
#define A_FL_TREG_W1            ((VUINT16 *)0x05001A) // (16bit, R/W)   : FL TREG register
#define A_FL_TREG_B0            ((VUINT8  *)0x050018) // (8bit,  R/W)   : FL TREG register
#define A_FL_TREG_B1            ((VUINT8  *)0x050019) // (8bit,  R/W)   : FL TREG register
#define A_FL_TREG_B2            ((VUINT8  *)0x05001A) // (8bit,  R/W)   : FL TREG register
#define A_FL_TREG_B3            ((VUINT8  *)0x05001B) // (8bit,  R/W)   : FL TREG register
#define A_FL_BIST0_W0           ((VUINT16 *)0x05001C) // (16bit, R/W)   : FL BIST0 register
#define A_FL_BIST0_W1           ((VUINT16 *)0x05001E) // (16bit, R/W)   : FL BIST0 register
#define A_FL_BIST0_B0           ((VUINT8  *)0x05001C) // (8bit,  R/W)   : FL BIST0 register
#define A_FL_BIST0_B1           ((VUINT8  *)0x05001D) // (8bit,  R/W)   : FL BIST0 register
#define A_FL_BIST0_B2           ((VUINT8  *)0x05001E) // (8bit,  R/W)   : FL BIST0 register
#define A_FL_BIST0_B3           ((VUINT8  *)0x05001F) // (8bit,  R/W)   : FL BIST0 register
#define A_FL_BIST1_W0           ((VUINT16 *)0x050020) // (16bit, R/W)   : FL BIST1 register
#define A_FL_BIST1_W1           ((VUINT16 *)0x050022) // (16bit, R/W)   : FL BIST1 register
#define A_FL_BIST1_B0           ((VUINT8  *)0x050020) // (8bit,  R/W)   : FL BIST1 register
#define A_FL_BIST1_B1           ((VUINT8  *)0x050021) // (8bit,  R/W)   : FL BIST1 register
#define A_FL_BIST1_B2           ((VUINT8  *)0x050022) // (8bit,  R/W)   : FL BIST1 register
#define A_FL_BIST1_B3           ((VUINT8  *)0x050023) // (8bit,  R/W)   : FL BIST1 register

#define A_SYS_OSC1_W0           ((VUINT16 *)0x050800) // (16bit, R/W)   : SYS OSC1 register
#define A_SYS_OSC1_W1           ((VUINT16 *)0x050802) // (16bit, R/W)   : SYS OSC1 register
#define A_SYS_OSC1_B0           ((VUINT8  *)0x050800) // (8bit,  R/W)   : SYS OSC1 register
#define A_SYS_OSC1_B1           ((VUINT8  *)0x050801) // (8bit,  R/W)   : SYS OSC1 register
#define A_SYS_OSC1_B2           ((VUINT8  *)0x050802) // (8bit,  R/W)   : SYS OSC1 register
#define A_SYS_OSC1_B3           ((VUINT8  *)0x050803) // (8bit,  R/W)   : SYS OSC1 register
#define A_SYS_OSC2_W0           ((VUINT16 *)0x050804) // (16bit, R/W)   : SYS OSC2 register
#define A_SYS_OSC2_W1           ((VUINT16 *)0x050806) // (16bit, R/W)   : SYS OSC2 register
#define A_SYS_OSC2_B0           ((VUINT8  *)0x050804) // (8bit,  R/W)   : SYS OSC2 register
#define A_SYS_OSC2_B1           ((VUINT8  *)0x050805) // (8bit,  R/W)   : SYS OSC2 register
#define A_SYS_OSC2_B2           ((VUINT8  *)0x050806) // (8bit,  R/W)   : SYS OSC2 register
#define A_SYS_OSC2_B3           ((VUINT8  *)0x050807) // (8bit,  R/W)   : SYS OSC2 register
#define A_SYS_CPUCLK_W0         ((VUINT16 *)0x050808) // (16bit, R/W)   : SYS CPUCLK register
#define A_SYS_CPUCLK_W1         ((VUINT16 *)0x05080a) // (16bit, R/W)   : SYS CPUCLK register
#define A_SYS_CPUCLK_B0         ((VUINT8  *)0x050808) // (8bit,  R/W)   : SYS CPUCLK register
#define A_SYS_CPUCLK_B1         ((VUINT8  *)0x050809) // (8bit,  R/W)   : SYS CPUCLK register
#define A_SYS_CPUCLK_B2         ((VUINT8  *)0x05080a) // (8bit,  R/W)   : SYS CPUCLK register
#define A_SYS_CPUCLK_B3         ((VUINT8  *)0x05080b) // (8bit,  R/W)   : SYS CPUCLK register
#define A_SYS_GPIO_MUX0_W0      ((VUINT16 *)0x050810) // (16bit, R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX0_W1      ((VUINT16 *)0x050812) // (16bit, R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX0_B0      ((VUINT8  *)0x050810) // (8bit,  R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX0_B1      ((VUINT8  *)0x050811) // (8bit,  R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX0_B2      ((VUINT8  *)0x050812) // (8bit,  R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX0_B3      ((VUINT8  *)0x050813) // (8bit,  R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX1_W0      ((VUINT16 *)0x050814) // (16bit, R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX1_W1      ((VUINT16 *)0x050816) // (16bit, R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX1_B0      ((VUINT8  *)0x050814) // (8bit,  R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX1_B1      ((VUINT8  *)0x050815) // (8bit,  R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX1_B2      ((VUINT8  *)0x050816) // (8bit,  R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX1_B3      ((VUINT8  *)0x050817) // (8bit,  R/W)   : SYS muxing of gpio alternate function assignments
#define A_SYS_GPIO_MUX2_W0      ((VUINT16 *)0x050818) // (16bit, R/W)   : SYS muxing of gpio alternate PS2 function assignments
#define A_SYS_GPIO_MUX2_W1      ((VUINT16 *)0x05081A) // (16bit, R/W)   : SYS muxing of gpio alternate PS2 function assignments
#define A_SYS_GPIO_MUX2_B0      ((VUINT8  *)0x050818) // (8bit,  R/W)   : SYS muxing of gpio alternate PS2 function assignments
#define A_SYS_GPIO_MUX2_B1      ((VUINT8  *)0x050819) // (8bit,  R/W)   : SYS muxing of gpio alternate PS2 function assignments
#define A_SYS_GPIO_MUX2_B2      ((VUINT8  *)0x05081A) // (8bit,  R/W)   : SYS muxing of gpio alternate PS2 function assignments
#define A_SYS_GPIO_MUX2_B3      ((VUINT8  *)0x05081B) // (8bit,  R/W)   : SYS muxing of gpio alternate PS2 function assignments
#define A_SYS_SECURITY_W0       ((VUINT16 *)0x05081C) // (16bit, R/W)   : SYS security register
#define A_SYS_SECURITY_W1       ((VUINT16 *)0x05081E) // (16bit, R/W)   : SYS security register
#define A_SYS_SECURITY_B0       ((VUINT8  *)0x05081C) // (8bit,  R/W)   : SYS security register
#define A_SYS_SECURITY_B1       ((VUINT8  *)0x05081D) // (8bit,  R/W)   : SYS security register
#define A_SYS_SECURITY_B2       ((VUINT8  *)0x05081E) // (8bit,  R/W)   : SYS security register
#define A_SYS_SECURITY_B3       ((VUINT8  *)0x05081F) // (8bit,  R/W)   : SYS security register
#define A_SYS_SENSCLK_W0        ((VUINT16 *)0x050820) // (16bit, R/W)   : SYS SENSCLK register
#define A_SYS_SENSCLK_W1        ((VUINT16 *)0x050822) // (16bit, R/W)   : SYS SENSCLK register
#define A_SYS_SENSCLK_B0        ((VUINT8  *)0x050820) // (8bit,  R/W)   : SYS SENSCLK register
#define A_SYS_SENSCLK_B1        ((VUINT8  *)0x050821) // (8bit,  R/W)   : SYS SENSCLK register
#define A_SYS_SENSCLK_B2        ((VUINT8  *)0x050822) // (8bit,  R/W)   : SYS SENSCLK register
#define A_SYS_SENSCLK_B3        ((VUINT8  *)0x050823) // (8bit,  R/W)   : SYS SENSCLK register
#define A_SYS_AFECLK_W0         ((VUINT16 *)0x050830) // (16bit, R/W)   : SYS AFECLK register
#define A_SYS_AFECLK_W1         ((VUINT16 *)0x050832) // (16bit, R/W)   : SYS AFECLK register
#define A_SYS_AFECLK_B0         ((VUINT8  *)0x050830) // (8bit,  R/W)   : SYS AFECLK register
#define A_SYS_AFECLK_B1         ((VUINT8  *)0x050831) // (8bit,  R/W)   : SYS AFECLK register
#define A_SYS_AFECLK_B2         ((VUINT8  *)0x050832) // (8bit,  R/W)   : SYS AFECLK register
#define A_SYS_AFECLK_B3         ((VUINT8  *)0x050833) // (8bit,  R/W)   : SYS AFECLK register
#define A_SYS_LDO_W0            ((VUINT16 *)0x050850) // (16bit, R/W)   : SYS LDO register
#define A_SYS_LDO_W1            ((VUINT16 *)0x050852) // (16bit, R/W)   : SYS LDO register
#define A_SYS_LDO_B0            ((VUINT8  *)0x050850) // (8bit,  R/W)   : SYS LDO register
#define A_SYS_LDO_B1            ((VUINT8  *)0x050851) // (8bit,  R/W)   : SYS LDO register
#define A_SYS_LDO_B2            ((VUINT8  *)0x050852) // (8bit,  R/W)   : SYS LDO register
#define A_SYS_LDO_B3            ((VUINT8  *)0x050853) // (8bit,  R/W)   : SYS LDO register
#define A_SYS_LIMIT_W0          ((VUINT16 *)0x050854) // (16bit, R/W)   : SYS LIMIT register
#define A_SYS_LIMIT_W1          ((VUINT16 *)0x050856) // (16bit, R/W)   : SYS LIMIT register
#define A_SYS_LIMIT_B0          ((VUINT8  *)0x050854) // (8bit,  R/W)   : SYS LIMIT register
#define A_SYS_LIMIT_B1          ((VUINT8  *)0x050855) // (8bit,  R/W)   : SYS LIMIT register
#define A_SYS_LIMIT_B2          ((VUINT8  *)0x050856) // (8bit,  R/W)   : SYS LIMIT register
#define A_SYS_LIMIT_B3          ((VUINT8  *)0x050857) // (8bit,  R/W)   : SYS LIMIT register
#define A_SYS_FW_RST_W0         ((VUINT16 *)0x050860) // (16bit, R/W)   : SYS FW_RST register
#define A_SYS_FW_RST_W1         ((VUINT16 *)0x050862) // (16bit, R/W)   : SYS FW_RST register
#define A_SYS_FW_RST_B0         ((VUINT8  *)0x050860) // (8bit,  R/W)   : SYS FW_RST register
#define A_SYS_FW_RST_B1         ((VUINT8  *)0x050861) // (8bit,  R/W)   : SYS FW_RST register
#define A_SYS_FW_RST_B2         ((VUINT8  *)0x050862) // (8bit,  R/W)   : SYS FW_RST register
#define A_SYS_FW_RST_B3         ((VUINT8  *)0x050863) // (8bit,  R/W)   : SYS FW_RST register
#define A_SYS_RST_STAT_W0       ((VUINT16 *)0x050864) // (16bit, R/W)   : SYS RST_STAT register
#define A_SYS_RST_STAT_W1       ((VUINT16 *)0x050866) // (16bit, R/W)   : SYS RST_STAT register
#define A_SYS_RST_STAT_B0       ((VUINT8  *)0x050864) // (8bit,  R/W)   : SYS RST_STAT register
#define A_SYS_RST_STAT_B1       ((VUINT8  *)0x050865) // (8bit,  R/W)   : SYS RST_STAT register
#define A_SYS_RST_STAT_B2       ((VUINT8  *)0x050866) // (8bit,  R/W)   : SYS RST_STAT register
#define A_SYS_RST_STAT_B3       ((VUINT8  *)0x050867) // (8bit,  R/W)   : SYS RST_STAT register
#define A_SYS_RST_CNTR_W0       ((VUINT16 *)0x050868) // (32bit, R/W)   : SYS reset counter 
#define A_SYS_RST_CNTR_W1       ((VUINT16 *)0x05086A) // (32bit, R/W)   : SYS reset counter 
#define A_SYS_RST_CNTR_B0       ((VUINT8  *)0x050868) // (32bit, R/W)   : SYS reset counter 
#define A_SYS_RST_CNTR_B1       ((VUINT8  *)0x050869) // (32bit, R/W)   : SYS reset counter 
#define A_SYS_RST_CNTR_B2       ((VUINT8  *)0x05086A) // (32bit, R/W)   : SYS reset counter 
#define A_SYS_RST_CNTR_B3       ((VUINT8  *)0x05086B) // (32bit, R/W)   : SYS reset counter 
#define A_SYS_OSC_FINE_TRIM_W0  ((VUINT16 *)0x05086C) // (16bit, R/W)   : SYS osc75m fine trim (SSCG & ss_ratio)
#define A_SYS_OSC_FINE_TRIM_W1  ((VUINT16 *)0x05086E) // (16bit, R/W)   : SYS osc75m fine trim (SSCG & ss_ratio)
#define A_SYS_OSC_FINE_TRIM_B0  ((VUINT8  *)0x05086C) // (8bit,  R/W)   : SYS osc75m fine trim (SSCG & ss_ratio)
#define A_SYS_OSC_FINE_TRIM_B1  ((VUINT8  *)0x05086D) // (8bit,  R/W)   : SYS osc75m fine trim (SSCG & ss_ratio)
#define A_SYS_OSC_FINE_TRIM_B2  ((VUINT8  *)0x05086E) // (8bit,  R/W)   : SYS osc75m fine trim (SSCG & ss_ratio)
#define A_SYS_OSC_FINE_TRIM_B3  ((VUINT8  *)0x05086F) // (8bit,  R/W)   : SYS osc75m fine trim (SSCG & ss_ratio)
#define A_SYS_OSC_TRIM1_W0      ((VUINT16 *)0x050870) // (16bit, R/W)   : SYS OSC_TRIM1 register
#define A_SYS_OSC_TRIM1_W1      ((VUINT16 *)0x050872) // (16bit, R/W)   : SYS OSC_TRIM1 register
#define A_SYS_OSC_TRIM1_B0      ((VUINT8  *)0x050870) // (8bit,  R/W)   : SYS OSC_TRIM1 register
#define A_SYS_OSC_TRIM1_B1      ((VUINT8  *)0x050871) // (8bit,  R/W)   : SYS OSC_TRIM1 register
#define A_SYS_OSC_TRIM1_B2      ((VUINT8  *)0x050872) // (8bit,  R/W)   : SYS OSC_TRIM1 register
#define A_SYS_OSC_TRIM1_B3      ((VUINT8  *)0x050873) // (8bit,  R/W)   : SYS OSC_TRIM1 register
#define A_SYS_OSC_TRIM2_W0      ((VUINT16 *)0x050874) // (16bit, R/W)   : SYS OSC_TRIM2 register
#define A_SYS_OSC_TRIM2_W1      ((VUINT16 *)0x050876) // (16bit, R/W)   : SYS OSC_TRIM2 register
#define A_SYS_OSC_TRIM2_B0      ((VUINT8  *)0x050874) // (8bit,  R/W)   : SYS OSC_TRIM2 register
#define A_SYS_OSC_TRIM2_B1      ((VUINT8  *)0x050875) // (8bit,  R/W)   : SYS OSC_TRIM2 register
#define A_SYS_OSC_TRIM2_B2      ((VUINT8  *)0x050876) // (8bit,  R/W)   : SYS OSC_TRIM2 register
#define A_SYS_OSC_TRIM2_B3      ((VUINT8  *)0x050877) // (8bit,  R/W)   : SYS OSC_TRIM2 register
#define A_SYS_LDO_TRIM_W0       ((VUINT16 *)0x050880) // (16bit, R/W)   : SYS LDO_TRIM register
#define A_SYS_LDO_TRIM_W1       ((VUINT16 *)0x050882) // (16bit, R/W)   : SYS LDO_TRIM register
#define A_SYS_LDO_TRIM_B0       ((VUINT8  *)0x050880) // (8bit,  R/W)   : SYS LDO_TRIM register
#define A_SYS_LDO_TRIM_B1       ((VUINT8  *)0x050881) // (8bit,  R/W)   : SYS LDO_TRIM register
#define A_SYS_LDO_TRIM_B2       ((VUINT8  *)0x050882) // (8bit,  R/W)   : SYS LDO_TRIM register
#define A_SYS_LDO_TRIM_B3       ((VUINT8  *)0x050883) // (8bit,  R/W)   : SYS LDO_TRIM register
#define A_SYS_TEST_MODE_W0      ((VUINT16 *)0x050890) // (16bit, R/W)   : SYS TEST_MODE register
#define A_SYS_TEST_MODE_W1      ((VUINT16 *)0x050892) // (16bit, R/W)   : SYS TEST_MODE register
#define A_SYS_TEST_MODE_B0      ((VUINT8  *)0x050890) // (8bit,  R/W)   : SYS TEST_MODE register
#define A_SYS_TEST_MODE_B1      ((VUINT8  *)0x050891) // (8bit,  R/W)   : SYS TEST_MODE register
#define A_SYS_TEST_MODE_B2      ((VUINT8  *)0x050892) // (8bit,  R/W)   : SYS TEST_MODE register
#define A_SYS_TEST_MODE_B3      ((VUINT8  *)0x050893) // (8bit,  R/W)   : SYS TEST_MODE register
#define A_SYS_RAM_BIST0_W0      ((VUINT16 *)0x0508A0) // (16bit, R/W)   : SYS RAM_BIST1 register
#define A_SYS_RAM_BIST0_W1      ((VUINT16 *)0x0508A2) // (16bit, R/W)   : SYS RAM_BIST1 register
#define A_SYS_RAM_BIST0_B0      ((VUINT8  *)0x0508A0) // (8bit,  R/W)   : SYS RAM_BIST1 register
#define A_SYS_RAM_BIST0_B1      ((VUINT8  *)0x0508A1) // (8bit,  R/W)   : SYS RAM_BIST1 register
#define A_SYS_RAM_BIST0_B2      ((VUINT8  *)0x0508A2) // (8bit,  R/W)   : SYS RAM_BIST1 register
#define A_SYS_RAM_BIST0_B3      ((VUINT8  *)0x0508A3) // (8bit,  R/W)   : SYS RAM_BIST1 register
#define A_SYS_RAM_BIST1_W0      ((VUINT16 *)0x0508A4) // (16bit, R/W)   : SYS RAM_BIST2 register
#define A_SYS_RAM_BIST1_W1      ((VUINT16 *)0x0508A6) // (16bit, R/W)   : SYS RAM_BIST2 register
#define A_SYS_RAM_BIST1_B0      ((VUINT8  *)0x0508A4) // (8bit,  R/W)   : SYS RAM_BIST2 register
#define A_SYS_RAM_BIST1_B1      ((VUINT8  *)0x0508A5) // (8bit,  R/W)   : SYS RAM_BIST2 register
#define A_SYS_RAM_BIST1_B2      ((VUINT8  *)0x0508A6) // (8bit,  R/W)   : SYS RAM_BIST2 register
#define A_SYS_RAM_BIST1_B3      ((VUINT8  *)0x0508A7) // (8bit,  R/W)   : SYS RAM_BIST2 register
#define A_SYS_RAM_BIST2_W0      ((VUINT16 *)0x0508A8) // (16bit, R/W)   : SYS RAM_BIST3 register
#define A_SYS_RAM_BIST2_W1      ((VUINT16 *)0x0508AA) // (16bit, R/W)   : SYS RAM_BIST3 register
#define A_SYS_RAM_BIST2_B0      ((VUINT8  *)0x0508A8) // (8bit,  R/W)   : SYS RAM_BIST3 register
#define A_SYS_RAM_BIST2_B1      ((VUINT8  *)0x0508A9) // (8bit,  R/W)   : SYS RAM_BIST3 register
#define A_SYS_RAM_BIST2_B2      ((VUINT8  *)0x0508AA) // (8bit,  R/W)   : SYS RAM_BIST3 register
#define A_SYS_RAM_BIST2_B3      ((VUINT8  *)0x0508AB) // (8bit,  R/W)   : SYS RAM_BIST3 register
#define A_SYS_OSC_ATRIM_CTRL_W0 ((VUINT16 *)0x0508B0) // (16bit, R/W)   : SYS Oscillator Auto Trimming Control register
#define A_SYS_OSC_ATRIM_CTRL_W1 ((VUINT16 *)0x0508B2) // (16bit, R/W)   : SYS Oscillator Auto Trimming Control register
#define A_SYS_OSC_ATRIM_CTRL_B0 ((VUINT8  *)0x0508B0) // (8bit,  R/W)   : SYS Oscillator Auto Trimming Control register
#define A_SYS_OSC_ATRIM_CTRL_B1 ((VUINT8  *)0x0508B1) // (8bit,  R/W)   : SYS Oscillator Auto Trimming Control register
#define A_SYS_OSC_ATRIM_CTRL_B2 ((VUINT8  *)0x0508B2) // (8bit,  R/W)   : SYS Oscillator Auto Trimming Control register
#define A_SYS_OSC_ATRIM_CTRL_B3 ((VUINT8  *)0x0508B3) // (8bit,  R/W)   : SYS Oscillator Auto Trimming Control register
#define A_SYS_OSC_ATRIM75_RSLT_W0 ((VUINT16 *)0x0508B8) // (16bit, R/W)   : SYS Oscillator Auto Trimming (75MHz) Result register
#define A_SYS_OSC_ATRIM75_RSLT_W1 ((VUINT16 *)0x0508BA) // (16bit, R/W)   : SYS Oscillator Auto Trimming (75MHz) Result register
#define A_SYS_OSC_ATRIM75_RSLT_B0 ((VUINT8  *)0x0508B8) // (8bit,  R/W)   : SYS Oscillator Auto Trimming (75MHz) Result register
#define A_SYS_OSC_ATRIM75_RSLT_B1 ((VUINT8  *)0x0508B9) // (8bit,  R/W)   : SYS Oscillator Auto Trimming (75MHz) Result register
#define A_SYS_OSC_ATRIM75_RSLT_B2 ((VUINT8  *)0x0508BA) // (8bit,  R/W)   : SYS Oscillator Auto Trimming (75MHz) Result register
#define A_SYS_OSC_ATRIM75_RSLT_B3 ((VUINT8  *)0x0508BB) // (8bit,  R/W)   : SYS Oscillator Auto Trimming (75MHz) Result register
#define A_SYS_OSC_ATRIM64_RSLT_W0 ((VUINT16 *)0x0508BC) // (16bit, R/W)   : SYS Oscillator Auto Trimming (64kHz) Result register
#define A_SYS_OSC_ATRIM64_RSLT_W1 ((VUINT16 *)0x0508BE) // (16bit, R/W)   : SYS Oscillator Auto Trimming (64kHz) Result register
#define A_SYS_OSC_ATRIM64_RSLT_B0 ((VUINT8  *)0x0508BC) // (8bit,  R/W)   : SYS Oscillator Auto Trimming (64kHz) Result register
#define A_SYS_OSC_ATRIM64_RSLT_B1 ((VUINT8  *)0x0508BD) // (8bit,  R/W)   : SYS Oscillator Auto Trimming (64kHz) Result register
#define A_SYS_OSC_ATRIM64_RSLT_B2 ((VUINT8  *)0x0508BE) // (8bit,  R/W)   : SYS Oscillator Auto Trimming (64kHz) Result register
#define A_SYS_OSC_ATRIM64_RSLT_B3 ((VUINT8  *)0x0508BF) // (8bit,  R/W)   : SYS Oscillator Auto Trimming (64kHz) Result register
#define A_SYS_CLKS_DISABLE_W0   ((VUINT16 *)0x0508C8) // (16bit, R/W)   : SYS disables various clock domains
#define A_SYS_CLKS_DISABLE_W1   ((VUINT16 *)0x0508CA) // (16bit, R/W)   : SYS disables various clock domains
#define A_SYS_CLKS_DISABLE_B0   ((VUINT8  *)0x0508C8) // (8bit,  R/W)   : SYS disables various clock domains
#define A_SYS_CLKS_DISABLE_B1   ((VUINT8  *)0x0508C9) // (8bit,  R/W)   : SYS disables various clock domains
#define A_SYS_CLKS_DISABLE_B2   ((VUINT8  *)0x0508CA) // (8bit,  R/W)   : SYS disables various clock domains
#define A_SYS_CLKS_DISABLE_B3   ((VUINT8  *)0x0508CB) // (8bit,  R/W)   : SYS disables various clock domains

#define A_AFE_DEC_FILT_CFG_W0   ((VUINT16 *)0x051000) // (16bit, R/W)   : AFE DEC_FILT_CFG register
#define A_AFE_DEC_FILT_CFG_W1   ((VUINT16 *)0x051002) // (16bit, R/W)   : AFE DEC_FILT_CFG register
#define A_AFE_DEC_FILT_CFG_B0   ((VUINT8  *)0x051000) // (8bit,  R/W)   : AFE DEC_FILT_CFG register
#define A_AFE_DEC_FILT_CFG_B1   ((VUINT8  *)0x051001) // (8bit,  R/W)   : AFE DEC_FILT_CFG register
#define A_AFE_DEC_FILT_CFG_B2   ((VUINT8  *)0x051002) // (8bit,  R/W)   : AFE DEC_FILT_CFG register
#define A_AFE_DEC_FILT_CFG_B3   ((VUINT8  *)0x051003) // (8bit,  R/W)   : AFE DEC_FILT_CFG register
#define A_AFE_FILT_ACC_START_W0 ((VUINT16 *)0x051004) // (16bit, R/W)   : AFE FILT_ACC_START register
#define A_AFE_FILT_ACC_START_W1 ((VUINT16 *)0x051006) // (16bit, R/W)   : AFE FILT_ACC_START register
#define A_AFE_FILT_ACC_START_B0 ((VUINT8  *)0x051004) // (8bit,  R/W)   : AFE FILT_ACC_START register
#define A_AFE_FILT_ACC_START_B1 ((VUINT8  *)0x051005) // (8bit,  R/W)   : AFE FILT_ACC_START register
#define A_AFE_FILT_ACC_START_B2 ((VUINT8  *)0x051006) // (8bit,  R/W)   : AFE FILT_ACC_START register
#define A_AFE_FILT_ACC_START_B3 ((VUINT8  *)0x051007) // (8bit,  R/W)   : AFE FILT_ACC_START register
#define A_AFE_ADC_MEAS_CONFIG_W0 ((VUINT16 *)0x051008) // (16bit, R/W)   : AFE ADC_MEAS_CONFIG register
#define A_AFE_ADC_MEAS_CONFIG_W1 ((VUINT16 *)0x05100A) // (16bit, R/W)   : AFE ADC_MEAS_CONFIG register
#define A_AFE_ADC_MEAS_CONFIG_B0 ((VUINT8  *)0x051008) // (8bit,  R/W)   : AFE ADC_MEAS_CONFIG register
#define A_AFE_ADC_MEAS_CONFIG_B1 ((VUINT8  *)0x051009) // (8bit,  R/W)   : AFE ADC_MEAS_CONFIG register
#define A_AFE_ADC_MEAS_CONFIG_B2 ((VUINT8  *)0x05100A) // (8bit,  R/W)   : AFE ADC_MEAS_CONFIG register
#define A_AFE_ADC_MEAS_CONFIG_B3 ((VUINT8  *)0x05100B) // (8bit,  R/W)   : AFE ADC_MEAS_CONFIG register
#define A_AFE_LFSR_SEED_W0      ((VUINT16 *)0x05100C) // (16bit, R/W)   : AFE LFSR_SEED register
#define A_AFE_LFSR_SEED_W1      ((VUINT16 *)0x05100E) // (16bit, R/W)   : AFE LFSR_SEED register
#define A_AFE_LFSR_SEED_B0      ((VUINT8  *)0x05100C) // (8bit,  R/W)   : AFE LFSR_SEED register
#define A_AFE_LFSR_SEED_B1      ((VUINT8  *)0x05100D) // (8bit,  R/W)   : AFE LFSR_SEED register
#define A_AFE_LFSR_SEED_B2      ((VUINT8  *)0x05100E) // (8bit,  R/W)   : AFE LFSR_SEED register
#define A_AFE_LFSR_SEED_B3      ((VUINT8  *)0x05100F) // (8bit,  R/W)   : AFE LFSR_SEED register
#define A_AFE_LFSR_MASK_W0      ((VUINT16 *)0x051010) // (16bit, R/W)   : AFE LFSR_MASK register
#define A_AFE_LFSR_MASK_W1      ((VUINT16 *)0x051012) // (16bit, R/W)   : AFE LFSR_MASK register
#define A_AFE_LFSR_MASK_B0      ((VUINT8  *)0x051010) // (8bit,  R/W)   : AFE LFSR_MASK register
#define A_AFE_LFSR_MASK_B1      ((VUINT8  *)0x051011) // (8bit,  R/W)   : AFE LFSR_MASK register
#define A_AFE_LFSR_MASK_B2      ((VUINT8  *)0x051012) // (8bit,  R/W)   : AFE LFSR_MASK register
#define A_AFE_LFSR_MASK_B3      ((VUINT8  *)0x051013) // (8bit,  R/W)   : AFE LFSR_MASK register
#define A_AFE_WF_START_W0       ((VUINT16 *)0x051014) // (16bit, R/W)   : AFE WF_START register
#define A_AFE_WF_START_W1       ((VUINT16 *)0x051016) // (16bit, R/W)   : AFE WF_START register
#define A_AFE_WF_START_B0       ((VUINT8  *)0x051014) // (8bit,  R/W)   : AFE WF_START register
#define A_AFE_WF_START_B1       ((VUINT8  *)0x051015) // (8bit,  R/W)   : AFE WF_START register
#define A_AFE_WF_START_B2       ((VUINT8  *)0x051016) // (8bit,  R/W)   : AFE WF_START register
#define A_AFE_WF_START_B3       ((VUINT8  *)0x051017) // (8bit,  R/W)   : AFE WF_START register
#define A_AFE_WF_CONFIG_W0      ((VUINT16 *)0x051018) // (16bit, R/W)   : AFE WF_CONFIG register
#define A_AFE_WF_CONFIG_W1      ((VUINT16 *)0x05101A) // (16bit, R/W)   : AFE WF_CONFIG register
#define A_AFE_WF_CONFIG_B0      ((VUINT8  *)0x051018) // (8bit,  R/W)   : AFE WF_CONFIG register
#define A_AFE_WF_CONFIG_B1      ((VUINT8  *)0x051019) // (8bit,  R/W)   : AFE WF_CONFIG register
#define A_AFE_WF_CONFIG_B2      ((VUINT8  *)0x05101A) // (8bit,  R/W)   : AFE WF_CONFIG register
#define A_AFE_WF_CONFIG_B3      ((VUINT8  *)0x05101B) // (8bit,  R/W)   : AFE WF_CONFIG register
#define A_AFE_DESC_BASE_ADDR_W0 ((VUINT16 *)0x05101C) // (16bit, R/W)   : AFE DESC_BASE_ADDR register
#define A_AFE_DESC_BASE_ADDR_W1 ((VUINT16 *)0x05101E) // (16bit, R/W)   : AFE DESC_BASE_ADDR register
#define A_AFE_DESC_BASE_ADDR_B0 ((VUINT8  *)0x05101C) // (8bit,  R/W)   : AFE DESC_BASE_ADDR register
#define A_AFE_DESC_BASE_ADDR_B1 ((VUINT8  *)0x05101D) // (8bit,  R/W)   : AFE DESC_BASE_ADDR register
#define A_AFE_DESC_BASE_ADDR_B2 ((VUINT8  *)0x05101E) // (8bit,  R/W)   : AFE DESC_BASE_ADDR register
#define A_AFE_DESC_BASE_ADDR_B3 ((VUINT8  *)0x05101F) // (8bit,  R/W)   : AFE DESC_BASE_ADDR register
#define A_AFE_ELEC_BASE_ADDR_W0 ((VUINT16 *)0x051020) // (16bit, R/W)   : AFE ELEC_BASE_ADDR register
#define A_AFE_ELEC_BASE_ADDR_W1 ((VUINT16 *)0x051022) // (16bit, R/W)   : AFE ELEC_BASE_ADDR register
#define A_AFE_ELEC_BASE_ADDR_B0 ((VUINT8  *)0x051020) // (8bit,  R/W)   : AFE ELEC_BASE_ADDR register
#define A_AFE_ELEC_BASE_ADDR_B1 ((VUINT8  *)0x051021) // (8bit,  R/W)   : AFE ELEC_BASE_ADDR register
#define A_AFE_ELEC_BASE_ADDR_B2 ((VUINT8  *)0x051022) // (8bit,  R/W)   : AFE ELEC_BASE_ADDR register
#define A_AFE_ELEC_BASE_ADDR_B3 ((VUINT8  *)0x051023) // (8bit,  R/W)   : AFE ELEC_BASE_ADDR register
#define A_AFE_PAT_BASE_ADDR_W0  ((VUINT16 *)0x051024) // (16bit, R/W)   : AFE PAT_BASE_ADDR register
#define A_AFE_PAT_BASE_ADDR_W1  ((VUINT16 *)0x051026) // (16bit, R/W)   : AFE PAT_BASE_ADDR register
#define A_AFE_PAT_BASE_ADDR_B0  ((VUINT8  *)0x051024) // (8bit,  R/W)   : AFE PAT_BASE_ADDR register
#define A_AFE_PAT_BASE_ADDR_B1  ((VUINT8  *)0x051025) // (8bit,  R/W)   : AFE PAT_BASE_ADDR register
#define A_AFE_PAT_BASE_ADDR_B2  ((VUINT8  *)0x051026) // (8bit,  R/W)   : AFE PAT_BASE_ADDR register
#define A_AFE_PAT_BASE_ADDR_B3  ((VUINT8  *)0x051027) // (8bit,  R/W)   : AFE PAT_BASE_ADDR register
#define A_AFE_OS_BASE_ADDR_W0   ((VUINT16 *)0x051028) // (16bit, R/W)   : AFE OS_BASE_ADDR register
#define A_AFE_OS_BASE_ADDR_W1   ((VUINT16 *)0x05102A) // (16bit, R/W)   : AFE OS_BASE_ADDR register
#define A_AFE_OS_BASE_ADDR_B0   ((VUINT8  *)0x051028) // (8bit,  R/W)   : AFE OS_BASE_ADDR register
#define A_AFE_OS_BASE_ADDR_B1   ((VUINT8  *)0x051029) // (8bit,  R/W)   : AFE OS_BASE_ADDR register
#define A_AFE_OS_BASE_ADDR_B2   ((VUINT8  *)0x05102A) // (8bit,  R/W)   : AFE OS_BASE_ADDR register
#define A_AFE_OS_BASE_ADDR_B3   ((VUINT8  *)0x05102B) // (8bit,  R/W)   : AFE OS_BASE_ADDR register
#define A_AFE_OS2_BASE_ADDR_W0  ((VUINT16 *)0x05102C) // (16bit, R/W)   : AFE OS2_BASE_ADDR register
#define A_AFE_OS2_BASE_ADDR_W1  ((VUINT16 *)0x05102E) // (16bit, R/W)   : AFE OS2_BASE_ADDR register
#define A_AFE_OS2_BASE_ADDR_B0  ((VUINT8  *)0x05102C) // (8bit,  R/W)   : AFE OS2_BASE_ADDR register
#define A_AFE_OS2_BASE_ADDR_B1  ((VUINT8  *)0x05102D) // (8bit,  R/W)   : AFE OS2_BASE_ADDR register
#define A_AFE_OS2_BASE_ADDR_B2  ((VUINT8  *)0x05102E) // (8bit,  R/W)   : AFE OS2_BASE_ADDR register
#define A_AFE_OS2_BASE_ADDR_B3  ((VUINT8  *)0x05102F) // (8bit,  R/W)   : AFE OS2_BASE_ADDR register
#define A_AFE_MISC_BASE_ADDR_W0 ((VUINT16 *)0x051030) // (16bit, R/W)   : AFE MISC_BASE_ADDR register
#define A_AFE_MISC_BASE_ADDR_W1 ((VUINT16 *)0x051032) // (16bit, R/W)   : AFE MISC_BASE_ADDR register
#define A_AFE_MISC_BASE_ADDR_B0 ((VUINT8  *)0x051030) // (8bit,  R/W)   : AFE MISC_BASE_ADDR register
#define A_AFE_MISC_BASE_ADDR_B1 ((VUINT8  *)0x051031) // (8bit,  R/W)   : AFE MISC_BASE_ADDR register
#define A_AFE_MISC_BASE_ADDR_B2 ((VUINT8  *)0x051032) // (8bit,  R/W)   : AFE MISC_BASE_ADDR register
#define A_AFE_MISC_BASE_ADDR_B3 ((VUINT8  *)0x051033) // (8bit,  R/W)   : AFE MISC_BASE_ADDR register
#define A_AFE_RSLT_BASE_ADDR_W0 ((VUINT16 *)0x051034) // (16bit, R/W)   : AFE RSLT_BASE_ADDR register
#define A_AFE_RSLT_BASE_ADDR_W1 ((VUINT16 *)0x051036) // (16bit, R/W)   : AFE RSLT_BASE_ADDR register
#define A_AFE_RSLT_BASE_ADDR_B0 ((VUINT8  *)0x051034) // (8bit,  R/W)   : AFE RSLT_BASE_ADDR register
#define A_AFE_RSLT_BASE_ADDR_B1 ((VUINT8  *)0x051035) // (8bit,  R/W)   : AFE RSLT_BASE_ADDR register
#define A_AFE_RSLT_BASE_ADDR_B2 ((VUINT8  *)0x051036) // (8bit,  R/W)   : AFE RSLT_BASE_ADDR register
#define A_AFE_RSLT_BASE_ADDR_B3 ((VUINT8  *)0x051037) // (8bit,  R/W)   : AFE RSLT_BASE_ADDR register
#define A_AFE_RSLT2_BASE_ADDR_W0 ((VUINT16 *)0x051038) // (16bit, R/W)   : AFE RSLT2_BASE_ADDR register
#define A_AFE_RSLT2_BASE_ADDR_W1 ((VUINT16 *)0x05103A) // (16bit, R/W)   : AFE RSLT2_BASE_ADDR register
#define A_AFE_RSLT2_BASE_ADDR_B0 ((VUINT8  *)0x051038) // (8bit,  R/W)   : AFE RSLT2_BASE_ADDR register
#define A_AFE_RSLT2_BASE_ADDR_B1 ((VUINT8  *)0x051039) // (8bit,  R/W)   : AFE RSLT2_BASE_ADDR register
#define A_AFE_RSLT2_BASE_ADDR_B2 ((VUINT8  *)0x05103A) // (8bit,  R/W)   : AFE RSLT2_BASE_ADDR register
#define A_AFE_RSLT2_BASE_ADDR_B3 ((VUINT8  *)0x05103B) // (8bit,  R/W)   : AFE RSLT2_BASE_ADDR register
#define A_AFE_ADC_CONTROL_W0    ((VUINT16 *)0x05103C) // (16bit, R/W)   : AFE ADC_CONTROL register
#define A_AFE_ADC_CONTROL_W1    ((VUINT16 *)0x05103E) // (16bit, R/W)   : AFE ADC_CONTROL register
#define A_AFE_ADC_CONTROL_B0    ((VUINT8  *)0x05103C) // (8bit,  R/W)   : AFE ADC_CONTROL register
#define A_AFE_ADC_CONTROL_B1    ((VUINT8  *)0x05103D) // (8bit,  R/W)   : AFE ADC_CONTROL register
#define A_AFE_ADC_CONTROL_B2    ((VUINT8  *)0x05103E) // (8bit,  R/W)   : AFE ADC_CONTROL register
#define A_AFE_ADC_CONTROL_B3    ((VUINT8  *)0x05103F) // (8bit,  R/W)   : AFE ADC_CONTROL register
#define A_AFE_ADC_RESULT0_W0    ((VUINT16 *)0x051040) // (16bit, R)     : AFE ADC_RESULT0 register
#define A_AFE_ADC_RESULT0_W1    ((VUINT16 *)0x051042) // (16bit, R)     : AFE ADC_RESULT0 register
#define A_AFE_ADC_RESULT0_B0    ((VUINT8  *)0x051040) // (8bit,  R)     : AFE ADC_RESULT0 register
#define A_AFE_ADC_RESULT0_B1    ((VUINT8  *)0x051041) // (8bit,  R)     : AFE ADC_RESULT0 register
#define A_AFE_ADC_RESULT0_B2    ((VUINT8  *)0x051042) // (8bit,  R)     : AFE ADC_RESULT0 register
#define A_AFE_ADC_RESULT0_B3    ((VUINT8  *)0x051043) // (8bit,  R)     : AFE ADC_RESULT0 register
#define A_AFE_ADC_RESULT1_W0    ((VUINT16 *)0x051044) // (16bit, R)     : AFE ADC_RESULT1 register
#define A_AFE_ADC_RESULT1_W1    ((VUINT16 *)0x051046) // (16bit, R)     : AFE ADC_RESULT1 register
#define A_AFE_ADC_RESULT1_B0    ((VUINT8  *)0x051044) // (8bit,  R)     : AFE ADC_RESULT1 register
#define A_AFE_ADC_RESULT1_B1    ((VUINT8  *)0x051045) // (8bit,  R)     : AFE ADC_RESULT1 register
#define A_AFE_ADC_RESULT1_B2    ((VUINT8  *)0x051046) // (8bit,  R)     : AFE ADC_RESULT1 register
#define A_AFE_ADC_RESULT1_B3    ((VUINT8  *)0x051047) // (8bit,  R)     : AFE ADC_RESULT1 register
#define A_AFE_ADC_RESULT2_W0    ((VUINT16 *)0x051048) // (16bit, R)     : AFE ADC_RESULT2 register
#define A_AFE_ADC_RESULT2_W1    ((VUINT16 *)0x05104A) // (16bit, R)     : AFE ADC_RESULT2 register
#define A_AFE_ADC_RESULT2_B0    ((VUINT8  *)0x051048) // (8bit,  R)     : AFE ADC_RESULT2 register
#define A_AFE_ADC_RESULT2_B1    ((VUINT8  *)0x051049) // (8bit,  R)     : AFE ADC_RESULT2 register
#define A_AFE_ADC_RESULT2_B2    ((VUINT8  *)0x05104A) // (8bit,  R)     : AFE ADC_RESULT2 register
#define A_AFE_ADC_RESULT2_B3    ((VUINT8  *)0x05104B) // (8bit,  R)     : AFE ADC_RESULT2 register
#define A_AFE_ADC_RESULT3_W0    ((VUINT16 *)0x05104C) // (16bit, R)     : AFE ADC_RESULT3 register
#define A_AFE_ADC_RESULT3_W1    ((VUINT16 *)0x05104E) // (16bit, R)     : AFE ADC_RESULT3 register
#define A_AFE_ADC_RESULT3_B0    ((VUINT8  *)0x05104C) // (8bit,  R)     : AFE ADC_RESULT3 register
#define A_AFE_ADC_RESULT3_B1    ((VUINT8  *)0x05104D) // (8bit,  R)     : AFE ADC_RESULT3 register
#define A_AFE_ADC_RESULT3_B2    ((VUINT8  *)0x05104E) // (8bit,  R)     : AFE ADC_RESULT3 register
#define A_AFE_ADC_RESULT3_B3    ((VUINT8  *)0x05104F) // (8bit,  R)     : AFE ADC_RESULT3 register
#define A_AFE_ADC_RESULT4_W0    ((VUINT16 *)0x051050) // (16bit, R)     : AFE ADC_RESULT4 register
#define A_AFE_ADC_RESULT4_W1    ((VUINT16 *)0x051052) // (16bit, R)     : AFE ADC_RESULT4 register
#define A_AFE_ADC_RESULT4_B0    ((VUINT8  *)0x051050) // (8bit,  R)     : AFE ADC_RESULT4 register
#define A_AFE_ADC_RESULT4_B1    ((VUINT8  *)0x051051) // (8bit,  R)     : AFE ADC_RESULT4 register
#define A_AFE_ADC_RESULT4_B2    ((VUINT8  *)0x051052) // (8bit,  R)     : AFE ADC_RESULT4 register
#define A_AFE_ADC_RESULT4_B3    ((VUINT8  *)0x051053) // (8bit,  R)     : AFE ADC_RESULT4 register
#define A_AFE_ADC_RESULT5_W0    ((VUINT16 *)0x051054) // (16bit, R)     : AFE ADC_RESULT5 register
#define A_AFE_ADC_RESULT5_W1    ((VUINT16 *)0x051056) // (16bit, R)     : AFE ADC_RESULT5 register
#define A_AFE_ADC_RESULT5_B0    ((VUINT8  *)0x051054) // (8bit,  R)     : AFE ADC_RESULT5 register
#define A_AFE_ADC_RESULT5_B1    ((VUINT8  *)0x051055) // (8bit,  R)     : AFE ADC_RESULT5 register
#define A_AFE_ADC_RESULT5_B2    ((VUINT8  *)0x051056) // (8bit,  R)     : AFE ADC_RESULT5 register
#define A_AFE_ADC_RESULT5_B3    ((VUINT8  *)0x051057) // (8bit,  R)     : AFE ADC_RESULT5 register
#define A_AFE_ADC_RESULT6_W0    ((VUINT16 *)0x051058) // (16bit, R)     : AFE ADC_RESULT6 register
#define A_AFE_ADC_RESULT6_W1    ((VUINT16 *)0x05105A) // (16bit, R)     : AFE ADC_RESULT6 register
#define A_AFE_ADC_RESULT6_B0    ((VUINT8  *)0x051058) // (8bit,  R)     : AFE ADC_RESULT6 register
#define A_AFE_ADC_RESULT6_B1    ((VUINT8  *)0x051059) // (8bit,  R)     : AFE ADC_RESULT6 register
#define A_AFE_ADC_RESULT6_B2    ((VUINT8  *)0x05105A) // (8bit,  R)     : AFE ADC_RESULT6 register
#define A_AFE_ADC_RESULT6_B3    ((VUINT8  *)0x05105B) // (8bit,  R)     : AFE ADC_RESULT6 register
#define A_AFE_ADC_RESULT7_W0    ((VUINT16 *)0x05105C) // (16bit, R)     : AFE ADC_RESULT7 register
#define A_AFE_ADC_RESULT7_W1    ((VUINT16 *)0x05105E) // (16bit, R)     : AFE ADC_RESULT7 register
#define A_AFE_ADC_RESULT7_B0    ((VUINT8  *)0x05105C) // (8bit,  R)     : AFE ADC_RESULT7 register
#define A_AFE_ADC_RESULT7_B1    ((VUINT8  *)0x05105D) // (8bit,  R)     : AFE ADC_RESULT7 register
#define A_AFE_ADC_RESULT7_B2    ((VUINT8  *)0x05105E) // (8bit,  R)     : AFE ADC_RESULT7 register
#define A_AFE_ADC_RESULT7_B3    ((VUINT8  *)0x05105F) // (8bit,  R)     : AFE ADC_RESULT7 register
#define A_AFE_IDX_STATUS_W0     ((VUINT16 *)0x051060) // (16bit, R)     : AFE IDX_STATUS register
#define A_AFE_IDX_STATUS_W1     ((VUINT16 *)0x051062) // (16bit, R)     : AFE IDX_STATUS register
#define A_AFE_IDX_STATUS_B0     ((VUINT8  *)0x051060) // (8bit,  R)     : AFE IDX_STATUS register
#define A_AFE_IDX_STATUS_B1     ((VUINT8  *)0x051061) // (8bit,  R)     : AFE IDX_STATUS register
#define A_AFE_IDX_STATUS_B2     ((VUINT8  *)0x051062) // (8bit,  R)     : AFE IDX_STATUS register
#define A_AFE_IDX_STATUS_B3     ((VUINT8  *)0x051063) // (8bit,  R)     : AFE IDX_STATUS register
#define A_AFE_E_SEL_SHIFT0_W0   ((VUINT16 *)0x051080) // (16bit, R/W)   : AFE E_SEL_SHIFT0 register
#define A_AFE_E_SEL_SHIFT0_W1   ((VUINT16 *)0x051082) // (16bit, R/W)   : AFE E_SEL_SHIFT0 register
#define A_AFE_E_SEL_SHIFT0_B0   ((VUINT8  *)0x051080) // (8bit,  R/W)   : AFE E_SEL_SHIFT0 register
#define A_AFE_E_SEL_SHIFT0_B1   ((VUINT8  *)0x051081) // (8bit,  R/W)   : AFE E_SEL_SHIFT0 register
#define A_AFE_E_SEL_SHIFT0_B2   ((VUINT8  *)0x051082) // (8bit,  R/W)   : AFE E_SEL_SHIFT0 register
#define A_AFE_E_SEL_SHIFT0_B3   ((VUINT8  *)0x051083) // (8bit,  R/W)   : AFE E_SEL_SHIFT0 register
#define A_AFE_E_SEL_SHIFT1_W0   ((VUINT16 *)0x051084) // (16bit, R/W)   : AFE E_SEL_SHIFT1 register
#define A_AFE_E_SEL_SHIFT1_W1   ((VUINT16 *)0x051086) // (16bit, R/W)   : AFE E_SEL_SHIFT1 register
#define A_AFE_E_SEL_SHIFT1_B0   ((VUINT8  *)0x051084) // (8bit,  R/W)   : AFE E_SEL_SHIFT1 register
#define A_AFE_E_SEL_SHIFT1_B1   ((VUINT8  *)0x051085) // (8bit,  R/W)   : AFE E_SEL_SHIFT1 register
#define A_AFE_E_SEL_SHIFT1_B2   ((VUINT8  *)0x051086) // (8bit,  R/W)   : AFE E_SEL_SHIFT1 register
#define A_AFE_E_SEL_SHIFT1_B3   ((VUINT8  *)0x051087) // (8bit,  R/W)   : AFE E_SEL_SHIFT1 register
#define A_AFE_E_SEL_SHIFT2_W0   ((VUINT16 *)0x051088) // (16bit, R/W)   : AFE E_SEL_SHIFT2 register
#define A_AFE_E_SEL_SHIFT2_W1   ((VUINT16 *)0x05108A) // (16bit, R/W)   : AFE E_SEL_SHIFT2 register
#define A_AFE_E_SEL_SHIFT2_B0   ((VUINT8  *)0x051088) // (8bit,  R/W)   : AFE E_SEL_SHIFT2 register
#define A_AFE_E_SEL_SHIFT2_B1   ((VUINT8  *)0x051089) // (8bit,  R/W)   : AFE E_SEL_SHIFT2 register
#define A_AFE_E_SEL_SHIFT2_B2   ((VUINT8  *)0x05108A) // (8bit,  R/W)   : AFE E_SEL_SHIFT2 register
#define A_AFE_E_SEL_SHIFT2_B3   ((VUINT8  *)0x05108B) // (8bit,  R/W)   : AFE E_SEL_SHIFT2 register
#define A_AFE_E_SEL_SHIFT3_W0   ((VUINT16 *)0x05108C) // (16bit, R/W)   : AFE E_SEL_SHIFT3 register
#define A_AFE_E_SEL_SHIFT3_W1   ((VUINT16 *)0x05108E) // (16bit, R/W)   : AFE E_SEL_SHIFT3 register
#define A_AFE_E_SEL_SHIFT3_B0   ((VUINT8  *)0x05108C) // (8bit,  R/W)   : AFE E_SEL_SHIFT3 register
#define A_AFE_E_SEL_SHIFT3_B1   ((VUINT8  *)0x05108D) // (8bit,  R/W)   : AFE E_SEL_SHIFT3 register
#define A_AFE_E_SEL_SHIFT3_B2   ((VUINT8  *)0x05108E) // (8bit,  R/W)   : AFE E_SEL_SHIFT3 register
#define A_AFE_E_SEL_SHIFT3_B3   ((VUINT8  *)0x05108F) // (8bit,  R/W)   : AFE E_SEL_SHIFT3 register
#define A_AFE_E_SEL_SHIFT4_W0   ((VUINT16 *)0x051090) // (16bit, R/W)   : AFE E_SEL_SHIFT4 register
#define A_AFE_E_SEL_SHIFT4_W1   ((VUINT16 *)0x051092) // (16bit, R/W)   : AFE E_SEL_SHIFT4 register
#define A_AFE_E_SEL_SHIFT4_B0   ((VUINT8  *)0x051090) // (8bit,  R/W)   : AFE E_SEL_SHIFT4 register
#define A_AFE_E_SEL_SHIFT4_B1   ((VUINT8  *)0x051091) // (8bit,  R/W)   : AFE E_SEL_SHIFT4 register
#define A_AFE_E_SEL_SHIFT4_B2   ((VUINT8  *)0x051092) // (8bit,  R/W)   : AFE E_SEL_SHIFT4 register
#define A_AFE_E_SEL_SHIFT4_B3   ((VUINT8  *)0x051093) // (8bit,  R/W)   : AFE E_SEL_SHIFT4 register
#define A_AFE_E_SEL_SHIFT5_W0   ((VUINT16 *)0x051094) // (16bit, R/W)   : AFE E_SEL_SHIFT5 register
#define A_AFE_E_SEL_SHIFT5_W1   ((VUINT16 *)0x051096) // (16bit, R/W)   : AFE E_SEL_SHIFT5 register
#define A_AFE_E_SEL_SHIFT5_B0   ((VUINT8  *)0x051094) // (8bit,  R/W)   : AFE E_SEL_SHIFT5 register
#define A_AFE_E_SEL_SHIFT5_B1   ((VUINT8  *)0x051095) // (8bit,  R/W)   : AFE E_SEL_SHIFT5 register
#define A_AFE_E_SEL_SHIFT5_B2   ((VUINT8  *)0x051096) // (8bit,  R/W)   : AFE E_SEL_SHIFT5 register
#define A_AFE_E_SEL_SHIFT5_B3   ((VUINT8  *)0x051097) // (8bit,  R/W)   : AFE E_SEL_SHIFT5 register
#define A_AFE_CFG_SHIFT_W0      ((VUINT16 *)0x051098) // (16bit, R/W)   : AFE CFG_SHIFT register
#define A_AFE_CFG_SHIFT_W1      ((VUINT16 *)0x05109A) // (16bit, R/W)   : AFE CFG_SHIFT register
#define A_AFE_CFG_SHIFT_B0      ((VUINT8  *)0x051098) // (8bit,  R/W)   : AFE CFG_SHIFT register
#define A_AFE_CFG_SHIFT_B1      ((VUINT8  *)0x051099) // (8bit,  R/W)   : AFE CFG_SHIFT register
#define A_AFE_CFG_SHIFT_B2      ((VUINT8  *)0x05109A) // (8bit,  R/W)   : AFE CFG_SHIFT register
#define A_AFE_CFG_SHIFT_B3      ((VUINT8  *)0x05109B) // (8bit,  R/W)   : AFE CFG_SHIFT register
#define A_AFE_CFG_SHIFT2_W0     ((VUINT16 *)0x05109C) // (16bit, R/W)   : AFE CFG_SHIFT2 register
#define A_AFE_CFG_SHIFT2_W1     ((VUINT16 *)0x05109E) // (16bit, R/W)   : AFE CFG_SHIFT2 register
#define A_AFE_CFG_SHIFT2_B0     ((VUINT8  *)0x05109C) // (8bit,  R/W)   : AFE CFG_SHIFT2 register
#define A_AFE_CFG_SHIFT2_B1     ((VUINT8  *)0x05109D) // (8bit,  R/W)   : AFE CFG_SHIFT2 register
#define A_AFE_CFG_SHIFT2_B2     ((VUINT8  *)0x05109E) // (8bit,  R/W)   : AFE CFG_SHIFT2 register
#define A_AFE_CFG_SHIFT2_B3     ((VUINT8  *)0x05109F) // (8bit,  R/W)   : AFE CFG_SHIFT2 register
#define A_AFE_RF_ADDR_W0        ((VUINT16 *)0x0511FC) // (16bit, R)     : AFE RF_ADDR register
#define A_AFE_RF_ADDR_W1        ((VUINT16 *)0x0511FE) // (16bit, R)     : AFE RF_ADDR register
#define A_AFE_RF_ADDR_B0        ((VUINT8  *)0x0511FC) // (8bit,  R)     : AFE RF_ADDR register
#define A_AFE_RF_ADDR_B1        ((VUINT8  *)0x0511FD) // (8bit,  R)     : AFE RF_ADDR register
#define A_AFE_RF_ADDR_B2        ((VUINT8  *)0x0511FE) // (8bit,  R)     : AFE RF_ADDR register
#define A_AFE_RF_ADDR_B3        ((VUINT8  *)0x0511FF) // (8bit,  R)     : AFE RF_ADDR register
#define A_AFE_RF_DATA_BASE_W0   ((VUINT16 *)0x051200) // (16bit, R/W)   : AFE RF DATA BASE 
#define A_AFE_RF_DATA_BASE_W1   ((VUINT16 *)0x051202) // (16bit, R/W)   : AFE RF DATA BASE 
#define A_AFE_RF_DATA_BASE_B0   ((VUINT8  *)0x051200) // (8bit,  R/W)   : AFE RF DATA BASE 
#define A_AFE_RF_DATA_BASE_B1   ((VUINT8  *)0x051201) // (8bit,  R/W)   : AFE RF DATA BASE 
#define A_AFE_RF_DATA_BASE_B2   ((VUINT8  *)0x051202) // (8bit,  R/W)   : AFE RF DATA BASE 
#define A_AFE_RF_DATA_BASE_B3   ((VUINT8  *)0x051203) // (8bit,  R/W)   : AFE RF DATA BASE 

#define A_DP_COMP_BASE_ADDR_W0  ((VUINT16 *)0x051800) // (16bit, R/W)     : Dot Product Comp Base Address register
#define A_DP_COMP_BASE_ADDR_W1  ((VUINT16 *)0x051802) // (16bit, R/W)     : Dot Product Comp Base Address register
#define A_DP_COMP_BASE_ADDR_B0  ((VUINT8  *)0x051800) // (8bit,  R/W)     : Dot Product Comp Base Address register
#define A_DP_COMP_BASE_ADDR_B1  ((VUINT8  *)0x051801) // (8bit,  R/W)     : Dot Product Comp Base Address register
#define A_DP_COMP_BASE_ADDR_B2  ((VUINT8  *)0x051802) // (8bit,  R/W)     : Dot Product Comp Base Address register
#define A_DP_COMP_BASE_ADDR_B3  ((VUINT8  *)0x051803) // (8bit,  R/W)     : Dot Product Comp Base Address register
#define A_DP_OMTRX_BASE_ADDR_W0 ((VUINT16 *)0x051804) // (16bit, R/W)     : Dot Product Orthogonal Matrix Base Address register
#define A_DP_OMTRX_BASE_ADDR_W1 ((VUINT16 *)0x051806) // (16bit, R/W)     : Dot Product Orthogonal Matrix Base Address register
#define A_DP_OMTRX_BASE_ADDR_B0 ((VUINT8  *)0x051804) // (8bit,  R/W)     : Dot Product Orthogonal Matrix Base Address register
#define A_DP_OMTRX_BASE_ADDR_B1 ((VUINT8  *)0x051805) // (8bit,  R/W)     : Dot Product Orthogonal Matrix Base Address register
#define A_DP_OMTRX_BASE_ADDR_B2 ((VUINT8  *)0x051806) // (8bit,  R/W)     : Dot Product Orthogonal Matrix Base Address register
#define A_DP_OMTRX_BASE_ADDR_B3 ((VUINT8  *)0x051807) // (8bit,  R/W)     : Dot Product Orthogonal Matrix Base Address register
#define A_DP_RSLT_BASE_ADDR_W0  ((VUINT16 *)0x051808) // (16bit, R/W)     : Dot Product Result Base Address register
#define A_DP_RSLT_BASE_ADDR_W1  ((VUINT16 *)0x05180A) // (16bit, R/W)     : Dot Product Result Base Address register
#define A_DP_RSLT_BASE_ADDR_B0  ((VUINT8  *)0x051808) // (8bit,  R/W)     : Dot Product Result Base Address register
#define A_DP_RSLT_BASE_ADDR_B1  ((VUINT8  *)0x051809) // (8bit,  R/W)     : Dot Product Result Base Address register
#define A_DP_RSLT_BASE_ADDR_B2  ((VUINT8  *)0x05180A) // (8bit,  R/W)     : Dot Product Result Base Address register
#define A_DP_RSLT_BASE_ADDR_B3  ((VUINT8  *)0x05180B) // (8bit,  R/W)     : Dot Product Result Base Address register
#define A_DP_DMUX_BASE_ADDR_W0  ((VUINT16 *)0x05180C) // (16bit, R/W)     : Dot Product De-Multiplexed Base Address register
#define A_DP_DMUX_BASE_ADDR_W1  ((VUINT16 *)0x05180E) // (16bit, R/W)     : Dot Product De-Multiplexed Base Address register
#define A_DP_DMUX_BASE_ADDR_B0  ((VUINT8  *)0x05180C) // (8bit,  R/W)     : Dot Product De-Multiplexed Base Address register
#define A_DP_DMUX_BASE_ADDR_B1  ((VUINT8  *)0x05180D) // (8bit,  R/W)     : Dot Product De-Multiplexed Base Address register
#define A_DP_DMUX_BASE_ADDR_B2  ((VUINT8  *)0x05180E) // (8bit,  R/W)     : Dot Product De-Multiplexed Base Address register
#define A_DP_DMUX_BASE_ADDR_B3  ((VUINT8  *)0x05180F) // (8bit,  R/W)     : Dot Product De-Multiplexed Base Address register
#define A_DP_CONFIG_W0          ((VUINT16 *)0x051810) // (16bit, R/W)     : Dot Product Config register
#define A_DP_CONFIG_W1          ((VUINT16 *)0x051812) // (16bit, R/W)     : Dot Product Config register
#define A_DP_CONFIG_B0          ((VUINT8  *)0x051810) // (8bit,  R/W)     : Dot Product Config register
#define A_DP_CONFIG_B1          ((VUINT8  *)0x051811) // (8bit,  R/W)     : Dot Product Config register
#define A_DP_CONFIG_B2          ((VUINT8  *)0x051812) // (8bit,  R/W)     : Dot Product Config register
#define A_DP_CONFIG_B3          ((VUINT8  *)0x051813) // (8bit,  R/W)     : Dot Product Config register
#define A_DP_STATUS_W0          ((VUINT16 *)0x051814) // (16bit, R/W)     : Dot Product Status register
#define A_DP_STATUS_W1          ((VUINT16 *)0x051816) // (16bit, R/W)     : Dot Product Status register
#define A_DP_STATUS_B0          ((VUINT8  *)0x051814) // (8bit,  R/W)     : Dot Product Status register
#define A_DP_STATUS_B1          ((VUINT8  *)0x051815) // (8bit,  R/W)     : Dot Product Status register
#define A_DP_STATUS_B2          ((VUINT8  *)0x051816) // (8bit,  R/W)     : Dot Product Status register
#define A_DP_STATUS_B3          ((VUINT8  *)0x051817) // (8bit,  R/W)     : Dot Product Status register
#define A_DP_MAX_PRE_DMUX_W0    ((VUINT16 *)0x051820) // (16bit, R)       : Dot Product Max Pre DMux register
#define A_DP_MAX_PRE_DMUX_W1    ((VUINT16 *)0x051822) // (16bit, R)       : Dot Product Max Pre DMux register
#define A_DP_MAX_PRE_DMUX_B0    ((VUINT8  *)0x051820) // (8bit,  R)       : Dot Product Max Pre DMux register
#define A_DP_MAX_PRE_DMUX_B1    ((VUINT8  *)0x051821) // (8bit,  R)       : Dot Product Max Pre DMux register
#define A_DP_MAX_PRE_DMUX_B2    ((VUINT8  *)0x051822) // (8bit,  R)       : Dot Product Max Pre DMux register
#define A_DP_MAX_PRE_DMUX_B3    ((VUINT8  *)0x051823) // (8bit,  R)       : Dot Product Max Pre DMux register
#define A_DP_MIN_PRE_DMUX_W0    ((VUINT16 *)0x051824) // (16bit, R)       : Dot Product Min Pre DMux register
#define A_DP_MIN_PRE_DMUX_W1    ((VUINT16 *)0x051826) // (16bit, R)       : Dot Product Min Pre DMux register
#define A_DP_MIN_PRE_DMUX_B0    ((VUINT8  *)0x051824) // (8bit,  R)       : Dot Product Min Pre DMux register
#define A_DP_MIN_PRE_DMUX_B1    ((VUINT8  *)0x051825) // (8bit,  R)       : Dot Product Min Pre DMux register
#define A_DP_MIN_PRE_DMUX_B2    ((VUINT8  *)0x051826) // (8bit,  R)       : Dot Product Min Pre DMux register
#define A_DP_MIN_PRE_DMUX_B3    ((VUINT8  *)0x051827) // (8bit,  R)       : Dot Product Min Pre DMux register
#define A_DP_MAX_POST_DMUX_W0   ((VUINT16 *)0x051828) // (16bit, R)       : Dot Product Max Post DMux register
#define A_DP_MAX_POST_DMUX_W1   ((VUINT16 *)0x05182A) // (16bit, R)       : Dot Product Max Post DMux register
#define A_DP_MAX_POST_DMUX_B0   ((VUINT8  *)0x051828) // (8bit,  R)       : Dot Product Max Post DMux register
#define A_DP_MAX_POST_DMUX_B1   ((VUINT8  *)0x051829) // (8bit,  R)       : Dot Product Max Post DMux register
#define A_DP_MAX_POST_DMUX_B2   ((VUINT8  *)0x05182A) // (8bit,  R)       : Dot Product Max Post DMux register
#define A_DP_MAX_POST_DMUX_B3   ((VUINT8  *)0x05182B) // (8bit,  R)       : Dot Product Max Post DMux register
#define A_DP_MIN_POST_DMUX_W0   ((VUINT16 *)0x05182C) // (16bit, R)       : Dot Product Min Post DMux register
#define A_DP_MIN_POST_DMUX_W1   ((VUINT16 *)0x05182E) // (16bit, R)       : Dot Product Min Post DMux register
#define A_DP_MIN_POST_DMUX_B0   ((VUINT8  *)0x05182C) // (8bit,  R)       : Dot Product Min Post DMux register
#define A_DP_MIN_POST_DMUX_B1   ((VUINT8  *)0x05182D) // (8bit,  R)       : Dot Product Min Post DMux register
#define A_DP_MIN_POST_DMUX_B2   ((VUINT8  *)0x05182E) // (8bit,  R)       : Dot Product Min Post DMux register
#define A_DP_MIN_POST_DMUX_B3   ((VUINT8  *)0x05182F) // (8bit,  R)       : Dot Product Min Post DMux register

#define A_GPIO_DATA_OUT_W0      ((VUINT16 *)0x052000) // (16bit, R/W)     : GPIO Port output data register
#define A_GPIO_DATA_OUT_W1      ((VUINT16 *)0x052002) // (16bit, R/W)     : GPIO Port output data register
#define A_GPIO_DATA_OUT_B0      ((VUINT8  *)0x052000) // (8bit,  R/W)     : GPIO Port output data register
#define A_GPIO_DATA_OUT_B1      ((VUINT8  *)0x052001) // (8bit,  R/W)     : GPIO Port output data register
#define A_GPIO_DATA_OUT_B2      ((VUINT8  *)0x052002) // (8bit,  R/W)     : GPIO Port output data register
#define A_GPIO_DATA_OUT_B3      ((VUINT8  *)0x052003) // (8bit,  R/W)     : GPIO Port output data register
#define A_GPIO_DATA_IN_W0       ((VUINT16 *)0x052004) // (16bit, R/W)     : GPIO Port input data register
#define A_GPIO_DATA_IN_W1       ((VUINT16 *)0x052006) // (16bit, R/W)     : GPIO Port input data register
#define A_GPIO_DATA_IN_B0       ((VUINT8  *)0x052004) // (8bit,  R/W)     : GPIO Port input data register
#define A_GPIO_DATA_IN_B1       ((VUINT8  *)0x052005) // (8bit,  R/W)     : GPIO Port input data register
#define A_GPIO_DATA_IN_B2       ((VUINT8  *)0x052006) // (8bit,  R/W)     : GPIO Port input data register
#define A_GPIO_DATA_IN_B3       ((VUINT8  *)0x052007) // (8bit,  R/W)     : GPIO Port input data register
#define A_GPIO_IE_W0            ((VUINT16 *)0x052008) // (16bit, R/W)     : GPIO Input enable register
#define A_GPIO_IE_W1            ((VUINT16 *)0x05200A) // (16bit, R/W)     : GPIO Input enable register
#define A_GPIO_IE_B0            ((VUINT8  *)0x052008) // (8bit,  R/W)     : GPIO Input enable register
#define A_GPIO_IE_B1            ((VUINT8  *)0x052009) // (8bit,  R/W)     : GPIO Input enable register
#define A_GPIO_IE_B2            ((VUINT8  *)0x05200A) // (8bit,  R/W)     : GPIO Input enable register
#define A_GPIO_IE_B3            ((VUINT8  *)0x05200B) // (8bit,  R/W)     : GPIO Input enable register
#define A_GPIO_OE_W0            ((VUINT16 *)0x05200C) // (16bit, R/W)     : GPIO output enable register
#define A_GPIO_OE_W1            ((VUINT16 *)0x05200E) // (16bit, R/W)     : GPIO output enable register
#define A_GPIO_OE_B0            ((VUINT8  *)0x05200C) // (8bit,  R/W)     : GPIO output enable register
#define A_GPIO_OE_B1            ((VUINT8  *)0x05200D) // (8bit,  R/W)     : GPIO output enable register
#define A_GPIO_OE_B2            ((VUINT8  *)0x05200E) // (8bit,  R/W)     : GPIO output enable register
#define A_GPIO_OE_B3            ((VUINT8  *)0x05200F) // (8bit,  R/W)     : GPIO output enable register
#define A_GPIO_OD_W0            ((VUINT16 *)0x052010) // (16bit, R/W)     : GPIO open drain enable register
#define A_GPIO_OD_W1            ((VUINT16 *)0x052012) // (16bit, R/W)     : GPIO open drain enable register
#define A_GPIO_OD_B0            ((VUINT8  *)0x052010) // (8bit,  R/W)     : GPIO open drain enable register
#define A_GPIO_OD_B1            ((VUINT8  *)0x052011) // (8bit,  R/W)     : GPIO open drain enable register
#define A_GPIO_OD_B2            ((VUINT8  *)0x052012) // (8bit,  R/W)     : GPIO open drain enable register
#define A_GPIO_OD_B3            ((VUINT8  *)0x052013) // (8bit,  R/W)     : GPIO open drain enable register
#define A_GPIO_PULL_EN_W0       ((VUINT16 *)0x052014) // (16bit, R/W)     : GPIO pull up/down enable register
#define A_GPIO_PULL_EN_W1       ((VUINT16 *)0x052016) // (16bit, R/W)     : GPIO pull up/down enable register
#define A_GPIO_PULL_EN_B0       ((VUINT8  *)0x052014) // (8bit,  R/W)     : GPIO pull up/down enable register
#define A_GPIO_PULL_EN_B1       ((VUINT8  *)0x052015) // (8bit,  R/W)     : GPIO pull up/down enable register
#define A_GPIO_PULL_EN_B2       ((VUINT8  *)0x052016) // (8bit,  R/W)     : GPIO pull up/down enable register
#define A_GPIO_PULL_EN_B3       ((VUINT8  *)0x052017) // (8bit,  R/W)     : GPIO pull up/down enable register
#define A_GPIO_PULL_POL_W0      ((VUINT16 *)0x052018) // (16bit, R/W)     : GPIO pull up/down select register
#define A_GPIO_PULL_POL_W1      ((VUINT16 *)0x05201A) // (16bit, R/W)     : GPIO pull up/down select register
#define A_GPIO_PULL_POL_B0      ((VUINT8  *)0x052018) // (8bit,  R/W)     : GPIO pull up/down select register
#define A_GPIO_PULL_POL_B1      ((VUINT8  *)0x052019) // (8bit,  R/W)     : GPIO pull up/down select register
#define A_GPIO_PULL_POL_B2      ((VUINT8  *)0x05201A) // (8bit,  R/W)     : GPIO pull up/down select register
#define A_GPIO_PULL_POL_B3      ((VUINT8  *)0x05201B) // (8bit,  R/W)     : GPIO pull up/down select register
#define A_GPIO_DIO_DS0_W0       ((VUINT16 *)0x05201C) // (16bit, R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS0_W1       ((VUINT16 *)0x05201E) // (16bit, R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS0_B0       ((VUINT8  *)0x05201C) // (8bit,  R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS0_B1       ((VUINT8  *)0x05201D) // (8bit,  R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS0_B2       ((VUINT8  *)0x05201E) // (8bit,  R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS0_B3       ((VUINT8  *)0x05201F) // (8bit,  R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS1_W0       ((VUINT16 *)0x052020) // (16bit, R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS1_W1       ((VUINT16 *)0x052022) // (16bit, R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS1_B0       ((VUINT8  *)0x052020) // (8bit,  R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS1_B1       ((VUINT8  *)0x052021) // (8bit,  R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS1_B2       ((VUINT8  *)0x052022) // (8bit,  R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_DIO_DS1_B3       ((VUINT8  *)0x052023) // (8bit,  R/W)     : GPIO Digital IO Drive Strength register
#define A_GPIO_ALT_FUNCT_W0     ((VUINT16 *)0x052024) // (16bit, R/W)     : GPIO alternate function enable register
#define A_GPIO_ALT_FUNCT_W1     ((VUINT16 *)0x052026) // (16bit, R/W)     : GPIO alternate function enable register
#define A_GPIO_ALT_FUNCT_B0     ((VUINT8  *)0x052024) // (8bit,  R/W)     : GPIO alternate function enable register
#define A_GPIO_ALT_FUNCT_B1     ((VUINT8  *)0x052025) // (8bit,  R/W)     : GPIO alternate function enable register
#define A_GPIO_ALT_FUNCT_B2     ((VUINT8  *)0x052026) // (8bit,  R/W)     : GPIO alternate function enable register
#define A_GPIO_ALT_FUNCT_B3     ((VUINT8  *)0x052027) // (8bit,  R/W)     : GPIO alternate function enable register
#define A_GPIO_INT_EN_W0        ((VUINT16 *)0x052030) // (16bit, R/W)     : GPIO interrupt enable register
#define A_GPIO_INT_EN_W1        ((VUINT16 *)0x052032) // (16bit, R/W)     : GPIO interrupt enable register
#define A_GPIO_INT_EN_B0        ((VUINT8  *)0x052030) // (8bit,  R/W)     : GPIO interrupt enable register
#define A_GPIO_INT_EN_B1        ((VUINT8  *)0x052031) // (8bit,  R/W)     : GPIO interrupt enable register
#define A_GPIO_INT_EN_B2        ((VUINT8  *)0x052032) // (8bit,  R/W)     : GPIO interrupt enable register
#define A_GPIO_INT_EN_B3        ((VUINT8  *)0x052033) // (8bit,  R/W)     : GPIO interrupt enable register
#define A_GPIO_INT_MASK_W0      ((VUINT16 *)0x052034) // (16bit, R/W)     : GPIO interrupt mask register
#define A_GPIO_INT_MASK_W1      ((VUINT16 *)0x052036) // (16bit, R/W)     : GPIO interrupt mask register
#define A_GPIO_INT_MASK_B0      ((VUINT8  *)0x052034) // (8bit,  R/W)     : GPIO interrupt mask register
#define A_GPIO_INT_MASK_B1      ((VUINT8  *)0x052035) // (8bit,  R/W)     : GPIO interrupt mask register
#define A_GPIO_INT_MASK_B2      ((VUINT8  *)0x052036) // (8bit,  R/W)     : GPIO interrupt mask register
#define A_GPIO_INT_MASK_B3      ((VUINT8  *)0x052037) // (8bit,  R/W)     : GPIO interrupt mask register
#define A_GPIO_INT_TYPE_W0      ((VUINT16 *)0x052038) // (16bit, R/W)     : GPIO interrupt type register
#define A_GPIO_INT_TYPE_W1      ((VUINT16 *)0x05203A) // (16bit, R/W)     : GPIO interrupt type register
#define A_GPIO_INT_TYPE_B0      ((VUINT8  *)0x052038) // (8bit,  R/W)     : GPIO interrupt type register
#define A_GPIO_INT_TYPE_B1      ((VUINT8  *)0x052039) // (8bit,  R/W)     : GPIO interrupt type register
#define A_GPIO_INT_TYPE_B2      ((VUINT8  *)0x05203A) // (8bit,  R/W)     : GPIO interrupt type register
#define A_GPIO_INT_TYPE_B3      ((VUINT8  *)0x05203B) // (8bit,  R/W)     : GPIO interrupt type register
#define A_GPIO_INT_BOTH_EDGE_W0 ((VUINT16 *)0x05203C) // (16bit, R/W)     : GPIO interrupt both edges
#define A_GPIO_INT_BOTH_EDGE_W1 ((VUINT16 *)0x05203E) // (16bit, R/W)     : GPIO interrupt both edges
#define A_GPIO_INT_BOTH_EDGE_B0 ((VUINT8  *)0x05203C) // (8bit,  R/W)     : GPIO interrupt both edges
#define A_GPIO_INT_BOTH_EDGE_B1 ((VUINT8  *)0x05203D) // (8bit,  R/W)     : GPIO interrupt both edges
#define A_GPIO_INT_BOTH_EDGE_B2 ((VUINT8  *)0x05203E) // (8bit,  R/W)     : GPIO interrupt both edges
#define A_GPIO_INT_BOTH_EDGE_B3 ((VUINT8  *)0x05203F) // (8bit,  R/W)     : GPIO interrupt both edges
#define A_GPIO_INT_POL_W0       ((VUINT16 *)0x052040) // (16bit, R/W)     : GPIO interrupt polarity register
#define A_GPIO_INT_POL_W1       ((VUINT16 *)0x052042) // (16bit, R/W)     : GPIO interrupt polarity register
#define A_GPIO_INT_POL_B0       ((VUINT8  *)0x052040) // (8bit,  R/W)     : GPIO interrupt polarity register
#define A_GPIO_INT_POL_B1       ((VUINT8  *)0x052041) // (8bit,  R/W)     : GPIO interrupt polarity register
#define A_GPIO_INT_POL_B2       ((VUINT8  *)0x052042) // (8bit,  R/W)     : GPIO interrupt polarity register
#define A_GPIO_INT_POL_B3       ((VUINT8  *)0x052043) // (8bit,  R/W)     : GPIO interrupt polarity register
#define A_GPIO_INT_MSK_FLGS_W0  ((VUINT16 *)0x052044) // (16bit, R/W)     : GPIO interrupt status register
#define A_GPIO_INT_MSK_FLGS_W1  ((VUINT16 *)0x052046) // (16bit, R/W)     : GPIO interrupt status register
#define A_GPIO_INT_MSK_FLGS_B0  ((VUINT8  *)0x052044) // (8bit,  R/W)     : GPIO interrupt status register
#define A_GPIO_INT_MSK_FLGS_B1  ((VUINT8  *)0x052045) // (8bit,  R/W)     : GPIO interrupt status register
#define A_GPIO_INT_MSK_FLGS_B2  ((VUINT8  *)0x052046) // (8bit,  R/W)     : GPIO interrupt status register
#define A_GPIO_INT_MSK_FLGS_B3  ((VUINT8  *)0x052047) // (8bit,  R/W)     : GPIO interrupt status register
#define A_GPIO_INT_RAW_FLGS_W0  ((VUINT16 *)0x052048) // (16bit, R/W)     : GPIO interrupt raw status register
#define A_GPIO_INT_RAW_FLGS_W1  ((VUINT16 *)0x05204A) // (16bit, R/W)     : GPIO interrupt raw status register
#define A_GPIO_INT_RAW_FLGS_B0  ((VUINT8  *)0x052048) // (8bit,  R/W)     : GPIO interrupt raw status register
#define A_GPIO_INT_RAW_FLGS_B1  ((VUINT8  *)0x052049) // (8bit,  R/W)     : GPIO interrupt raw status register
#define A_GPIO_INT_RAW_FLGS_B2  ((VUINT8  *)0x05204A) // (8bit,  R/W)     : GPIO interrupt raw status register
#define A_GPIO_INT_RAW_FLGS_B3  ((VUINT8  *)0x05204B) // (8bit,  R/W)     : GPIO interrupt raw status register
#define A_GPIO_SYNC_EN_W0       ((VUINT16 *)0x05204C) // (16bit, R/W)     : GPIO sync register
#define A_GPIO_SYNC_EN_W1       ((VUINT16 *)0x05204E) // (16bit, R/W)     : GPIO sync register
#define A_GPIO_SYNC_EN_B0       ((VUINT8  *)0x05204C) // (8bit,  R/W)     : GPIO sync register
#define A_GPIO_SYNC_EN_B1       ((VUINT8  *)0x05204D) // (8bit,  R/W)     : GPIO sync register
#define A_GPIO_SYNC_EN_B2       ((VUINT8  *)0x05204E) // (8bit,  R/W)     : GPIO sync register
#define A_GPIO_SYNC_EN_B3       ((VUINT8  *)0x05204F) // (8bit,  R/W)     : GPIO sync register

#define A_I2C_CTL_W0            ((VUINT16 *)0x052800)  // (16bit, R/W)     : I2C_CTL
#define A_I2C_CTL_W1            ((VUINT16 *)0x052802)  // (16bit, R/W)     : I2C_CTL
#define A_I2C_CTL_B0            ((VUINT8  *)0x052800)  // (8bit,  R/W)     : I2C_CTL
#define A_I2C_CTL_B1            ((VUINT8  *)0x052801)  // (8bit,  R/W)     : I2C_CTL
#define A_I2C_CTL_B2            ((VUINT8  *)0x052802)  // (8bit,  R/W)     : I2C_CTL
#define A_I2C_CTL_B3            ((VUINT8  *)0x052803)  // (8bit,  R/W)     : I2C_CTL
#define A_I2C_SLV_ADDR_W0       ((VUINT16 *)0x052804)  // (16bit, R/W)     : I2C_SLV_ADDR
#define A_I2C_SLV_ADDR_W1       ((VUINT16 *)0x052806)  // (16bit, R/W)     : I2C_SLV_ADDR
#define A_I2C_SLV_ADDR_B0       ((VUINT8  *)0x052804)  // (8bit,  R/W)     : I2C_SLV_ADDR
#define A_I2C_SLV_ADDR_B1       ((VUINT8  *)0x052805)  // (8bit,  R/W)     : I2C_SLV_ADDR
#define A_I2C_SLV_ADDR_B2       ((VUINT8  *)0x052806)  // (8bit,  R/W)     : I2C_SLV_ADDR
#define A_I2C_SLV_ADDR_B3       ((VUINT8  *)0x052807)  // (8bit,  R/W)     : I2C_SLV_ADDR
#define A_I2C_RXD_W0            ((VUINT16 *)0x052808)  // (16bit, R)       : I2C_RXD
#define A_I2C_RXD_W1            ((VUINT16 *)0x05280A)  // (16bit, R)       : I2C_RXD
#define A_I2C_RXD_B0            ((VUINT8  *)0x052808)  // (8bit,  R)       : I2C_RXD
#define A_I2C_RXD_B1            ((VUINT8  *)0x052809)  // (8bit,  R)       : I2C_RXD
#define A_I2C_RXD_B2            ((VUINT8  *)0x05280A)  // (8bit,  R)       : I2C_RXD
#define A_I2C_RXD_B3            ((VUINT8  *)0x05280B)  // (8bit,  R)       : I2C_RXD
#define A_I2C_TXD_W0            ((VUINT16 *)0x05280C)  // (16bit, R/W)     : I2C_TXD
#define A_I2C_TXD_W1            ((VUINT16 *)0x05280E)  // (16bit, R/W)     : I2C_TXD
#define A_I2C_TXD_B0            ((VUINT8  *)0x05280C)  // (8bit,  R/W)     : I2C_TXD
#define A_I2C_TXD_B1            ((VUINT8  *)0x05280D)  // (8bit,  R/W)     : I2C_TXD
#define A_I2C_TXD_B2            ((VUINT8  *)0x05280E)  // (8bit,  R/W)     : I2C_TXD
#define A_I2C_TXD_B3            ((VUINT8  *)0x05280F)  // (8bit,  R/W)     : I2C_TXD
#define A_I2C_FLAG_W0           ((VUINT16 *)0x052810)  // (16bit, R)       : I2C_FLAG
#define A_I2C_FLAG_W1           ((VUINT16 *)0x052812)  // (16bit, R)       : I2C_FLAG
#define A_I2C_FLAG_B0           ((VUINT8  *)0x052810)  // (8bit,  R)       : I2C_FLAG
#define A_I2C_FLAG_B1           ((VUINT8  *)0x052811)  // (8bit,  R)       : I2C_FLAG
#define A_I2C_FLAG_B2           ((VUINT8  *)0x052812)  // (8bit,  R)       : I2C_FLAG
#define A_I2C_FLAG_B3           ((VUINT8  *)0x052813)  // (8bit,  R)       : I2C_FLAG
#define A_I2C_IRQ_MASK_W0       ((VUINT16 *)0x052814)  // (16bit, R/W)     : I2C_FLAG
#define A_I2C_IRQ_MASK_W1       ((VUINT16 *)0x052816)  // (16bit, R/W)     : I2C_FLAG
#define A_I2C_IRQ_MASK_B0       ((VUINT8  *)0x052814)  // (8bit,  R/W)     : I2C_FLAG
#define A_I2C_IRQ_MASK_B1       ((VUINT8  *)0x052815)  // (8bit,  R/W)     : I2C_FLAG
#define A_I2C_IRQ_MASK_B2       ((VUINT8  *)0x052816)  // (8bit,  R/W)     : I2C_FLAG
#define A_I2C_IRQ_MASK_B3       ((VUINT8  *)0x052817)  // (8bit,  R/W)     : I2C_FLAG
#define A_I2C_FLAG_CLR_W0       ((VUINT16 *)0x052818)  // (16bit, R)       : I2C_FLAG_CLR
#define A_I2C_FLAG_CLR_W1       ((VUINT16 *)0x05281a)  // (16bit, R)       : I2C_FLAG_CLR
#define A_I2C_FLAG_CLR_B0       ((VUINT8  *)0x052818)  // (8bit,  R)       : I2C_FLAG_CLR
#define A_I2C_FLAG_CLR_B1       ((VUINT8  *)0x052819)  // (8bit,  R)       : I2C_FLAG_CLR
#define A_I2C_FLAG_CLR_B2       ((VUINT8  *)0x05281a)  // (8bit,  R)       : I2C_FLAG_CLR
#define A_I2C_FLAG_CLR_B3       ((VUINT8  *)0x05281b)  // (8bit,  R)       : I2C_FLAG_CLR
#define A_I2C_MODE_W0           ((VUINT16 *)0x05281c)  // (16bit, R/W)     : I2C_MODE
#define A_I2C_MODE_W1           ((VUINT16 *)0x05281e)  // (16bit, R/W)     : I2C_MODE
#define A_I2C_MODE_B0           ((VUINT8  *)0x05281c)  // (8bit,  R/W)     : I2C_MODE
#define A_I2C_MODE_B1           ((VUINT8  *)0x05281d)  // (8bit,  R/W)     : I2C_MODE
#define A_I2C_MODE_B2           ((VUINT8  *)0x05281e)  // (8bit,  R/W)     : I2C_MODE
#define A_I2C_MODE_B3           ((VUINT8  *)0x05281f)  // (8bit,  R/W)     : I2C_MODE
#define A_I2C_ALT_ADDR_W0       ((VUINT16 *)0x052820)  // (16bit, R/W)     : I2C_ALT_ADDR
#define A_I2C_ALT_ADDR_W1       ((VUINT16 *)0x052822)  // (16bit, R/W)     : I2C_ALT_ADDR
#define A_I2C_ALT_ADDR_B0       ((VUINT8  *)0x052820)  // (8bit,  R/W)     : I2C_ALT_ADDR
#define A_I2C_ALT_ADDR_B1       ((VUINT8  *)0x052821)  // (8bit,  R/W)     : I2C_ALT_ADDR
#define A_I2C_ALT_ADDR_B2       ((VUINT8  *)0x052822)  // (8bit,  R/W)     : I2C_ALT_ADDR
#define A_I2C_ALT_ADDR_B3       ((VUINT8  *)0x052823)  // (8bit,  R/W)     : I2C_ALT_ADDR
#define A_I2C_IRQ_QUEUE_W0      ((VUINT16 *)0x052824)  // (16bit, R/W)     : I2C_IRQ_QUEUE
#define A_I2C_IRQ_QUEUE_W1      ((VUINT16 *)0x052826)  // (16bit, R/W)     : I2C_IRQ_QUEUE
#define A_I2C_IRQ_QUEUE_B0      ((VUINT8  *)0x052824)  // (8bit,  R/W)     : I2C_IRQ_QUEUE
#define A_I2C_IRQ_QUEUE_B1      ((VUINT8  *)0x052825)  // (8bit,  R/W)     : I2C_IRQ_QUEUE
#define A_I2C_IRQ_QUEUE_B2      ((VUINT8  *)0x052826)  // (8bit,  R/W)     : I2C_IRQ_QUEUE
#define A_I2C_IRQ_QUEUE_B3      ((VUINT8  *)0x052827)  // (8bit,  R/W)     : I2C_IRQ_QUEUE

#define A_PWM_TMR0_VAL0_W0      ((VUINT16 *)0x053000)  // (16bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR0_VAL0_W1      ((VUINT16 *)0x053002)  // (16bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR0_VAL0_B0      ((VUINT8  *)0x053000)  // ( 8bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR0_VAL0_B1      ((VUINT8  *)0x053001)  // ( 8bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR0_VAL0_B2      ((VUINT8  *)0x053002)  // ( 8bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR0_VAL0_B3      ((VUINT8  *)0x053003)  // ( 8bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR0_VAL1_W0      ((VUINT16 *)0x053004)  // (16bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR0_VAL1_W1      ((VUINT16 *)0x053006)  // (16bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR0_VAL1_B0      ((VUINT8  *)0x053004)  // ( 8bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR0_VAL1_B1      ((VUINT8  *)0x053005)  // ( 8bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR0_VAL1_B2      ((VUINT8  *)0x053006)  // ( 8bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR0_VAL1_B3      ((VUINT8  *)0x053007)  // ( 8bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR0_COUNT_W0     ((VUINT16 *)0x053008)  // (16bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR0_COUNT_W1     ((VUINT16 *)0x05300A)  // (16bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR0_COUNT_B0     ((VUINT8  *)0x053008)  // ( 8bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR0_COUNT_B1     ((VUINT8  *)0x053009)  // ( 8bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR0_COUNT_B2     ((VUINT8  *)0x05300A)  // ( 8bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR0_COUNT_B3     ((VUINT8  *)0x05300B)  // ( 8bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR0_CTL_W0       ((VUINT16 *)0x05300C)  // (16bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR0_CTL_W1       ((VUINT16 *)0x05300E)  // (16bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR0_CTL_B0       ((VUINT8  *)0x05300C)  // ( 8bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR0_CTL_B1       ((VUINT8  *)0x05300D)  // ( 8bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR0_CTL_B2       ((VUINT8  *)0x05300E)  // ( 8bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR0_CTL_B3       ((VUINT8  *)0x05300F)  // ( 8bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR0_EOI_W0       ((VUINT16 *)0x053010)  // (16bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR0_EOI_W1       ((VUINT16 *)0x053012)  // (16bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR0_EOI_B0       ((VUINT8  *)0x053010)  // ( 8bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR0_EOI_B1       ((VUINT8  *)0x053011)  // ( 8bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR0_EOI_B2       ((VUINT8  *)0x053012)  // ( 8bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR0_EOI_B3       ((VUINT8  *)0x053013)  // ( 8bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR0_IS_W0        ((VUINT16 *)0x053014)  // (16bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR0_IS_W1        ((VUINT16 *)0x053016)  // (16bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR0_IS_B0        ((VUINT8  *)0x053014)  // ( 8bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR0_IS_B1        ((VUINT8  *)0x053015)  // ( 8bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR0_IS_B2        ((VUINT8  *)0x053016)  // ( 8bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR0_IS_B3        ((VUINT8  *)0x053017)  // ( 8bit, R/W) : PWM TIMER interrupt status register

#define A_PWM_TMR1_VAL0_W0      ((VUINT16 *)0x053020)  // (16bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR1_VAL0_W1      ((VUINT16 *)0x053022)  // (16bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR1_VAL0_B0      ((VUINT8  *)0x053020)  // ( 8bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR1_VAL0_B1      ((VUINT8  *)0x053021)  // ( 8bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR1_VAL0_B2      ((VUINT8  *)0x053022)  // ( 8bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR1_VAL0_B3      ((VUINT8  *)0x053023)  // ( 8bit, R/W) : PWM TIMER VAL0 register
#define A_PWM_TMR1_VAL1_W0      ((VUINT16 *)0x053024)  // (16bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR1_VAL1_W1      ((VUINT16 *)0x053026)  // (16bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR1_VAL1_B0      ((VUINT8  *)0x053024)  // ( 8bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR1_VAL1_B1      ((VUINT8  *)0x053025)  // ( 8bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR1_VAL1_B2      ((VUINT8  *)0x053026)  // ( 8bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR1_VAL1_B3      ((VUINT8  *)0x053027)  // ( 8bit, R/W) : PWM TIMER VAL1 register
#define A_PWM_TMR1_COUNT_W0     ((VUINT16 *)0x053028)  // (16bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR1_COUNT_W1     ((VUINT16 *)0x05302A)  // (16bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR1_COUNT_B0     ((VUINT8  *)0x053028)  // ( 8bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR1_COUNT_B1     ((VUINT8  *)0x053029)  // ( 8bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR1_COUNT_B2     ((VUINT8  *)0x05302A)  // ( 8bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR1_COUNT_B3     ((VUINT8  *)0x05302B)  // ( 8bit, R/W) : PWM TIMER COUNT register
#define A_PWM_TMR1_CTL_W0       ((VUINT16 *)0x05302C)  // (16bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR1_CTL_W1       ((VUINT16 *)0x05302E)  // (16bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR1_CTL_B0       ((VUINT8  *)0x05302C)  // ( 8bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR1_CTL_B1       ((VUINT8  *)0x05302D)  // ( 8bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR1_CTL_B2       ((VUINT8  *)0x05302E)  // ( 8bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR1_CTL_B3       ((VUINT8  *)0x05302F)  // ( 8bit, R/W) : PWM TIMER CONTROL register
#define A_PWM_TMR1_EOI_W0       ((VUINT16 *)0x053030)  // (16bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR1_EOI_W1       ((VUINT16 *)0x053032)  // (16bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR1_EOI_B0       ((VUINT8  *)0x053030)  // ( 8bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR1_EOI_B1       ((VUINT8  *)0x053031)  // ( 8bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR1_EOI_B2       ((VUINT8  *)0x053032)  // ( 8bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR1_EOI_B3       ((VUINT8  *)0x053033)  // ( 8bit, R/W) : PWM TIMER end of interrupt register
#define A_PWM_TMR1_IS_W0        ((VUINT16 *)0x053034)  // (16bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR1_IS_W1        ((VUINT16 *)0x053036)  // (16bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR1_IS_B0        ((VUINT8  *)0x053034)  // ( 8bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR1_IS_B1        ((VUINT8  *)0x053035)  // ( 8bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR1_IS_B2        ((VUINT8  *)0x053036)  // ( 8bit, R/W) : PWM TIMER interrupt status register
#define A_PWM_TMR1_IS_B3        ((VUINT8  *)0x053037)  // ( 8bit, R/W) : PWM TIMER interrupt status register
#define A_PWM234_CTL_W0         ((VUINT16 *)0x053040) // PWM TIMER234 control
#define A_PWM234_CTL_W1         ((VUINT16 *)0x053042) // PWM TIMER234 control
#define A_PWM234_CTL_B0         ((VUINT8  *)0x053040) // PWM TIMER234 control
#define A_PWM234_CTL_B1         ((VUINT8  *)0x053041) // PWM TIMER234 control
#define A_PWM234_CTL_B2         ((VUINT8  *)0x053042) // PWM TIMER234 control
#define A_PWM234_CTL_B3         ((VUINT8  *)0x053043) // PWM TIMER234 control
#define A_PWM234_IRQ_FLAG_W0    ((VUINT16 *)0x053044) // PWM TIMER234 irq flags
#define A_PWM234_IRQ_FLAG_W1    ((VUINT16 *)0x053046) // PWM TIMER234 irq flags
#define A_PWM234_IRQ_FLAG_B0    ((VUINT8  *)0x053044) // PWM TIMER234 irq flags
#define A_PWM234_IRQ_FLAG_B1    ((VUINT8  *)0x053045) // PWM TIMER234 irq flags
#define A_PWM234_IRQ_FLAG_B2    ((VUINT8  *)0x053046) // PWM TIMER234 irq flags
#define A_PWM234_IRQ_FLAG_B3    ((VUINT8  *)0x053047) // PWM TIMER234 irq flags
#define A_PWM234_CNTR_VAL_W0    ((VUINT16 *)0x053048) // PWM TIMER234 counter value
#define A_PWM234_CNTR_VAL_W1    ((VUINT16 *)0x05304a) // PWM TIMER234 counter value
#define A_PWM234_CNTR_VAL_B0    ((VUINT8  *)0x053048) // PWM TIMER234 counter value
#define A_PWM234_CNTR_VAL_B1    ((VUINT8  *)0x053049) // PWM TIMER234 counter value
#define A_PWM234_CNTR_VAL_B2    ((VUINT8  *)0x05304a) // PWM TIMER234 counter value
#define A_PWM234_CNTR_VAL_B3    ((VUINT8  *)0x05304b) // PWM TIMER234 counter value
#define A_PWM234_CNTR_SET_W0    ((VUINT16 *)0x05304c) // PWM TIMER234 counter max
#define A_PWM234_CNTR_SET_W1    ((VUINT16 *)0x05304e) // PWM TIMER234 counter max
#define A_PWM234_CNTR_SET_B0    ((VUINT8  *)0x05304c) // PWM TIMER234 counter max
#define A_PWM234_CNTR_SET_B1    ((VUINT8  *)0x05304d) // PWM TIMER234 counter max
#define A_PWM234_CNTR_SET_B2    ((VUINT8  *)0x05304e) // PWM TIMER234 counter max
#define A_PWM234_CNTR_SET_B3    ((VUINT8  *)0x05304f) // PWM TIMER234 counter max
#define A_PWM234_HI2_W0         ((VUINT16 *)0x053050) // PWM TIMER234 hightime2
#define A_PWM234_HI2_W1         ((VUINT16 *)0x053052) // PWM TIMER234 hightime2
#define A_PWM234_HI2_B0         ((VUINT8  *)0x053050) // PWM TIMER234 hightime2
#define A_PWM234_HI2_B1         ((VUINT8  *)0x053051) // PWM TIMER234 hightime2
#define A_PWM234_HI2_B2         ((VUINT8  *)0x053052) // PWM TIMER234 hightime2
#define A_PWM234_HI2_B3         ((VUINT8  *)0x053053) // PWM TIMER234 hightime2
#define A_PWM234_HI3_W0         ((VUINT16 *)0x053054) // PWM TIMER234 hightime3
#define A_PWM234_HI3_W1         ((VUINT16 *)0x053056) // PWM TIMER234 hightime3
#define A_PWM234_HI3_B0         ((VUINT8  *)0x053054) // PWM TIMER234 hightime3
#define A_PWM234_HI3_B1         ((VUINT8  *)0x053055) // PWM TIMER234 hightime3
#define A_PWM234_HI3_B2         ((VUINT8  *)0x053056) // PWM TIMER234 hightime3
#define A_PWM234_HI3_B3         ((VUINT8  *)0x053057) // PWM TIMER234 hightime3
#define A_PWM234_HI4_W0         ((VUINT16 *)0x053058) // PWM TIMER234 hightime4
#define A_PWM234_HI4_W1         ((VUINT16 *)0x05305a) // PWM TIMER234 hightime4
#define A_PWM234_HI4_B0         ((VUINT8  *)0x053058) // PWM TIMER234 hightime4
#define A_PWM234_HI4_B1         ((VUINT8  *)0x053059) // PWM TIMER234 hightime4
#define A_PWM234_HI4_B2         ((VUINT8  *)0x05305a) // PWM TIMER234 hightime4
#define A_PWM234_HI4_B3         ((VUINT8  *)0x05305b) // PWM TIMER234 hightime4
#define A_PWM234_STEP_W0        ((VUINT16 *)0x05305c) // PWM TIMER234 step size
#define A_PWM234_STEP_W1        ((VUINT16 *)0x05305e) // PWM TIMER234 step size
#define A_PWM234_STEP_B0        ((VUINT8  *)0x05305c) // PWM TIMER234 step size
#define A_PWM234_STEP_B1        ((VUINT8  *)0x05305d) // PWM TIMER234 step size
#define A_PWM234_STEP_B2        ((VUINT8  *)0x05305e) // PWM TIMER234 step size
#define A_PWM234_STEP_B3        ((VUINT8  *)0x05305f) // PWM TIMER234 step size
#define A_PWM234_THRESH_W0      ((VUINT16 *)0x053060) // PWM TIMER234 threshold
#define A_PWM234_THRESH_W1      ((VUINT16 *)0x053062) // PWM TIMER234 threshold
#define A_PWM234_THRESH_B0      ((VUINT8  *)0x053060) // PWM TIMER234 threshold
#define A_PWM234_THRESH_B1      ((VUINT8  *)0x053061) // PWM TIMER234 threshold
#define A_PWM234_THRESH_B2      ((VUINT8  *)0x053062) // PWM TIMER234 threshold
#define A_PWM234_THRESH_B3      ((VUINT8  *)0x053063) // PWM TIMER234 threshold

#define A_PS2C_DATA_W0          ((VUINT16 *)0x053800) // (16bit, R/W)   : PS2 Client Data
#define A_PS2C_DATA_W1          ((VUINT16 *)0x053802) // (16bit, R/W)   : PS2 Client Data
#define A_PS2C_DATA_B0          ((VUINT8  *)0x053800) // ( 8bit, R/W)   : PS2 Client Data
#define A_PS2C_DATA_B1          ((VUINT8  *)0x053801) // ( 8bit, R/W)   : PS2 Client Data
#define A_PS2C_DATA_B2          ((VUINT8  *)0x053802) // ( 8bit, R/W)   : PS2 Client Data
#define A_PS2C_DATA_B3          ((VUINT8  *)0x053803) // ( 8bit, R/W)   : PS2 Client Data
#define A_PS2C_CNTL_W0          ((VUINT16 *)0x053804) // (16bit, R/W)   : PS2 Client Control
#define A_PS2C_CNTL_W1          ((VUINT16 *)0x053806) // (16bit, R/W)   : PS2 Client Control
#define A_PS2C_CNTL_B0          ((VUINT8  *)0x053804) // ( 8bit, R/W)   : PS2 Client Control
#define A_PS2C_CNTL_B1          ((VUINT8  *)0x053805) // ( 8bit, R/W)   : PS2 Client Control
#define A_PS2C_CNTL_B2          ((VUINT8  *)0x053806) // ( 8bit, R/W)   : PS2 Client Control
#define A_PS2C_CNTL_B3          ((VUINT8  *)0x053807) // ( 8bit, R/W)   : PS2 Client Control

#define A_PS2H_DATA_W0          ((VUINT16 *)0x053808) // (16bit, R/W)   : PS2 Host Data
#define A_PS2H_DATA_W1          ((VUINT16 *)0x05380A) // (16bit, R/W)   : PS2 Host Data
#define A_PS2H_DATA_B0          ((VUINT8  *)0x053808) // ( 8bit, R/W)   : PS2 Host Data
#define A_PS2H_DATA_B1          ((VUINT8  *)0x053809) // ( 8bit, R/W)   : PS2 Host Data
#define A_PS2H_DATA_B2          ((VUINT8  *)0x05380A) // ( 8bit, R/W)   : PS2 Host Data
#define A_PS2H_DATA_B3          ((VUINT8  *)0x05380B) // ( 8bit, R/W)   : PS2 Host Data
#define A_PS2H_CNTL_W0          ((VUINT16 *)0x05380C) // (16bit, R/W)   : PS2 Host Control
#define A_PS2H_CNTL_W1          ((VUINT16 *)0x05380E) // (16bit, R/W)   : PS2 Host Control
#define A_PS2H_CNTL_B0          ((VUINT8  *)0x05380C) // ( 8bit, R/W)   : PS2 Host Control
#define A_PS2H_CNTL_B1          ((VUINT8  *)0x05380D) // ( 8bit, R/W)   : PS2 Host Control
#define A_PS2H_CNTL_B2          ((VUINT8  *)0x05380E) // ( 8bit, R/W)   : PS2 Host Control
#define A_PS2H_CNTL_B3          ((VUINT8  *)0x05380F) // ( 8bit, R/W)   : PS2 Host Control
#define A_PS2H_TAP32K_HI_W0     ((VUINT16 *)0x053810) // (16bit, R/W)   : PS2 Host Tap32K Hi
#define A_PS2H_TAP32K_HI_W1     ((VUINT16 *)0x053812) // (16bit, R/W)   : PS2 Host Tap32K Hi
#define A_PS2H_TAP32K_HI_B0     ((VUINT8  *)0x053810) // ( 8bit, R/W)   : PS2 Host Tap32K Hi
#define A_PS2H_TAP32K_HI_B1     ((VUINT8  *)0x053811) // ( 8bit, R/W)   : PS2 Host Tap32K Hi
#define A_PS2H_TAP32K_HI_B2     ((VUINT8  *)0x053812) // ( 8bit, R/W)   : PS2 Host Tap32K Hi
#define A_PS2H_TAP32K_HI_B3     ((VUINT8  *)0x053813) // ( 8bit, R/W)   : PS2 Host Tap32K Hi
#define A_PS2H_TAP32K_LO_W0     ((VUINT16 *)0x053814) // (16bit, R/W)   : PS2 Host Tap32K Lo
#define A_PS2H_TAP32K_LO_W1     ((VUINT16 *)0x053816) // (16bit, R/W)   : PS2 Host Tap32K Lo
#define A_PS2H_TAP32K_LO_B0     ((VUINT8  *)0x053814) // ( 8bit, R/W)   : PS2 Host Tap32K Lo
#define A_PS2H_TAP32K_LO_B1     ((VUINT8  *)0x053815) // ( 8bit, R/W)   : PS2 Host Tap32K Lo
#define A_PS2H_TAP32K_LO_B2     ((VUINT8  *)0x053816) // ( 8bit, R/W)   : PS2 Host Tap32K Lo
#define A_PS2H_TAP32K_LO_B3     ((VUINT8  *)0x053817) // ( 8bit, R/W)   : PS2 Host Tap32K Lo
#define A_PS2H_DATA_DLY_W0      ((VUINT16 *)0x053818) // (16bit, R/W)   : PS2 Host Data Delay
#define A_PS2H_DATA_DLY_W1      ((VUINT16 *)0x05381A) // (16bit, R/W)   : PS2 Host Data Delay
#define A_PS2H_DATA_DLY_B0      ((VUINT8  *)0x053818) // ( 8bit, R/W)   : PS2 Host Data Delay
#define A_PS2H_DATA_DLY_B1      ((VUINT8  *)0x053819) // ( 8bit, R/W)   : PS2 Host Data Delay
#define A_PS2H_DATA_DLY_B2      ((VUINT8  *)0x05381A) // ( 8bit, R/W)   : PS2 Host Data Delay
#define A_PS2H_DATA_DLY_B3      ((VUINT8  *)0x05381B) // ( 8bit, R/W)   : PS2 Host Data Delay

#define A_PS2_BAUD_TMR_W0       ((VUINT16 *)0x053820) // (16bit, R/W)   : PS2 BAUD_TMR
#define A_PS2_BAUD_TMR_W1       ((VUINT16 *)0x053822) // (16bit, R/W)   : PS2 BAUD_TMR
#define A_PS2_BAUD_TMR_B0       ((VUINT8  *)0x053820) // ( 8bit, R/W)   : PS2 BAUD_TMR
#define A_PS2_BAUD_TMR_B1       ((VUINT8  *)0x053821) // ( 8bit, R/W)   : PS2 BAUD_TMR
#define A_PS2_BAUD_TMR_B2       ((VUINT8  *)0x053822) // ( 8bit, R/W)   : PS2 BAUD_TMR
#define A_PS2_BAUD_TMR_B3       ((VUINT8  *)0x053823) // ( 8bit, R/W)   : PS2 BAUD_TMR
#define A_PS2_BAUD_PRESCALE_W0  ((VUINT16 *)0x053824) // (16bit, R/W)   : PS2 BAUD_PRESCALE
#define A_PS2_BAUD_PRESCALE_W1  ((VUINT16 *)0x053826) // (16bit, R/W)   : PS2 BAUD_PRESCALE
#define A_PS2_BAUD_PRESCALE_B0  ((VUINT8  *)0x053824) // ( 8bit, R/W)   : PS2 BAUD_PRESCALE
#define A_PS2_BAUD_PRESCALE_B1  ((VUINT8  *)0x053825) // ( 8bit, R/W)   : PS2 BAUD_PRESCALE
#define A_PS2_BAUD_PRESCALE_B2  ((VUINT8  *)0x053826) // ( 8bit, R/W)   : PS2 BAUD_PRESCALE
#define A_PS2_BAUD_PRESCALE_B3  ((VUINT8  *)0x053827) // ( 8bit, R/W)   : PS2 BAUD_PRESCALE
#define A_PS2_CONFIG_W0         ((VUINT16 *)0x053828) // (16bit, R/W)   : PS2 CONFIG
#define A_PS2_CONFIG_W1         ((VUINT16 *)0x05382A) // (16bit, R/W)   : PS2 CONFIG
#define A_PS2_CONFIG_B0         ((VUINT8  *)0x053828) // ( 8bit, R/W)   : PS2 CONFIG
#define A_PS2_CONFIG_B1         ((VUINT8  *)0x053829) // ( 8bit, R/W)   : PS2 CONFIG
#define A_PS2_CONFIG_B2         ((VUINT8  *)0x05382A) // ( 8bit, R/W)   : PS2 CONFIG
#define A_PS2_CONFIG_B3         ((VUINT8  *)0x05382B) // ( 8bit, R/W)   : PS2 CONFIG
#define A_PS2_GLITCH_W0         ((VUINT16 *)0x05382C) // (16bit, R/W)   : PS2 GLITCH
#define A_PS2_GLITCH_W1         ((VUINT16 *)0x05382E) // (16bit, R/W)   : PS2 GLITCH
#define A_PS2_GLITCH_B0         ((VUINT8  *)0x05382C) // ( 8bit, R/W)   : PS2 GLITCH
#define A_PS2_GLITCH_B1         ((VUINT8  *)0x05382D) // ( 8bit, R/W)   : PS2 GLITCH
#define A_PS2_GLITCH_B2         ((VUINT8  *)0x05382E) // ( 8bit, R/W)   : PS2 GLITCH
#define A_PS2_GLITCH_B3         ((VUINT8  *)0x05382F) // ( 8bit, R/W)   : PS2 GLITCH

#define A_DFC_DAT_MEM_LOCK_STAT_W0 ((VUINT16 *)0x054000) // (16bit, R)    : DFC Data Mem Locks Stat register
#define A_DFC_DAT_MEM_LOCK_STAT_W1 ((VUINT16 *)0x054002) // (16bit, R)    : DFC Data Mem Locks Stat register
#define A_DFC_DAT_MEM_LOCK_STAT_B0 ((VUINT8  *)0x054000) // (8bit,  R)    : DFC Data Mem Locks Stat register
#define A_DFC_DAT_MEM_LOCK_STAT_B1 ((VUINT8  *)0x054001) // (8bit,  R)    : DFC Data Mem Locks Stat register
#define A_DFC_DAT_MEM_LOCK_STAT_B2 ((VUINT8  *)0x054002) // (8bit,  R)    : DFC Data Mem Locks Stat register
#define A_DFC_DAT_MEM_LOCK_STAT_B3 ((VUINT8  *)0x054003) // (8bit,  R)    : DFC Data Mem Locks Stat register
#define A_DFC_CPU_DAT_MEM_REQ_W0   ((VUINT16 *)0x054004) // (16bit, R/W)  : DFC CPU Data Mem Req register
#define A_DFC_CPU_DAT_MEM_REQ_W1   ((VUINT16 *)0x054006) // (16bit, R/W)  : DFC CPU Data Mem Req register
#define A_DFC_CPU_DAT_MEM_REQ_B0   ((VUINT8  *)0x054004) // (8bit,  R/W)  : DFC CPU Data Mem Req register
#define A_DFC_CPU_DAT_MEM_REQ_B1   ((VUINT8  *)0x054005) // (8bit,  R/W)  : DFC CPU Data Mem Req register
#define A_DFC_CPU_DAT_MEM_REQ_B2   ((VUINT8  *)0x054006) // (8bit,  R/W)  : DFC CPU Data Mem Req register
#define A_DFC_CPU_DAT_MEM_REQ_B3   ((VUINT8  *)0x054007) // (8bit,  R/W)  : DFC CPU Data Mem Req register
#define A_DFC_CPU_DAT_MEM_GNT_W0   ((VUINT16 *)0x054008) // (16bit, R)    : DFC CPU Data Mem Grant register
#define A_DFC_CPU_DAT_MEM_GNT_W1   ((VUINT16 *)0x05400A) // (16bit, R)    : DFC CPU Data Mem Grant register
#define A_DFC_CPU_DAT_MEM_GNT_B0   ((VUINT8  *)0x054008) // (8bit,  R)    : DFC CPU Data Mem Grant register
#define A_DFC_CPU_DAT_MEM_GNT_B1   ((VUINT8  *)0x054009) // (8bit,  R)    : DFC CPU Data Mem Grant register
#define A_DFC_CPU_DAT_MEM_GNT_B2   ((VUINT8  *)0x05400A) // (8bit,  R)    : DFC CPU Data Mem Grant register
#define A_DFC_CPU_DAT_MEM_GNT_B3   ((VUINT8  *)0x05400B) // (8bit,  R)    : DFC CPU Data Mem Grant register
#define A_DFC_DMA_FLAGS_W0         ((VUINT16 *)0x05400C) // (16bit, R/W)  : DFC DMA Flags register
#define A_DFC_DMA_FLAGS_W1         ((VUINT16 *)0x05400E) // (16bit, R/W)  : DFC DMA Flags register
#define A_DFC_DMA_FLAGS_B0         ((VUINT8  *)0x05400C) // (8bit,  R/W)  : DFC DMA Flags register
#define A_DFC_DMA_FLAGS_B1         ((VUINT8  *)0x05400D) // (8bit,  R/W)  : DFC DMA Flags register
#define A_DFC_DMA_FLAGS_B2         ((VUINT8  *)0x05400E) // (8bit,  R/W)  : DFC DMA Flags register
#define A_DFC_DMA_FLAGS_B3         ((VUINT8  *)0x05400F) // (8bit,  R/W)  : DFC DMA Flags register
#define A_DFC_DMA_UART0_TX_ADDR_W0 ((VUINT16 *)0x054010) // (16bit, R/W)  : DFC DMA UART0 Tx Addr register
#define A_DFC_DMA_UART0_TX_ADDR_W1 ((VUINT16 *)0x054012) // (16bit, R/W)  : DFC DMA UART0 Tx Addr register
#define A_DFC_DMA_UART0_TX_ADDR_B0 ((VUINT8  *)0x054010) // (8bit,  R/W)  : DFC DMA UART0 Tx Addr register
#define A_DFC_DMA_UART0_TX_ADDR_B1 ((VUINT8  *)0x054011) // (8bit,  R/W)  : DFC DMA UART0 Tx Addr register
#define A_DFC_DMA_UART0_TX_ADDR_B2 ((VUINT8  *)0x054012) // (8bit,  R/W)  : DFC DMA UART0 Tx Addr register
#define A_DFC_DMA_UART0_TX_ADDR_B3 ((VUINT8  *)0x054013) // (8bit,  R/W)  : DFC DMA UART0 Tx Addr register
#define A_DFC_DMA_UART0_TX_CTL_W0  ((VUINT16 *)0x054014) // (16bit, R/W)  : DFC DMA UART0 Tx Length & control register
#define A_DFC_DMA_UART0_TX_CTL_W1  ((VUINT16 *)0x054016) // (16bit, R/W)  : DFC DMA UART0 Tx Length & control register
#define A_DFC_DMA_UART0_TX_CTL_B0  ((VUINT8  *)0x054014) // (8bit,  R/W)  : DFC DMA UART0 Tx Length & control register
#define A_DFC_DMA_UART0_TX_CTL_B1  ((VUINT8  *)0x054015) // (8bit,  R/W)  : DFC DMA UART0 Tx Length & control register
#define A_DFC_DMA_UART0_TX_CTL_B2  ((VUINT8  *)0x054016) // (8bit,  R/W)  : DFC DMA UART0 Tx Length & control register
#define A_DFC_DMA_UART0_TX_CTL_B3  ((VUINT8  *)0x054017) // (8bit,  R/W)  : DFC DMA UART0 Tx Length & control register
#define A_DFC_DMA_UART0_RX_ADDR_W0 ((VUINT16 *)0x054018) // (16bit, R/W)  : DFC DMA UART0 Rx Addr register
#define A_DFC_DMA_UART0_RX_ADDR_W1 ((VUINT16 *)0x05401A) // (16bit, R/W)  : DFC DMA UART0 Rx Addr register
#define A_DFC_DMA_UART0_RX_ADDR_B0 ((VUINT8  *)0x054018) // (8bit,  R/W)  : DFC DMA UART0 Rx Addr register
#define A_DFC_DMA_UART0_RX_ADDR_B1 ((VUINT8  *)0x054019) // (8bit,  R/W)  : DFC DMA UART0 Rx Addr register
#define A_DFC_DMA_UART0_RX_ADDR_B2 ((VUINT8  *)0x05401A) // (8bit,  R/W)  : DFC DMA UART0 Rx Addr register
#define A_DFC_DMA_UART0_RX_ADDR_B3 ((VUINT8  *)0x05401B) // (8bit,  R/W)  : DFC DMA UART0 Rx Addr register
#define A_DFC_DMA_UART0_RX_CTL_W0  ((VUINT16 *)0x05401C) // (16bit, R/W)  : DFC DMA UART0 Rx Length & control register
#define A_DFC_DMA_UART0_RX_CTL_W1  ((VUINT16 *)0x05401E) // (16bit, R/W)  : DFC DMA UART0 Rx Length & control register
#define A_DFC_DMA_UART0_RX_CTL_B0  ((VUINT8  *)0x05401C) // (8bit,  R/W)  : DFC DMA UART0 Rx Length & control register
#define A_DFC_DMA_UART0_RX_CTL_B1  ((VUINT8  *)0x05401D) // (8bit,  R/W)  : DFC DMA UART0 Rx Length & control register
#define A_DFC_DMA_UART0_RX_CTL_B2  ((VUINT8  *)0x05401E) // (8bit,  R/W)  : DFC DMA UART0 Rx Length & control register
#define A_DFC_DMA_UART0_RX_CTL_B3  ((VUINT8  *)0x05401F) // (8bit,  R/W)  : DFC DMA UART0 Rx Length & control register
#define A_DFC_DMA_UART1_TX_ADDR_W0 ((VUINT16 *)0x054020) // (16bit, R/W)  : DFC DMA UART1 Tx Addr register
#define A_DFC_DMA_UART1_TX_ADDR_W1 ((VUINT16 *)0x054022) // (16bit, R/W)  : DFC DMA UART1 Tx Addr register
#define A_DFC_DMA_UART1_TX_ADDR_B0 ((VUINT8  *)0x054020) // (8bit,  R/W)  : DFC DMA UART1 Tx Addr register
#define A_DFC_DMA_UART1_TX_ADDR_B1 ((VUINT8  *)0x054021) // (8bit,  R/W)  : DFC DMA UART1 Tx Addr register
#define A_DFC_DMA_UART1_TX_ADDR_B2 ((VUINT8  *)0x054022) // (8bit,  R/W)  : DFC DMA UART1 Tx Addr register
#define A_DFC_DMA_UART1_TX_ADDR_B3 ((VUINT8  *)0x054023) // (8bit,  R/W)  : DFC DMA UART1 Tx Addr register
#define A_DFC_DMA_UART1_TX_CTL_W0  ((VUINT16 *)0x054024) // (16bit, R/W)  : DFC DMA UART1 Tx Length & control register
#define A_DFC_DMA_UART1_TX_CTL_W1  ((VUINT16 *)0x054026) // (16bit, R/W)  : DFC DMA UART1 Tx Length & control register
#define A_DFC_DMA_UART1_TX_CTL_B0  ((VUINT8  *)0x054024) // (8bit,  R/W)  : DFC DMA UART1 Tx Length & control register
#define A_DFC_DMA_UART1_TX_CTL_B1  ((VUINT8  *)0x054025) // (8bit,  R/W)  : DFC DMA UART1 Tx Length & control register
#define A_DFC_DMA_UART1_TX_CTL_B2  ((VUINT8  *)0x054026) // (8bit,  R/W)  : DFC DMA UART1 Tx Length & control register
#define A_DFC_DMA_UART1_TX_CTL_B3  ((VUINT8  *)0x054027) // (8bit,  R/W)  : DFC DMA UART1 Tx Length & control register
#define A_DFC_DMA_UART1_RX_ADDR_W0 ((VUINT16 *)0x054028) // (16bit, R/W)  : DFC DMA UART1 Rx Addr register
#define A_DFC_DMA_UART1_RX_ADDR_W1 ((VUINT16 *)0x05402A) // (16bit, R/W)  : DFC DMA UART1 Rx Addr register
#define A_DFC_DMA_UART1_RX_ADDR_B0 ((VUINT8  *)0x054028) // (8bit,  R/W)  : DFC DMA UART1 Rx Addr register
#define A_DFC_DMA_UART1_RX_ADDR_B1 ((VUINT8  *)0x054029) // (8bit,  R/W)  : DFC DMA UART1 Rx Addr register
#define A_DFC_DMA_UART1_RX_ADDR_B2 ((VUINT8  *)0x05402A) // (8bit,  R/W)  : DFC DMA UART1 Rx Addr register
#define A_DFC_DMA_UART1_RX_ADDR_B3 ((VUINT8  *)0x05402B) // (8bit,  R/W)  : DFC DMA UART1 Rx Addr register
#define A_DFC_DMA_UART1_RX_CTL_W0  ((VUINT16 *)0x05402C) // (16bit, R/W)  : DFC DMA UART1 Rx Length & control register
#define A_DFC_DMA_UART1_RX_CTL_W1  ((VUINT16 *)0x05402E) // (16bit, R/W)  : DFC DMA UART1 Rx Length & control register
#define A_DFC_DMA_UART1_RX_CTL_B0  ((VUINT8  *)0x05402C) // (8bit,  R/W)  : DFC DMA UART1 Rx Length & control register
#define A_DFC_DMA_UART1_RX_CTL_B1  ((VUINT8  *)0x05402D) // (8bit,  R/W)  : DFC DMA UART1 Rx Length & control register
#define A_DFC_DMA_UART1_RX_CTL_B2  ((VUINT8  *)0x05402E) // (8bit,  R/W)  : DFC DMA UART1 Rx Length & control register
#define A_DFC_DMA_UART1_RX_CTL_B3  ((VUINT8  *)0x05402F) // (8bit,  R/W)  : DFC DMA UART1 Rx Length & control register
#define A_DFC_DMA_I2C_TX_ADDR_W0   ((VUINT16 *)0x054030) // (16bit, R/W)  : DFC DMA I2C Tx Addr register
#define A_DFC_DMA_I2C_TX_ADDR_W1   ((VUINT16 *)0x054032) // (16bit, R/W)  : DFC DMA I2C Tx Addr register
#define A_DFC_DMA_I2C_TX_ADDR_B0   ((VUINT8  *)0x054030) // (8bit,  R/W)  : DFC DMA I2C Tx Addr register
#define A_DFC_DMA_I2C_TX_ADDR_B1   ((VUINT8  *)0x054031) // (8bit,  R/W)  : DFC DMA I2C Tx Addr register
#define A_DFC_DMA_I2C_TX_ADDR_B2   ((VUINT8  *)0x054032) // (8bit,  R/W)  : DFC DMA I2C Tx Addr register
#define A_DFC_DMA_I2C_TX_ADDR_B3   ((VUINT8  *)0x054033) // (8bit,  R/W)  : DFC DMA I2C Tx Addr register
#define A_DFC_DMA_I2C_TX_CTL_W0    ((VUINT16 *)0x054034) // (16bit, R/W)  : DFC DMA I2C Tx Length & control register
#define A_DFC_DMA_I2C_TX_CTL_W1    ((VUINT16 *)0x054036) // (16bit, R/W)  : DFC DMA I2C Tx Length & control register
#define A_DFC_DMA_I2C_TX_CTL_B0    ((VUINT8  *)0x054034) // (8bit,  R/W)  : DFC DMA I2C Tx Length & control register
#define A_DFC_DMA_I2C_TX_CTL_B1    ((VUINT8  *)0x054035) // (8bit,  R/W)  : DFC DMA I2C Tx Length & control register
#define A_DFC_DMA_I2C_TX_CTL_B2    ((VUINT8  *)0x054036) // (8bit,  R/W)  : DFC DMA I2C Tx Length & control register
#define A_DFC_DMA_I2C_TX_CTL_B3    ((VUINT8  *)0x054037) // (8bit,  R/W)  : DFC DMA I2C Tx Length & control register
#define A_DFC_DMA_I2C_RX_ADDR_W0   ((VUINT16 *)0x054038) // (16bit, R/W)  : DFC DMA I2C Rx Addr register
#define A_DFC_DMA_I2C_RX_ADDR_W1   ((VUINT16 *)0x05403a) // (16bit, R/W)  : DFC DMA I2C Rx Addr register
#define A_DFC_DMA_I2C_RX_ADDR_B0   ((VUINT8  *)0x054038) // (8bit,  R/W)  : DFC DMA I2C Rx Addr register
#define A_DFC_DMA_I2C_RX_ADDR_B1   ((VUINT8  *)0x054039) // (8bit,  R/W)  : DFC DMA I2C Rx Addr register
#define A_DFC_DMA_I2C_RX_ADDR_B2   ((VUINT8  *)0x05403a) // (8bit,  R/W)  : DFC DMA I2C Rx Addr register
#define A_DFC_DMA_I2C_RX_ADDR_B3   ((VUINT8  *)0x05403b) // (8bit,  R/W)  : DFC DMA I2C Rx Addr register
#define A_DFC_DMA_I2C_RX_CTL_W0    ((VUINT16 *)0x05403c) // (16bit, R/W)  : DFC DMA I2C Rx Length & control register
#define A_DFC_DMA_I2C_RX_CTL_W1    ((VUINT16 *)0x05403e) // (16bit, R/W)  : DFC DMA I2C Rx Length & control register
#define A_DFC_DMA_I2C_RX_CTL_B0    ((VUINT8  *)0x05403c) // (8bit,  R/W)  : DFC DMA I2C Rx Length & control register
#define A_DFC_DMA_I2C_RX_CTL_B1    ((VUINT8  *)0x05403d) // (8bit,  R/W)  : DFC DMA I2C Rx Length & control register
#define A_DFC_DMA_I2C_RX_CTL_B2    ((VUINT8  *)0x05403e) // (8bit,  R/W)  : DFC DMA I2C Rx Length & control register
#define A_DFC_DMA_I2C_RX_CTL_B3    ((VUINT8  *)0x05403f) // (8bit,  R/W)  : DFC DMA I2C Rx Length & control register

#define A_I2CM_TXD_B0              ((VUINT8  *)0x04F000)  // (8bit, R/W)     : Tx data
#define A_I2CM_RXD_B0              ((VUINT8  *)0x04F004)  // (32bit, R/W)     : Tx data
#define A_I2CM_STAT_B0             ((VUINT8  *)0x04F008)  // (32bit, R/W)     : Tx data
#define A_I2CM_STAT_B1             ((VUINT8  *)0x04F009)  // (32bit, R/W)     : Tx data
#define A_I2CM_CTRL_B0             ((VUINT8  *)0x04F00c)  // (32bit, R/W)     : Tx data
#define A_I2CM_CTRL_B1             ((VUINT8  *)0x04F00d)  // (32bit, R/W)     : Tx data
#define A_I2CM_CTRL_W0             ((VUINT16 *)0x04F00c)  // (32bit, R/W)     : Tx data

#define A_TMR0_STAT_B0             ((VUINT8  *)0x04B008) // DMA Timer 0 status
#define A_TMR0_CTRL_B0             ((VUINT8  *)0x04B00C) // DMA Timer 0 control
#define A_TMR0_STAT_W0             ((VUINT16 *)0x04B008) // DMA Timer 0 status
#define A_TMR0_CTRL_W0             ((VUINT16 *)0x04B00C) // DMA Timer 0 control
#define A_TMR1_STAT_B0             ((VUINT8  *)0x04B018) // DMA Timer 0 status
#define A_TMR1_CTRL_B0             ((VUINT8  *)0x04B01C) // DMA Timer 0 control
#define A_TMR1_STAT_W0             ((VUINT16 *)0x04B018) // DMA Timer 0 status
#define A_TMR1_CTRL_W0             ((VUINT16 *)0x04B01C) // DMA Timer 0 control

#endif //__GEN6_1P3_H__
