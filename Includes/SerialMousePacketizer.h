/** @file */

#ifndef __SERIAL_MOUSE_PACKETIZER_H_INCL__
#define __SERIAL_MOUSE_PACKETIZER_H_INCL__

#include "ContactAndGestureData.h"
#include "GenericMouseGestures.h"
#include "Config_HidReports_Mouse.h"

/** SerialMouse Packetizer context data structure */
typedef struct SerialMousePacketizerData_t
{
    GenericMouseGestures_Reset_t        mouseResetFunc;     /**< The Reset function for Generic Mouse Gestures to be used */
    GenericMouseGestures_ProcessFrame_t mouseProcessFunc;   /**< The Process function for Generic Mouse Gestures to be used */
    const Config_HidReports_Mouse_RO_t  *mouseConfigRO;     /**< A pointer containing mouse report config data */
    GenericMouseGestures_Data_t         mouseData;          /**< Generic Mouse Gestures context data */

    int8_t  doubleTapCounter;   /**< A signed counter to help with double tap timing. If negative, increment but don't output button. If positive, output button, but only until time limit is reached */

    int8_t  lastXDelta;     /**< Previous relative mode mouse movements */
    int8_t  lastYDelta;     /**< Previous relative mode mouse movements */
    int8_t  lastXPanDelta;  /**< Previous relative mode scroll action */
    int8_t  lastYPanDelta;  /**< Previous relative mode scroll action */
    uint8_t lastButtons;    /**< Previous button state */

    uint32_t lastReportTimestampUs;/**< Timestamp of last of last sent report */

} SerialMousePacketizerData_t;


/** SerialMouse Packetizer initialization
 *  @param mouseConfigRO A pointer containing mouse report config data
 *  @param mouseResetFunction The Reset function to the version of Mouse Gestures that should be used
 *  @param mouseProcessFrameFunction The Process function to the version of Mouse Gestures that should be used
 */
void SerialMousePacketizer_Init( const Config_HidReports_Mouse_RO_t *mouseConfigRO, GenericMouseGestures_Reset_t mouseResetFunction, GenericMouseGestures_ProcessFrame_t mouseProcessFrameFunction );

/** Process contact data for possible SerialMouse data transmission
 *  @param contacts A pointer to recently generated contact information
 */
void SerialMousePacketizer_ProcessNewContacts( Contacts_t *contacts );

/** Clear mouse accumulator values */
void SerialMousePacketizer_ClearAccumulators( void );


#endif //__SERIAL_MOUSE_PACKETIZER_H_INCL__
