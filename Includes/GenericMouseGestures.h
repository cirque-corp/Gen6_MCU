/** @file */
#ifndef __GENERIC_MOUSE_GESTURES_H__
#define __GENERIC_MOUSE_GESTURES_H__

#include <stdint.h>
#include <stdbool.h>
#include "Config_GenericMouseGestures.h"
#include "ContactAndGestureData.h"

/** Input and output data to be used by Generic Mouse Gestures */
typedef struct {
    bool isForPS2;          /**< Input to indicate if data should be processed for PS/2 mode */
    bool panInvert;         /**< Input to invert the direction of pan delta values */
    int8_t xDeltaAccum;     /**< Input/Output for relative mode mouse movements */
    int8_t yDeltaAccum;     /**< Input/Output for relative mode mouse movements */
    int8_t xPanDeltaAccum;  /**< Input/Output for relative mode scroll action */
    int8_t yPanDeltaAccum;  /**< Input/Output for relative mode scroll action */
    int8_t pinchDeltaAccum;  /**< Input/Output for relative mode pinch action */

    bool inhibitDeltas;     /**< Input to force inhibit of cursor deltas */
    bool inhibitTaps;       /**< Input to force inhibit of tap gestures */

    bool PriButton : 1;     /**< Input/Output to indicate gesture primary button action */
    bool SecButton : 1;     /**< Input/Output to indicate gesture secondary button action */
    bool TapSingle : 1;     /**< Input/Output to indicate gesture primary button tap action */
    bool TapSingSec : 1;    /**< Input/Output to indicate gesture secondary button tap action */
    bool TapDouble : 1;     /**< Input/Output to indicate gesture primary button double tap action */
} GenericMouseGestures_Data_t;


/** Function pointer type for the Generic Mouse Gestures Reset routine */
typedef void( *GenericMouseGestures_Reset_t )( const Config_GenericMouseGestures_RO_t *configReadOnly );
/** Function pointer type for the Generic Mouse Gestures ProcessFrame routine */
typedef void( *GenericMouseGestures_ProcessFrame_t )( Contacts_t *contacts, GenericMouseGestures_Data_t *mouseData );

/** Reset the state of the Generic Mouse Gesture code.
 *  @param configReadOnly A pointer to the @ref Config_GenericMouseGestures_RO_t structure for this instance.
 */
void GenericMouseGestures_FullFeatured_Reset(const Config_GenericMouseGestures_RO_t *configReadOnly);
/** The main processing routine for Generic Mouse Gestures that is called when new contacts data is available.
 *  @param contacts A pointer to the most recent contact data
 *  @param mouseData A structure containing state information that must be kept from iteration to iteration.
 */
void GenericMouseGestures_FullFeatured_ProcessFrame(Contacts_t *contacts, GenericMouseGestures_Data_t *mouseData);

/** Reset the state of the Generic Mouse Gesture code.
 *  @param configReadOnly A pointer to the @ref Config_GenericMouseGestures_RO_t structure for this instance.
 */
void GenericMouseGestures_NoTwoRest_Reset(const Config_GenericMouseGestures_RO_t *configReadOnly);
/** The main processing routine for Generic Mouse Gestures that is called when new contacts data is available.
 *  @param contacts A pointer to the most recent contact data
 *  @param mouseData A structure containing state information that must be kept from iteration to iteration.
 */
void GenericMouseGestures_NoTwoRest_ProcessFrame(Contacts_t *contacts, GenericMouseGestures_Data_t *mouseData);

/** Reset the state of the Generic Mouse Gesture code.
 *  @param configReadOnly A pointer to the @ref Config_GenericMouseGestures_RO_t structure for this instance.
 */
void GenericMouseGestures_NoTwoRest_NoPan_Reset(const Config_GenericMouseGestures_RO_t *configReadOnly);
/** The main processing routine for Generic Mouse Gestures that is called when new contacts data is available.
 *  @param contacts A pointer to the most recent contact data
 *  @param mouseData A structure containing state information that must be kept from iteration to iteration.
 */
void GenericMouseGestures_NoTwoRest_NoPan_ProcessFrame(Contacts_t *contacts, GenericMouseGestures_Data_t *mouseData);

/** Reset the state of the Generic Mouse Gesture code.
 *  @param configReadOnly A pointer to the @ref Config_GenericMouseGestures_RO_t structure for this instance.
 */
void GenericMouseGestures_NoTwoRest_NoPan_NoDrag_Reset(const Config_GenericMouseGestures_RO_t *configReadOnly);
/** The main processing routine for Generic Mouse Gestures that is called when new contacts data is available.
 *  @param contacts A pointer to the most recent contact data
 *  @param mouseData A structure containing state information that must be kept from iteration to iteration.
 */
void GenericMouseGestures_NoTwoRest_NoPan_NoDrag_ProcessFrame(Contacts_t *contacts, GenericMouseGestures_Data_t *mouseData);


/** Reset the state of the Generic Mouse Gesture code.
*  @param configReadOnly A pointer to the @ref Config_GenericMouseGestures_RO_t structure for this instance.
*/
void GenericMouseGestures_NoTwoRest_NoPan_NoMechButton_Reset(const Config_GenericMouseGestures_RO_t *configReadOnly);
/** The main processing routine for Generic Mouse Gestures that is called when new contacts data is available.
*  @param contacts A pointer to the most recent contact data
*  @param mouseData A structure containing state information that must be kept from iteration to iteration.
*/
void GenericMouseGestures_NoTwoRest_NoPan_NoMechButton_ProcessFrame(Contacts_t *contacts, GenericMouseGestures_Data_t *mouseData);

#endif //__GENERIC_MOUSE_GESTURES_H__
