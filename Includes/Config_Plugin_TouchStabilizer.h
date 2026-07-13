/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_PLUGIN_TOUCH_STABILIZER_H__
/** @cond GUARD_MACRO */
#define __CONFIG_PLUGIN_TOUCH_STABILIZER_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_PLUGIN_TOUCH_STABILIZER_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_PLUGIN_TOUCH_STABILIZER_INIT_HEADER(instance, NonPersist) \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_NON_PERSIST(CfgId_TouchStabilzer, instance, sizeof(Config_Plugin_TouchStabilizer_RO_t), CONFIG_PLUGIN_TOUCH_STABILIZER_SCHEMA_VALUE, NonPersist)}

/** Read-only configuration init helper for stabilization edge */
#define CONFIG_PLUGIN_TOUCH_STABILIZER_INIT_EDGE(MinX, MaxX, MinY, MaxY) \
    .XEdgeStabilizerMin = MinX,   \
    .XEdgeStabilizerMax = MaxX,   \
    .YEdgeStabilizerMin = MinY,   \
    .YEdgeStabilizerMax = MaxY

/** Set stabilizer edge to consistent distance from physical edge */
#define CONFIG_PLUGIN_TOUCH_STABILZER_EDGE_DISTANCE_TENTHS_MM(x_10mm, y_10mm) \
	.XEdgeStabilizerMin = (uint16_t)((x_10mm) * DIMENSION_IMAGE_X * 256 / PHYSICAL_X_TENTHS_OF_MM ), \
	.XEdgeStabilizerMax = (uint16_t)((PHYSICAL_X_TENTHS_OF_MM - (x_10mm)) * 10 * DIMENSION_IMAGE_X * 256 / PHYSICAL_X_TENTHS_OF_MM ), \
	.YEdgeStabilizerMin = (uint16_t)((y_10mm) * DIMENSION_IMAGE_Y * 256 / PHYSICAL_Y_TENTHS_OF_MM ), \
	.YEdgeStabilizerMax = (uint16_t)((PHYSICAL_Y_TENTHS_OF_MM - (y_10mm)) * 10 * DIMENSION_IMAGE_Y * 256 / PHYSICAL_Y_TENTHS_OF_MM )

/** Read-only configuration init helper for stabilization distance tuning */
#define CONFIG_PLUGIN_TOUCH_STABILIZER_INIT_TUNING(Stick, SlipIn) \
    .StickDistance = Stick,   \
    .SlipInDistance = SlipIn

/** Set stabilizer distance tuning based on millimeters */
#define CONFIG_PLUGIN_TOUCH_STABILIZER_TUNING_TENTHS_MM(Stick_10mm, SlipIn_10mm) \
    .StickDistance = ((Stick_10mm) * DIMENSION_IMAGE_X * 256 / PHYSICAL_X_TENTHS_OF_MM ), \
    .SlipInDistance = ((SlipIn_10mm) * DIMENSION_IMAGE_X * 256 / PHYSICAL_X_TENTHS_OF_MM )

/** Bitmask values to be used with the flags element of @ref Config_Plugin_TouchStabilizer_NonPersist_t */
typedef enum {
    TouchStabilizer_Disable = 1 << 0,
    TouchStabilizer_DisableStabilizeEdges = 1 << 1,
} Config_Plugin_TouchStabilizer_Flags_t;

/** State values used in the stableState values */
typedef enum Config_Plugin_TouchStabilizer_States_t
{
    TouchStabilizer_State_Idle     = 0,
    TouchStabilizer_State_Still    = 1,
    TouchStabilizer_State_Converge = 2,
} Config_Plugin_TouchStabilizer_States_t;

/** Just the data from a @ref Contacts_t structure tha the plugin needs to save. */
typedef struct
{
    uint8_t         contactValidMask;                       /**< A mask to indicate which contacts are valid points */
    ContactData_t   contacts[NUM_OF_TRACKABLE_CONTACTS];    /**< Contact XY data. Use contactValidMask to determine if valid */
} TouchStabilizer_Contacts_t;

#pragma pack(1)

/** Non-persistent data pertaining to a set of Touch Stabilizer settings */
typedef struct {
    uint8_t flags;                                  /**< A bitmask to control TouchStabilizer's behavior. Use @ref Config_Plugin_TouchStabilizer_Flags_t */
    int8_t stableState[NUM_OF_TRACKABLE_CONTACTS];  /**< Stabilizer state of each contact. @ref Config_Plugin_TouchStabilizer_States_t */
    TouchStabilizer_Contacts_t lastResults;         /**< Resulting Contacts structure from previous call */
    TouchStabilizer_Contacts_t lastInput;           /**< Input Contacts structure from previous call */
    uint8_t	reserved[4 - ((sizeof(uint8_t) + sizeof(int8_t) * NUM_OF_TRACKABLE_CONTACTS + sizeof(TouchStabilizer_Contacts_t) * 2 ) % 4)]; 	/**< Reserved for byte alignment */
} Config_Plugin_TouchStabilizer_NonPersist_t;

/** Const data pertaining to a set of Touch Stabilizer settings */
typedef struct {
    ConfigDataHeader_t                          configDataHeader;   /**< Header */

    uint16_t    XEdgeStabilizerMin;     /**< Define edges of touchpad. If contact starts in the edge, it will not be stabilized. TouchStabilizer_DisableStabilizeEdges flag must be set */
    uint16_t    XEdgeStabilizerMax;     /**< Define edges of touchpad. If contact starts in the edge, it will not be stabilized. TouchStabilizer_DisableStabilizeEdges flag must be set */
    uint16_t    YEdgeStabilizerMin;     /**< Define edges of touchpad. If contact starts in the edge, it will not be stabilized. TouchStabilizer_DisableStabilizeEdges flag must be set */
    uint16_t    YEdgeStabilizerMax;     /**< Define edges of touchpad. If contact starts in the edge, it will not be stabilized. TouchStabilizer_DisableStabilizeEdges flag must be set */

    uint8_t     StickDistance;          /**< That distance a contact must move from its previous location in order to stop the stabilization feature */
    uint8_t     SlipInDistance;         /**< Slip in distance */

    uint8_t     reserved[2];            /**< 32-bit alignment */
} Config_Plugin_TouchStabilizer_RO_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Plugin_TouchStabilizer_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_Plugin_TouchStabilizer_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_PLUGIN_TOUCH_STABILIZER_H__


#ifdef __cplusplus
}
#endif
