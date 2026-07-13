/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif


// Some (c) is needed

#ifndef _CIRQUE_API_H_
/** @cond GUARD_MACRO */
#define _CIRQUE_API_H_  /**< Guard macro */
/** @endcond */

#include <stdint.h>

#if (READ_ONLY_API == 1)
/**
 *  A Macro that can make certain API structures const data when compiled.
 */
#define CONST_API const
#else
/**
 *  A Macro that can make certain API structures const data when compiled.
 */
#define CONST_API
#endif

/******************* Type Definitions ********************/
/** Cirque Status values */
typedef enum 
{
    Cirque_OK = 0,                      /**< function completed; no error or event occurred. */
    Cirque_EventTimeout = 0x40,         /**< function completed; timeout occurred. */
    Cirque_ErrorParameter = 0x80,       /**< parameter error: a mandatory parameter was missing or specified an incorrect object. */
    Cirque_ErrorResource = 0x81,        /**< resource not available: a specified resource was not available. */
    Cirque_ErrorTimeoutResource = 0xC1, /**< resource not available within given time: a specified resource was not available within the timeout period. */
    Cirque_ErrorISR = 0x82,             /**< not allowed in isr ctx: the function cannot be called from interrupt service routines. */
    Cirque_ErrorISRRecursive = 0x83,    /**< function called multiple times from isr with same object. */
    Cirque_ErrorPriority = 0x84,        /**< system cannot determine priority or thread has illegal priority. */
    Cirque_ErrorNoMemory = 0x85,        /**< system is out of memory: it was impCirque_sible to allocate or reserve memory for the operation. */
    Cirque_ErrorValue = 0x86,           /**< value of a parameter is out of range. */
	Cirque_ErrorNotAllowed = 0xFD,		/**< Indicates the attempted call is not allowed. */
	Cirque_ErrorNotImplemented = 0xFE,	/**< Indicates functionality is not implemented. */
    Cirque_ErrorOS = 0xFF,              /**< unspecified error: run-time error but no other error message fits. */
    Cirque_status_reserved = 0x7FFFFFFF /**< prevent from enum down-size compiler optimization. */
} Cirque_Status_t;

/** Creates a 32-bit value from 4 ASCII characters
 *  to identify structures
 */
#define CIRQUE_SIGNATURE_32(a,b,c,d) ( ((a <<  0) & 0x000000FF) |\
                                       ((b <<  8) & 0x0000FF00) |\
                                       ((c << 16) & 0x00FF0000) |\
                                       ((d << 24) & 0xFF000000) )

/***************** Function Definitions ******************/

/***** Power Control functions *****/
/** Function pointers to power management functions. Defined in PwrMgmt.h */
typedef struct _Cirque_PwrMgmtFunctions_t Cirque_PwrMgmtFunctions_t;

/***************** Hardware setup ************************/
#include "CRQ_SpiApi.h"

/** Settings needed by various Cirque firmware components */
typedef struct {
    float                           lcScaleSlopeX1;                 /**< Linear Correction tuning data */
    float                           lcScaleSlopeX2;                 /**< Linear Correction tuning data */
    float                           lcScaleSlopeY1;                 /**< Linear Correction tuning data */
    float                           lcScaleSlopeY2;                 /**< Linear Correction tuning data */
    float                           lcRawRssi;                      /**< Linear Correction tuning data */
    float                           lcDelta1mm;                     /**< Linear Correction tuning data */
    const uint8_t                   *lcTabX;                        /**< Linear Correction tuning data */
    const uint8_t                   *lcTabY;                        /**< Linear Correction tuning data */

    uint32_t                        bootloaderStartAddress;         /**< Physical memory address of where the bootloader starts. */
    uint32_t                        bootloaderByteSize;             /**< Size, in bytes, of the bootloader flash area (Includes padding to nearest flash page boundary.) */
    uint32_t                        bootloaderHeaderByteSize;       /**< Size, in bytes, of the bootloader header */
    uint32_t                        firmwareStartAddress;           /**< Physical memory address of where the firmware starts. */
    uint32_t                        firmwareByteSize;               /**< Size, in bytes, of the firmware flash area (Includes padding to nearest flash page boundary.) */
    uint32_t                        flashByteSizeMax;               /**< The end address of the flash region */
} Cirque_Settings_t;

/** Project-specific data */
extern CONST_API Cirque_Settings_t CirqueSettings;

#endif //_CIRQUE_API_H_


#ifdef __cplusplus
}
#endif
