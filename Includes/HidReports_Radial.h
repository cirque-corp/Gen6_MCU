/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_REPORTS_RADIAL_H__
/** @cond GUARD_MACRO */
#define __HID_REPORTS_RADIAL_H__ /**< Guard macro */
/** @endcond */

#include "HidReports.h"
#include "GenericMouseGestures.h"

/** HID Reports Radial Unit Scale constant (I do think that is self documenting, yes) */
#define HID_REPORTS_RADIAL_UNIT_SCALE (3600)

/** Report descriptor for Radial data */
#define HID_REPORTS_DESCRIPTOR_RADIAL        \
    0x05, 0x01,     /* USAGE_PAGE (Generic Desktop)          */ \
        0x09, 0x0e,     /* USAGE (System Multi-Axis Controller)                      */ \
        0xa1, 0x01,     /* COLLECTION (Application)         */ \
        0x85, HID_Rep_ID_Radial,     /*   REPORT_ID (Radial Controller)                */ \
        0x05, 0x0d,     /*   USAGE_PAGE (Digitizers)*/ \
        0x09, 0x21,     /*   USAGE (Puck)                 */ \
        0xa1, 0x00,     /*   COLLECTION (Physical)*/ \
        0x05, 0x09,     /*     USAGE_PAGE (Buttons)           */ \
        0x09, 0x01,     /*     USAGE (Button 1)*/ \
        0x95, 0x01,     /*     REPORT_COUNT (1)*/ \
        0x75, 0x01,     /*     REPORT_SIZE (1)   */ \
        0x15, 0x00,     /*     LOGICAL_MINIMUM (0)      */ \
        0x25, 0x01,     /*     LOGICAL_MAXIMUM (1)         */ \
        0x81, 0x02,     /*     INPUT (Data,Var,Abs)*/ \
        0x05, 0x01,     /*     USAGE_PAGE (Generic Desktop)          */ \
        0x09, 0x37,     /*     USAGE (Dial)*/ \
        0x95, 0x01,     /*     REPORT_COUNT (1)*/ \
        0x75, 0x0f,     /*     REPORT_SIZE (15)  */ \
        0x55, 0x0f,     /*     UNIT_EXPONENT (-1)           */ \
        0x65, 0x14,       /*     UNIT (Degrees, English Rotation)        */ \
        0x36, 0xf0, 0xf1,   /*     PHYSICAL_MINIMUM (-3600)         */ \
        0x46, 0x10, 0x0e,   /*     PHYSICAL_MAXIMUM (3600)      */ \
        0x16, 0xf0, 0xf1,   /*     LOGICAL_MINIMUM (-3600)      */ \
        0x26, 0x10, 0x0e,   /*     LOGICAL_MAXIMUM (3600)        */ \
        0x81, 0x06,     /*     INPUT (Data,Var,Rel)  */ \
        0xc0,           /*   END_COLLECTION*/ \
        0xc0           /* END_COLLECTION*/

/** currently hardcoded max size of least change buffer */
#define NUM_POS_HIST_VALS       4

/** for jitter filter */
typedef struct _JitterFilterData
{
    uint16_t LastValue; /**< Previous raw value */
    int8_t LastDir;     /**< Tracks the direction coordinates were going last. +1 for positive direction, -1 for negative */
    int8_t DirSame;     /**< A counter to track iterations where the directions were the same */
    int8_t DirOpposite; /**< A counter to track iterations where the directions were the opposite */
    uint16_t Filtered;  /**< The end-result, filtered value */
    uint16_t Magnitude; /**< The absolute value of the difference between old and new coordinate */

} JitterFilterData;

/** for combination of filters used in Dial */
typedef struct _ComboFilterData
{
    unsigned short XPosHistory[NUM_POS_HIST_VALS];  /**< Position history used in the least change filter */
    unsigned short YPosHistory[NUM_POS_HIST_VALS];  /**< Position history used in the least change filter */

    unsigned short FilteredX;                       /**< filtered X */
    unsigned short FilteredY;                       /**< filtered Y */

    unsigned short LeastChangeXHist;                /**< Result of least change filter */
    unsigned short LeastChangeYHist;                /**< Result of least change filter */                                 

    signed char FilterExponent;                     /**< Tuning value for filter.Larger value tends to filter more heavily */

    JitterFilterData XJitterFilterData;             /**< Data for jitter filter */
    JitterFilterData YJitterFilterData;             /**< Data for jitter filter */

} ComboFilterData;

/** A structure with all runtime variables needed by the Radial HID report code */
typedef struct HidReports_Radial_Ctx_t {
    ComboFilterData CentFilterData; /**< for filters when predefined center */
    ComboFilterData SwirlFilterData; /**< for filters when motion defined center */

    uint8_t lastValidMask; /**< save to compute new touchdown */

    int32_t dial_ax; /**< saved first point (with second point makes first segment) */
    int32_t dial_ay; /**< saved first point (with second point makes first segment) */
    int32_t dial_bx; /**< saved second point */
    int32_t dial_by; /**< saved second point */
    int8_t dial_lastCross; /**< saved to provide hysteresis check */
    
    bool LastTapSingleSentValue;                /**< Value of button the last time a packet was sent */
    GenericMouseGestures_Data_t gestureData;    /**< Gesture code context structure */

} HidReports_Radial_Ctx_t;

/** HID report formatter for Radial data */
extern const Hid_InputFormatter_t   HidReports_Radial;

/** Initialization function for the Hid Reports Radial context structure.
 *  This must be called before calling the Init function in @ref Cirque_Hid.
 *  @param projectAllocatedRadialContext A pointer to a RAM structure allocated by the project to be used as the context structure.
 *  @param formatterPair A pointer to a @ref Hid_Input_ContextFormatterPair_t structure so this function can populate its members
 *  @param gestureConfigRO A pointer to the config structure for relative mode gestures
 *  @return osOK if successful, otherwise a failure
 */
osStatus HidReports_Radial_Init(HidReports_Radial_Ctx_t *projectAllocatedRadialContext, Hid_Input_ContextFormatterPair_t *formatterPair, const Config_GenericMouseGestures_RO_t *gestureConfigRO);

#endif // __HID_REPORTS_RADIAL_H__


#ifdef __cplusplus
}
#endif
