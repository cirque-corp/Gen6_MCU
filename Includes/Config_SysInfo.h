/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_SYS_INFO_H__
/** @cond GUARD_MACRO */
#define __CONFIG_SYS_INFO_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config_Types.h" // Can't include Config.h directly since it references this file.
#include "Utils.h"

/** Hardware IDs */
typedef enum 
{
	HWID_UNKNOWN = 0,
	HWID_PINNACLE_ARDUINO = 1,
	HWID_RUSHMORE_STM32 = 2,
	HWID_RUSHMORE_KINETIS_K2X = 3,
	HWID_RUSHMORE_ARDUINO = 4,
	HWID_FLARE2 = 5,                /**< Deprecated */
	HWID_COMET_ARDUINO = 6,
	HWID_OLYMPUS_0PX = 7,
	HWID_OLYMPUS_1PX = 8,
	HWID_SIRIUS = 9,
	HWID_OLYMPUS_1P2 = 10,
	HWID_G6P = 11,
	
} HardwareIds;

/** Schema value */
#define CONFIG_SYS_INFO_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_SYS_INFO_INIT_HEADER(RWData, NonPersistData) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_SysInfo, 0, sizeof(Config_SysInfo_RO_t), CONFIG_SYS_INFO_SCHEMA_VALUE, RWData, NonPersistData)}

/** Configuration data init helper */
#define CONFIG_SYS_INFO_INIT_IDS(hwID, fwID, vID, pID, verID, fwRev)    \
    .hardwareId = hwID,                                                 \
    .firmwareId = fwID,                                                 \
    .vendorId = vID,                                                    \
    .productId = pID,                                                   \
    .versionId = verID,                                                 \
    .firmwareRevision = fwRev

/** Configuration data init helper for CoreFW version number */
#define CONFIG_SYS_INFO_INIT_MAJOR_MINOR_VER(majorVer, minorVer)        \
    .coreFwVersion_Major = majorVer,                                    \
    .coreFwVersion_Minor = minorVer

/** Configuration data init helper */
#define CONFIG_SYS_INFO_INIT_CONFIG_MEMORY(ROConfigAddr, RWConfigAddr, RWPersistAddrPtr, IsBigEndian) \
    .globalROConfigRawAddress = (uint32_t)(ROConfigAddr), \
    .globalRWConfigRawAddress = (uint32_t)(RWConfigAddr), \
    .globalPersistentConfigRawAddressPtr = RWPersistAddrPtr, \
    .isBigEndian = SysConfigEndian_AreValuesInNativeEndianOrder | ((IsBigEndian) ? SysConfigEndian_IsNativeEndiannessBigEndian : 0)

/** Helper macro to configure Persistent Storage data */
#define CONFIG_SYS_INFO_INIT_PERSISTENT_STORAGE(persistStartAddr) 	\
	.persistentStartRawAddress = (uint32_t)(persistStartAddr)

/** Bit field values to control various system-level configuration options. */
typedef enum {
    SysConfig1_TrackingDisabled = 1 << 0,   /**< Disable tracking processes */
} SystemConfig1Flags_t;

/** Bit field values to indicate how to treat the endianness of values */
typedef enum
{
    SysConfigEndian_IsNativeEndiannessBigEndian = 1 << 0,   /**< If set, then the native endianness of the device is Big-endian order */
    
    SysConfigEndian_AreValuesInNativeEndianOrder = 1 << 7,  /**< If set, then the native endianness is used to store config values */
} SystemConfig_Endianness_t;

/** Bit field values to hold various system-level commands. */
typedef enum SystemCmdFlags_t
{
    SysCmd_SaveConfig = 1 << 0,             /**< Save current config to persistent storage */
    SysCmd_RestoreConfig = 1 << 1,          /**< Restore config from persistent storage */
    SysCmd_RestoreFactoryConfig = 1 << 2,   /**< Restore factory config settings */

    SysCmd_Error = 1 << 7,                  /**< An error occurred during a SysCmd operation. Write to 0 to clear. */
} SystemCmdFlags_t;


#pragma pack(1)
/** Non-Persist data pertaining to the system */
typedef struct Config_SysInfo_NonPersist_t
{
    uint8_t             command;    /**< System command flags. Use @ref SystemCmdFlags_t as bit masks. */
    uint8_t				reserved[3]; /**< Reserved for 32-bit alignment */
} Config_SysInfo_NonPersist_t;

/** RW data pertaining to the system */
typedef struct Config_SysInfo_RW_t
{
    uint8_t             sysConfig1;             /**< System configuration flags. Use @ref SystemConfig1Flags_t as bit masks. */

    uint8_t             reserved[3];            /**< 32-bit alignment */
} Config_SysInfo_RW_t;

/** Const data pertaining to the system */
typedef struct Config_SysInfo_RO_t
{
    ConfigDataHeader_t  configDataHeader;       /**< Header */

    // Identification values
    uint8_t             hardwareId;             /**< Identifies the HW platform this firmware is designed for */
    uint8_t             firmwareId;             /**< Identifies the FW version that is running on the system */
    uint16_t            vendorId;               /**< Vendor ID */
    uint16_t            productId;              /**< Product ID */
    uint16_t            versionId;              /**< Version number (BCD) */
    uint32_t            firmwareRevision;       /**< Provides granular information about which firmware is running */

    uint32_t            persistentStartRawAddress;	/**< The platform-specific, memory-mapped address for the start of Persistent Storage */

    uint32_t            globalROConfigRawAddress;   /**< The platform-specific, memory-mapped address for the start of the read-only global config data. Saved in native-endian order */
    uint32_t            globalRWConfigRawAddress;   /**< The platform-specific, memory-mapped address for the start of the read-write global config data. Saved in native-endian order */
    uint32_t            *globalPersistentConfigRawAddressPtr;   /**< A pointer to the platform-specific, memory-mapped address for the start of the read-write global config data as saved to flash. Saved in native-endian order */
    uint8_t             isBigEndian;            /**< Tells whether or not raw data reads/writes should be interpreted in little or big endian format. See @ref SystemConfig_Endianness_t for values. */

    uint8_t				reserved1[3];			/**< Reserved for alignment */

    uint16_t            coreFwVersion_Major;    /**< CoreFW Major Version. Significant changes to feature set */
    uint16_t            coreFwVersion_Minor;    /**< CoreFW Minor Version. Bug fixes and minor feature changes */

} Config_SysInfo_RO_t;
#pragma pack()

#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_SysInfo_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_SysInfo_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_SysInfo_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_SYS_INFO_H__


#ifdef __cplusplus
}
#endif
