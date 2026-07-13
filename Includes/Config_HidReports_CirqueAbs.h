/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_HID_REPORTS_CIRQUE_ABS_H__
/** @cond GUARD_MACRO */
#define __CONFIG_HID_REPORTS_CIRQUE_ABS_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_HID_REPORTS_CIRQUE_ABS_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_HID_REPORTS_CIRQUE_ABS_INIT_HEADER(rwData) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW(CfgId_HidReport_CirqueAbs, 0, sizeof(Config_HidReports_CirqueAbs_RO_t), CONFIG_HID_REPORTS_CIRQUE_ABS_SCHEMA_VALUE, rwData)}

/** Configuration data init helper */
#define CONFIG_HID_REPORTS_CIRQUE_ABS_INIT_RW(EnableAdvancedABS, FZScalar_Q8) \
    .enableAdvancedAbsData = (EnableAdvancedABS) ? true:false,   \
    .fzScalar = FZScalar_Q8

#pragma pack(1)

/** Const data pertaining to a set of CirqueABS settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_HidReports_CirqueAbs_RO_t;

/** RW data pertaining to a set of CirqueABS settings */
typedef struct {
    uint8_t     enableAdvancedAbsData;  /**< Enable populating the advanced ABS data fields */
    uint16_t    fzScalar;               /**< Q8 formatted scalar value to be applied to ABS Z data (eg for 2.5 scalar put (2.5 * 256) ==  640) */

    uint8_t     reserved[1];            /**< 32-bit alignment */
} Config_HidReports_CirqueAbs_RW_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_HidReports_CirqueAbs_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_HidReports_CirqueAbs_RO_t, 4); /**< config must be aligned to 32-bit boundary */
#endif //__CONFIG_HID_REPORTS_CIRQUE_ABS_H__


#ifdef __cplusplus
}
#endif
