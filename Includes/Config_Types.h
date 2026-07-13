/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_TYPES_H__
/** @cond GUARD_MACRO */
#define __CONFIG_TYPES_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include "HidHandler_ExtendedAccess.h"
#include "CirqueAPI.h"

/** 32-bit signature for read-only config sets */
#define CONFIG_READ_ONLY_SET_SIGNATURE (CIRQUE_SIGNATURE_32('C','r','o','S'))
/** 32-bit signature for read-write config sets */
#define CONFIG_READ_WRITE_SET_SIGNATURE (CIRQUE_SIGNATURE_32('C','r','w','S'))

/** Master list of component IDs to be used as part
 *  of the configuration's extended address space.
 */
typedef enum {
    CfgId_SysInfo = 0,          /**< Contains standard system settings generic to all projects */
    CfgId_Sensor = 1,
    CfgId_Comp = 2,
    CfgId_IdleDetect = 3,
    CfgId_XYFTrack = 4,
    CfgId_HidReport_Mouse = 5,
    CfgId_JitterFilter = 6,
    CfgId_AdaptiveExpFilter = 7,
    CfgId_LogicalScalar = 8,
    CfgId_NoiseAvoidance = 9,
    CfgId_PowerManagement = 10,
    CfgId_Security = 11,
    CfgId_HadamardDemux = 12,
    CfgId_HidReport_CirqueAbs = 13,
    CfgId_FeedControl = 14,
    CfgId_GenPeakData = 15,
    CfgId_FlareFingerFinder = 16,
    CfgId_FastHadamardDemuxQuads = 17,
    CfgId_PatternGen_Flare_CustomHadamard = 18, // Deprecated
    CfgId_FlareDebugOut = 19,                   // Deprecated
    CfgId_TouchStabilzer = 20,
    CfgId_EdgeCorrection = 21,
    CfgId_QuickMeasView = 22,
    CfgId_Flare2TrimHelper = 23,                // Deprecated
    CfgId_GenericMouseGestures = 24,
    CfgId_ProjectSpecific = 25,
    CfgId_FilterDirectionSquelch = 26,
	CfgId_StickPointer = 27,
    CfgId_EMIRejection = 28,
    CfgId_HidHandler_LightZones = 29,
    CfgId_HidHandler_Keypad = 30,
    CfgId_ImageLeveler = 31,
    CfgId_EMIDetection_ImageDiff = 32,
    CfgId_Filter_Jitter2 = 33,
    CfgId_NfcNoiseReducer = 34,
    CfgId_SimpleGestures = 35,
	CfgId_FilterAccelDampener = 36,
	CfgId_GuisePipe = 37,
    CfgId_BatteryGuardian = 38,
	CfgId_RadiCal = 39,
	CfgId_Extraction_1C = 40,
    CfgId_AxisSwap = 41,
	CfgId_ObjectDetect = 42,
	CfgId_ManualMeas = 43,
	CfgId_BIST = 44,
    CfgId_FilterDropTestButton = 45,
    CfgId_TypeGuard = 46,
    CfgId_HostProfiler = 47,
    CfgId_MultiPassImage = 48,

    /* Add new Config IDs here, at the end of the list */

    CfgId_Max,
    CfgId_Reserved = 0xFFF      /**< If we reach this value, we need to think about future extensions to the address space. */
} ConfigComponent_t;

/** Calculated what the extended base address should be based on ID and instance value. */
#define CONFIG_EXT_ADDRESS(componentID, instance) (EXT_ACCESS_TOP_LEVEL_TO_ADDR(ExtAccess_Configuration) | ((componentID << 16) & 0x0FFF0000) | ((instance << 12) & 0x0000F000))

/** Values to help split up a component's memory space */
typedef enum {
    Config_RWMemorySpace = 0x000,
    Config_NonPersistMemorySpace = 0x400,
    Config_ROMemorySpace = 0x800,
    Config_ReservedMemorySpace = 0xC00,
    Config_MemorySpaceMask = 0xC00,

    Config_AvailableMemorySpaceMask = 0x3FF,
} Config_ComponentMemorySpace_t;

