/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_HANDLER__LIGHT_ZONES_H__
/** @cond GUARD_MACRO */
#define __HID_HANDLER__LIGHT_ZONES_H__    /**< Guard macro */
/** @endcond */

#include "Hid.h"
#include "HidReports.h"
#include "Config_HidHandler_LightZones.h"

    /** Library-provided HID input report formatter */
    extern const Hid_InputFormatter_t HidReports_LightZones;

/** Initialization function for the Light Zones system.
 *  @param configRO A pointer to the initialized Read-only config structure.
 *  @param formatterPair A pointer to a @ref Hid_Input_ContextFormatterPair_t structure so this function can populate its members
 *  @return osOK if successful. Otherwise, error.
 */
osStatus HidLightZones_Init( const Config_HidHandler_LightZones_RO_t *configRO, Hid_Input_ContextFormatterPair_t *formatterPair );


/** Function call to change the Light Zone state by FW instead of by corner tap.
 *  @param configRO A pointer to the initialized Read-only config structure.
 *  @param newState The new LightZone state requested by FW.
 */
void HidLightZones_ChangeState( const Config_HidHandler_LightZones_RO_t *configRO, LightZoneState_t newState );


/** A Platform-provided function used to forward the Light Zone state change to other systems
 *  @param currentState The current state of the LightZones
 */
void HidLightZones_StateChanged_Callback( LightZoneState_t currentState );

/** A Platform-provided function used to query the project if LightZones can be used
 *  @return True if OK to activate, False if not
 */
bool HidLightZones_CanZoneActivate_Callback( void );

#endif //__HID_HANDLER__LIGHT_ZONES_H__


#ifdef __cplusplus
}
#endif
