/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONTACT_AND_GESTURE_DATA_H__
/** @cond GUARD_MACRO */
#define __CONTACT_AND_GESTURE_DATA_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

/** Maximum number of reported contacts */
#define NUM_OF_TRACKABLE_CONTACTS   (5)

#if ((DEBUG_TRACING == 1) || defined(ENABLE_TRACING)) && (DEBUG_PALM_TYPE == 1)
#define P_SETTLE  ( 1)
#define P_NORMAL  ( 2)
#define P_PALM    ( 3)
#define P_MERGED  ( 4)
#define P_EDGE    ( 5)
#define P_CORNER  ( 6)
#define P_CURTAIN ( 7)
#define P_INIT    ( 8)
#define P_UNKNOWN (15)
#endif

/** Contact's X/Y coordinates */
typedef struct
{
    uint16_t    x;  /**< X coordinate value */
    uint16_t    y;  /**< Y coordinate value */
} ContactData_t;

/** Contact's dimensions */
typedef struct Dimensions_t
{
    uint16_t    width;  /**< Width of the contact */
    uint16_t    height; /**< Height of the contact */
} Dimensions_t;

/** Data related to detected contacts */
typedef struct
{
    uint8_t         contactValidMask;                       /**< A mask to indicate which contacts are valid points */
    uint8_t         smallContactMask;                       /**< A mask to indicate which contacts are likely to be pens */
    uint8_t         largeContactMask;                       /**< A mask to indicate which contacts are likely to be palms */
    uint8_t         artificialLiftoffMask;                  /**< A mask to that a contact has been marked invalid for a reason other than palming */
    uint8_t         matureContactMask;                      /**< A mask to indicate which contacts are older and have passed initial Palm scanning */
    uint8_t         z[NUM_OF_TRACKABLE_CONTACTS];           /**< A measure of signal strength for each contact */
    ContactData_t   contacts[NUM_OF_TRACKABLE_CONTACTS];    /**< Contact XY data. Use contactValidMask to determine if valid */
    uint16_t        peakSensitivityX;                       /**< Greatest sum of X rows. Optional */
    uint16_t        peakSensitivityY;                       /**< Greatest sum of Y columns. Optional */
    uint32_t        timestampUs;                            /**< Timestamp of measurement set in micro-seconds */
    uint16_t        buttons;                                /**< Bitmask of active buttons. Use @ref CRQ_ButtonMask_t members as masks */
    uint8_t         contactArea[NUM_OF_TRACKABLE_CONTACTS]; /**< Area of contact, in Q5.3 format, in number of touchpad cells */
#if ((DEBUG_TRACING == 1) || defined(ENABLE_TRACING)) && (DEBUG_PALM_TYPE == 1)
    uint16_t        palmTypeContactMask;                     /**< A mask to indicate why a contact was palmed */
#endif
#if (CONTACTS_USE_DIMENSIONS == 1)
    Dimensions_t    dimensions[NUM_OF_TRACKABLE_CONTACTS];  /**< Dimensions of each valid contact. Values should track with with X/Y coordinates units. (ie Raw counts or Logical counts)*/
#endif //(CONTACTS_USE_DIMENSIONS == 1)
} Contacts_t;


#endif //__CONTACT_AND_GESTURE_DATA_H__


#ifdef __cplusplus
}
#endif
