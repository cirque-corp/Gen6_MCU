/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_FEED_CONTROL_H__
/** @cond GUARD_MACRO */
#define __CONFIG_FEED_CONTROL_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_FEED_CONTROL_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_FEED_CONTROL_INIT_HEADER(rwData) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW(CfgId_FeedControl, 0, sizeof(Config_FeedControl_RO_t), CONFIG_FEED_CONTROL_SCHEMA_VALUE, rwData)}

/** Configuration data init helper */
#define CONFIG_FEED_CONTROL_INIT_RW( EnableLinearCorrection ) \
    .feedConfig1 = ((EnableLinearCorrection) ? FeedConfig1_LinearCorrectionEnabled : 0)

/** Feed Control setup */
#define CONFIG_FEED_CONTROL_PRI_SEC_FEED( PrimaryFeed, SecondaryFeed ) \
    .feedConfig2 = ( (FeedConfig2_PrimaryFeedMask & PrimaryFeed) << FeedConfig2_PrimaryFeedShift ) | \
	               ( (FeedConfig2_SecondaryFeedMask & SecondaryFeed) << FeedConfig2_SecondaryFeedShift )

/** Feed Control Enable setup */
#define CONFIG_FEED_CONTROL_FEED_ENABLE( EnableFeedMask ) \
    .feedConfig3 = EnableFeedMask

/** Feed Control Enable setup */
#define CONFIG_FEED_CONTROL_FEED_DATA_FORMAT( FormatMask ) \
    .feedConfig4 = FormatMask


/** Enum of real interface bus types and symbolic types (e.g. primary, secondary, etc.) */
typedef enum FeedInterface
{
    /* The enum value of the real types are their bit order
       in several of the config registers below. */
    PS2_FEED_INTERFACE = 0,
    I2C_FEED_INTERFACE = 1,
    USB_FEED_INTERFACE = 2,

    PRIMARY_FEED_INTERFACE = 10,
    SECONDARY_FEED_INTERFACE = 11,
    UNUSED_FEED_INTERFACE = 0xFF

} FeedInterface;


/** Bitmask values for feedConfig1 register */
typedef enum Config_FeedConfig1_t
{
    FeedConfig1_Unused_01 = 0x01,
    FeedConfig1_Unused_02 = 0x02,
	FeedConfig1_LinearCorrectionEnabled = 0x04,
    FeedConfig1_Unused_08 = 0x08,
    FeedConfig1_Unused_10 = 0x10,
} Config_FeedConfig1_t;

/** Bitmask values for feedConfig2 register */
typedef enum Config_FeedConfig2_t
{
    FeedConfig2_PrimaryFeedMask = 0x03,
    FeedConfig2_PrimaryFeedShift = 0,

    FeedConfig2_SecondaryFeedMask = 0x0C,
    FeedConfig2_SecondaryFeedShift = 2,

    FeedConfig2_LockDataPort = 0x10,
    FeedConfig2_DataPort_Primary0_Secondary1 = 0x20,
    FeedConfig2_40 = 0x40,
    FeedConfig2_80 = 0x80,

} Config_FeedConfig2_t;

/** Bitmask values for feedConfig3 register */
typedef enum Config_FeedConfig3_t
{
    FeedConfig3_PS2_FeedEnable = 0x01,
    FeedConfig3_I2C_FeedEnable = 0x02,
    FeedConfig3_USB_FeedEnable = 0x04,
    FeedConfig3_08 = 0x08,
    FeedConfig3_PS2_InterfacePriority = 0x10,
    FeedConfig3_I2C_InterfacePriority = 0x20,
    FeedConfig3_USB_InterfacePriority = 0x40,
    FeedConfig3_80 = 0x80,

} Config_FeedConfig3_t;

/** Bitmask values for feedConfig4 register */
typedef enum Config_FeedConfig4_t
{
    FeedConfig4_PS2_DataType_Rel0_Abs1 = 0x01,
    FeedConfig4_PS2_DataType_Norm0_Adv1 = 0x02,
	FeedConfig4_PS2_DataType_Relative = 0,
	FeedConfig4_PS2_DataType_Absolute = FeedConfig4_PS2_DataType_Rel0_Abs1,
	FeedConfig4_PS2_DataType_Normal = 0,
	FeedConfig4_PS2_DataType_Advanced = FeedConfig4_PS2_DataType_Norm0_Adv1,

    FeedConfig4_I2C_DataType_Rel0_Abs1 = 0x04,
    FeedConfig4_I2C_DataType_Norm0_Adv1 = 0x08,
	FeedConfig4_I2C_DataType_Relative = 0,
	FeedConfig4_I2C_DataType_Absolute = FeedConfig4_I2C_DataType_Rel0_Abs1,
	FeedConfig4_I2C_DataType_Normal = 0,
	FeedConfig4_I2C_DataType_Advanced = FeedConfig4_I2C_DataType_Norm0_Adv1,

    FeedConfig4_USB_DataType_Rel0_Abs1 = 0x10,
    FeedConfig4_USB_DataType_Norm0_Adv1 = 0x20,
	FeedConfig4_USB_DataType_Relative = 0,
	FeedConfig4_USB_DataType_Absolute = FeedConfig4_PS2_DataType_Rel0_Abs1,
	FeedConfig4_USB_DataType_Normal = 0,
	FeedConfig4_USB_DataType_Advanced = FeedConfig4_PS2_DataType_Norm0_Adv1,

    FeedConfig4_40 = 0x40,
    FeedConfig4_80 = 0x80,
} Config_FeedConfig4_t;


#pragma pack(1)

/** Const data pertaining to a set of Feed Control settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_FeedControl_RO_t;

/** RW data pertaining to a set of Feed Control settings */
typedef struct {
    uint8_t     feedConfig1;    /**< Settings flags for controlling the feed (Use @ref Config_FeedConfig1_t as mask values) */
    uint8_t     feedConfig2;    /**< Settings flags for controlling the feed (Use @ref Config_FeedConfig2_t as mask values) */
    uint8_t     feedConfig3;    /**< Settings flags for controlling the feed (Use @ref Config_FeedConfig3_t as mask values) */
    uint8_t     feedConfig4;    /**< Settings flags for controlling the feed (Use @ref Config_FeedConfig4_t as mask values) */

} Config_FeedControl_RW_t;
#pragma pack()

#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_FeedControl_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_FeedControl_RO_t, 4); /**< config must be aligned to 32-bit boundary */
#endif //__CONFIG_FEED_CONTROL_H__


#ifdef __cplusplus
}
#endif
