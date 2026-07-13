/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __AFE_CONFIG_H__
/** @cond GUARD_MACRO */
#define __AFE_CONFIG_H__ /**< Guard macro */
/** @endcond */

#include "CirqueApi.h"


/** These enums can be used as a mask to decode the uint16_t bits of an AfePin_t.
 *  
 *  Drive:
 *  15|14               8|7            0|
 *  --|------------------|--------------|
 *  D |     Unused       | Logical pin  |
 *  
 *  Sense:
 *  15|14  13|12        8|7            0|
 *  --|------|-----------|--------------|
 *  S |Unused|Logical A/D| Logical pin  |
 *  
 *  Logical pin refers to the final image. So you could double
 *  up on pins to halve the resolution of a panel if you wanted.
 *  
 *  Logical A/D refers to an A/D converter. If the afe has 4
 *  converters, then it will take more passes to process a description
 *  that uses logical A/Ds 0 through 7 than an afe that has 8
 *  converters. Labeling A/Ds this way helps to describe sensor
 *  hookups without knowing the number of converters the afe has.
 */
typedef enum {
    AFE_PIN_DRIVE = 0x0000,
    AFE_PIN_DRIVE_00 = AFE_PIN_DRIVE | 0x00,

    AFE_PIN_SENSE = 0x8000,
    AFE_PIN_SENSE_00 = AFE_PIN_SENSE | 0x00,

    AFE_PIN_SENSE_LOGICAL_A2D_00 = 0x0000,
    AFE_PIN_SENSE_LOGICAL_A2D_01 = 0x0100,
    AFE_PIN_SENSE_LOGICAL_A2D_02 = 0x0200,
    AFE_PIN_SENSE_LOGICAL_A2D_03 = 0x0300,
    AFE_PIN_SENSE_LOGICAL_A2D_04 = 0x0400,
    AFE_PIN_SENSE_LOGICAL_A2D_05 = 0x0500,
    AFE_PIN_SENSE_LOGICAL_A2D_06 = 0x0600,
    AFE_PIN_SENSE_LOGICAL_A2D_07 = 0x0700,
    AFE_PIN_SENSE_LOGICAL_A2D_08 = 0x0800,
    AFE_PIN_SENSE_LOGICAL_A2D_09 = 0x0900,
    AFE_PIN_SENSE_LOGICAL_A2D_10 = 0x0A00,
    AFE_PIN_SENSE_LOGICAL_A2D_11 = 0x0B00,
    AFE_PIN_SENSE_LOGICAL_A2D_12 = 0x0C00,
    AFE_PIN_SENSE_LOGICAL_A2D_13 = 0x0D00,
    AFE_PIN_SENSE_LOGICAL_A2D_14 = 0x0E00,
    AFE_PIN_SENSE_LOGICAL_A2D_15 = 0x0F00,
    AFE_PIN_SENSE_LOGICAL_A2D_16 = 0x1000,
    AFE_PIN_SENSE_LOGICAL_A2D_17 = 0x1100,
    AFE_PIN_SENSE_LOGICAL_A2D_18 = 0x1200,
    AFE_PIN_SENSE_LOGICAL_A2D_19 = 0x1300,
    AFE_PIN_SENSE_LOGICAL_A2D_20 = 0x1400,
    AFE_PIN_SENSE_LOGICAL_A2D_21 = 0x1500,
    AFE_PIN_SENSE_LOGICAL_A2D_22 = 0x1600,
    AFE_PIN_SENSE_LOGICAL_A2D_23 = 0x1700,
    AFE_PIN_SENSE_LOGICAL_A2D_24 = 0x1800,
    AFE_PIN_SENSE_LOGICAL_A2D_25 = 0x1900,
    AFE_PIN_SENSE_LOGICAL_A2D_26 = 0x1A00,
    AFE_PIN_SENSE_LOGICAL_A2D_27 = 0x1B00,
    AFE_PIN_SENSE_LOGICAL_A2D_28 = 0x1C00,
    AFE_PIN_SENSE_LOGICAL_A2D_29 = 0x1D00,
    AFE_PIN_SENSE_LOGICAL_A2D_30 = 0x1E00,
    AFE_PIN_SENSE_LOGICAL_A2D_31 = 0x1F00,

    AFE_PIN_SENSE_DRIVE_MASK = 0x8000,
    AFE_PIN_LOGICAL_PIN_MASK = 0x00FF,
    AFE_PIN_LOGICAL_PIN_SHIFT = 0,
    AFE_PIN_SENSE_LOGICAL_A2D_MASK = 0x1F00,
    AFE_PIN_SENSE_LOGICAL_A2D_SHIFT = 8,
    AFE_PIN_UNUSED = 0xFFFF,
} AfePin_t;

/**
 *  A single union type to define either arbitrary or simple AFE pin assignements.
 */
typedef union {
    /** Settings for arbitrary assignment */
    struct {
        uint16_t    numOfAfe;           /**< Number of AFE ASICs. Used to index into PinAssignments */
        uint16_t    numOfPinsPerAfe;    /**< Number of electro-sense pins per afe ASIC */
        AfePin_t    **pinAssignements;  /**< Array of AfePin_t pointers. Each points to an array of NumOfPinsPerAfe size.
                                             The index into that array is the electro-sense pin of that afe ASIC. The
                                             value is the logical assignment that pin has. */
    };

    /** Settings for simplified assignment */
    struct {
        uint8_t     numOfSensesUsed;    /**< The number of contiguous sense lines to be used */
        uint8_t     sensesOffsetCount;  /**< The number of unused sense lines starting from 0 */
        bool        sensesReverseOrder; /**< False if Sense0 is the same as Y0. True if Sense0 is YLast */

        uint8_t     numOfDrivesUsed;    /**< The number of contiguous drive lines to be used */
        uint8_t     drivesOffsetCount;  /**< The number of unused drive lines starting from 0 */
        bool        drivesReverseOrder; /**< False if Drive0 is the same as X0. True if Drive0 is XLast */
    };
} AfePinAssignment_t;


#endif //__AFE_CONFIG_H__


#ifdef __cplusplus
}
#endif