#pragma pack(1)
/** Header for a component's configuration data */
typedef struct {
    ExtAccessStandardHeader_t   header;     /**< Header information */
    uint16_t                    rwLength;   /**< Number of bytes pointed to by rwData */
    uint16_t                    nonPersistLength;   /**< Number of bytes pointed to by nonPersistData */
    uint8_t                     *rwData;    /**< A pointer to modifiable RAM data */
    uint8_t                     *nonPersistData;    /**< A pointer to modifiable RAM data that is not persisted to flash */
} ConfigDataHeader_t;
#pragma pack()
/** Helper macro in defining header field values */
#define INIT_CFG_DATA_HEADER_ONLY(ID, instance, structLength, schemaVal)            \
    .header = {                                                                     \
        .baseAddress = CONFIG_EXT_ADDRESS((ID), (instance)),                        \
        {   .s = {                                                                  \
                .length16 = (structLength),                                         \
                .schema = (schemaVal),                                              \
            },                                                                      \
        },                                                                          \
    }

/** Helper macro to populate RW data members */
#define INIT_CFG_DATA_HEADER_RW_ONLY(rwStructMember)                                \
    .rwLength = sizeof(rwStructMember),                                             \
    .rwData = (uint8_t*)&rwStructMember /* Stored in native endian order */

/** Helper macro to populate Non Persistent data members */
#define INIT_CFG_DATA_HEADER_NON_PERSIST_ONLY(nonPersistStructMember)               \
    .nonPersistLength = sizeof(nonPersistStructMember),                             \
    .nonPersistData = (uint8_t*)&nonPersistStructMember /* Stored in native endian order */

/** Helper macro in initializing ConfigDataHeader_t's RO and RW components */
#define INIT_CFG_DATA_HEADER_RO_RW(ID, instance, structLength, schemaVal, rwStructMember) \
    INIT_CFG_DATA_HEADER_ONLY(ID, instance, structLength, schemaVal),               \
    INIT_CFG_DATA_HEADER_RW_ONLY(rwStructMember)

/** Helper macro in initializing ConfigDataHeader_t's RO and Non Persistent components */
#define INIT_CFG_DATA_HEADER_RO_NON_PERSIST(ID, instance, structLength, schemaVal, nonPersistStructMember) \
    INIT_CFG_DATA_HEADER_ONLY(ID, instance, structLength, schemaVal),               \
    INIT_CFG_DATA_HEADER_NON_PERSIST_ONLY(nonPersistStructMember)

/** Helper macro in initializing ConfigDataHeader_t's RO, RW, and Non Persistent components */
#define INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(ID, instance, structLength, schemaVal, rwStructMember, nonPersistStructMember) \
    INIT_CFG_DATA_HEADER_ONLY(ID, instance, structLength, schemaVal),               \
    INIT_CFG_DATA_HEADER_RW_ONLY(rwStructMember),                                   \
    INIT_CFG_DATA_HEADER_NON_PERSIST_ONLY(nonPersistStructMember)

#pragma pack(1)
/** A header for a set of config structures
 *  If read-only, then @ref CONFIG_READ_ONLY_SET_SIGNATURE should be used for signature.
 *  If read-write, then @ref CONFIG_READ_WRITE_SET_SIGNATURE should be used for signature.
 */
typedef struct {
    uint32_t    signature;  /**< A 4-byte signature to identify this structure */
    uint16_t    length;     /**< The number of bytes contained in the whole structure, including this header */
    uint16_t    schema;     /**< A version number to identify a format to the data this header is set before */
} ConfigSetHeader_t;
#pragma pack()
/** Helper macro in defining ConfigSetHeader_t */
#define INIT_CFG_SET_HEADER(sig, lengthVal, schemaVal)  \
    .signature = sig,                                   \
    .length = lengthVal,                                \
    .schema = schemaVal

/** Helper macro to fill in the Read-only set header field */
#define INIT_READ_ONLY_CFG_SET_HEADER(lengthVal, schemaVal) INIT_CFG_SET_HEADER(CONFIG_READ_ONLY_SET_SIGNATURE, lengthVal, schemaVal)
/** Helper macro to fill in the Read-write set header field */
#define INIT_READ_WRITE_CFG_SET_HEADER(lengthVal, schemaVal) INIT_CFG_SET_HEADER(CONFIG_READ_WRITE_SET_SIGNATURE, lengthVal, schemaVal)

#endif //__CONFIG_TYPES_H__

#ifdef __cplusplus
}
#endif

