/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_PLUGIN_XYF_TRACK_H__
/** @cond GUARD_MACRO */
#define __CONFIG_PLUGIN_XYF_TRACK_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_PLUGIN_XYF_TRACK_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_HEADER(instance, rwData) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW(CfgId_XYFTrack, instance, sizeof(Config_Plugin_XYFTrack_RO_t), CONFIG_PLUGIN_XYF_TRACK_SCHEMA_VALUE, rwData)}

/** Configuration header init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_MISC_CONFIG(EnableDynamicMaskScalar, CombineSurroundedContacts, PalmSettleWhileTracking, CombinePlateauContacts, CenterPalmMask) \
    .miscConfig = (uint8_t)(\
        ((EnableDynamicMaskScalar) ? MiscConfig_EnableDynamicMaskScalar : 0) | \
        ((CombineSurroundedContacts) ? MiscConfig_EnableCombineSurroundedContacts : 0) | \
        ((PalmSettleWhileTracking) ? MiscConfig_EnablePalmSettleForTracking : 0) | \
        ((CombinePlateauContacts) ? MiscConfig_EnableCombinePlateauContacts : 0) | \
        ((CenterPalmMask) ? MiscConfig_CenterPalmMaskOnGrid : 0) \
    )

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_FINGER_CONTROL_FLAGS(ConvergenceReps, bVelocityTracking, bSeedNS, bSeedEW, bStabilize, bCorrectEdge)    \
    .fingerControl = (uint8_t)(\
        (ConvergenceReps & FingerControl_ConvergenceRepsMask) |\
        ((bVelocityTracking) ? FingerControl_VelocityTracking : 0) |\
        ((bSeedNS) ? FingerControl_SeedNS : 0) |\
        ((bSeedEW) ? FingerControl_SeedEW : 0) |\
        ((bStabilize) ? FingerControl_Stabilize : 0) |\
        ((bCorrectEdge) ? FingerControl_CorrectEdge : 0) \
    )

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_CONTROL_FLAGS(SettleTime, bEdgeMovement, bCornerAllowMulti, bStickyNormal, bDisableRejection, bMultiFingerPerFrame, bKilroyResting)    \
    .palmControl = (uint8_t)(\
        (SettleTime & PalmControl_PalmTimeSettleMask) |\
        ((bEdgeMovement) ? PalmControl_PalmEdgeMovement : 0) |\
        ((bCornerAllowMulti) ? PalmControl_PalmCornerAllowMulti : 0) |\
        ((bStickyNormal) ? PalmControl_PalmStickyNormal : 0) |\
        ((bDisableRejection) ? PalmControl_PalmDisableRejection : 0) |\
        ((bMultiFingerPerFrame) ? PalmControl_MultiFingerPerFrame : 0) |\
        ((bKilroyResting) ? PalmControl_KilroyResting : 0)  \
    )

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_CONTROL_2_FLAGS(bEnablePalmRegions)    \
    .palmControl2 = (uint8_t)(\
        ((bEnablePalmRegions) ? PalmControl2_EnablePalmRegionCheck : 0)  \
    )

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_FINGER_THRESHOLDS(FingerSeed, DownBottom, DownRange, DownStep, MaxUpSeek, UpCheck) \
    .detectFingerSeed = FingerSeed, \
    .downBottom = DownBottom,   \
    .downRange = DownRange, \
    .downStep = DownStep,   \
    .maxUpSeek = MaxUpSeek, \
    .upCheck = UpCheck, \
    .downBottomPalm = DownBottom

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_MASK_SCALARS(x,y) \
    .maskScalarX = x,   \
    .maskScalarY = y

/** Set mask scalars based on pitch and requested mask cone radius.
 *  This requires that PHYSICAL_X/Y_TENTHS_OF_MM, DIMENSION_IMAGE_X and 
 *  DIMENSION_IMAGE_Y are already defined. */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_MASK_SCALARS_BASED_ON_MASK_RADIUS_MM(radius) \
    .maskScalarX = 125 * PHYSICAL_X_TENTHS_OF_MM / DIMENSION_IMAGE_X / 10 / (radius),   \
    .maskScalarY = 125 * PHYSICAL_Y_TENTHS_OF_MM / DIMENSION_IMAGE_Y / 10 / (radius)

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_TIMES(CornerTimeout, RejectionTimeout, StickyNormalTime)  \
    .palmCornerTimeout = CornerTimeout, \
    .palmRejectionTimeout = RejectionTimeout,   \
    .palmStickyNormalTime = StickyNormalTime

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_MASKS(X0, X1, X2, X3, X4) \
    .palmMaskX0 = X0,   \
    .palmMaskX1 = X1,   \
    .palmMaskX2 = X2,   \
    .palmMaskX3 = X3,   \
    .palmMaskX4 = X4

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_RES(ResCorner, ResEdgeN, ResEdgeEW, ResEnd, ResMag, ResOnset) \
    .palmResCorner = ResCorner, \
    .palmResEdgeN = ResEdgeN,   \
    .palmResEdgeEW = ResEdgeEW, \
    .palmResEnd = ResEnd,   \
    .palmResMag = ResMag,   \
    .palmResOnset = ResOnset

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_CWM(CWMUseLimitParm) \
    .CWMUseLimit = CWMUseLimitParm

    /** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_PEAK_CELL_VALUE( SingleCellPeak ) \
    .peakCellValue = SingleCellPeak

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_CONTACT_GROUPING_COUNT( ContactGroupingCount ) \
	.contactGroupingCount = ContactGroupingCount

/** Configuration data init helper */
#define CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_REGIONS( EdgePalmLength, CornerPalmLength ) \
    .palmLength_edge = EdgePalmLength, \
    .palmLength_corner = CornerPalmLength

/** Configuration data default settings */
#define CONFIG_PLUGIN_XYF_TRACK_RW_DEFAULT(PeakSignal)  \
    CONFIG_PLUGIN_XYF_TRACK_INIT_FINGER_CONTROL_FLAGS(FingerControl_ConvergenceReps2, true, false, false, false, true),  \
    CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_CONTROL_FLAGS(PalmControl_PalmTimeSettle_2, true, true, true, false, false, false), \
    CONFIG_PLUGIN_XYF_TRACK_INIT_FINGER_THRESHOLDS(PeakSignal*95/100, PeakSignal*23/100, PeakSignal*40/100, PeakSignal*72/400, 10, PeakSignal*85/100),  \
    CONFIG_PLUGIN_XYF_TRACK_INIT_MASK_SCALARS(0x28,0x28),   \
    CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_TIMES(10, 50, 60),    \
    CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_MASKS(0, 0, 0, 0, 0), \
    CONFIG_PLUGIN_XYF_TRACK_INIT_PALM_RES((PALM_RES_CORNER_NW | PALM_RES_CORNER_NE | PALM_RES_CORNER_SE | PALM_RES_CORNER_SW), 4, 7, 1, (1500 / 64), 5), \
    CONFIG_PLUGIN_XYF_TRACK_INIT_PEAK_CELL_VALUE(PeakSignal * 188 / 100 /*Default to 88% larger than PeakSignal. Fine-tune manually if needed.*/), \
	CONFIG_PLUGIN_XYF_TRACK_INIT_CONTACT_GROUPING_COUNT(0)

/** Bitmasks to fingerControl register */
typedef enum {
    FingerControl_ConvergenceReps1 = 0x00,      /**< Ensure this value is not outside the mask FingerControl_ConvergenceRepsMask */
    FingerControl_ConvergenceReps2 = 0x01,      /**< Ensure this value is not outside the mask FingerControl_ConvergenceRepsMask */
    FingerControl_ConvergenceReps3 = 0x02,      /**< Ensure this value is not outside the mask FingerControl_ConvergenceRepsMask */
    FingerControl_ConvergenceRepsMask = 0x07,
    FingerControl_VelocityTracking = 0x08,
    FingerControl_SeedNS = 0x10,
    FingerControl_SeedEW = 0x20,
    FingerControl_Stabilize = 0x40,
    FingerControl_CorrectEdge = 0x80,
}Config_Plugin_XYFTrack_FingerControl_t;

/** Bitmasks to palmControl register */
typedef enum {
    PalmControl_PalmTimeSettleMask = 0x03,
    PalmControl_PalmTimeSettle_2 = 2,            /**< Ensure this value is not outside the mask PalmControl_PalmTimeSettleMask */
    PalmControl_PalmEdgeMovement = 0x04,
    PalmControl_PalmCornerAllowMulti = 0x08,
    PalmControl_PalmStickyNormal = 0x10,
    PalmControl_PalmDisableRejection = 0x20,

    PalmControl_MultiFingerPerFrame = 0x40,

    PalmControl_KilroyResting = 0x80,
}Config_Plugin_XYFTrack_PalmControl_t;

/** Bitmasks to palmControl2 register */
typedef enum
{
    PalmControl2_PlaceHolder = 0,
#if (XYF_PALM_CURTAIN == 1)
    PalmControl2_EnablePalmRegionCheck = 0x01,  /**< Use the palm regions algorithm */
    PalmControl2_EnablePalmRegionCheckSafeZone = 0x02,	/**< Use the Palm Region algorithm until the contact as reached the middle */
#endif // (XYF_PALM_CURTAIN == 1)
    PalmControl2_IgnorePalmSettleForWideContacts = 0x04,/**< Ignore palm settling time when contact is very wide, like a lid closing. */
    PalmControl2_DontReportCDMAExplosionContacts = 0x08,/**< If a new contact looks like a CDMA explosion, wait a frame before reporting it. */
#if (XYF_PALM_CURTAIN == 1) || defined(ENABLE_XYF_PALM_CURTAIN)
    PalmControl2_UnmaskSouthRegionFromPalmCurtain  = 0x10,   /**< Remove the south region from the east and west palm curtain regions */
    PalmControl2_PalmCurtainAllowArtificialLiftOff = 0x20,   /**< Valid fingers that leave palm curtain will lift-off & touchdown */
#endif
    PalmControl2_PalmFramesExceedingNarrowMiddle = 0x40,     /**< Palm all contacts when cells in a frame greatly exceed the narrow middle, like a lid closing. */
#if (XYF_PALM_CURTAIN == 1) || defined(ENABLE_XYF_PALM_CURTAIN)
    PalmControl2_PalmCurtainIncreasedMarginForExit = 0x80,   /**< Increase size of palm curtain when evaluating if existing contact has entered the safe zone */
#endif
}Config_Plugin_XYFTrack_PalmControl2_t;

/** Bit masks for palmControl3 register**/
typedef enum
{
	PalmControl3_AdaptiveTouchMode = 0x01,

}Config_Plugin_XYFTrack_PalmControl3_t;

/** Bitmasks to miscConfig register */
typedef enum
{
    MiscConfig_EnableDynamicMaskScalar = 0x01,          /**< Enable the dynamic mask scalar algorithm */
#if (XYF_COMBINE_SURROUNDED_CONTACTS == 1)
    MiscConfig_EnableCombineSurroundedContacts = 0x02,  /**< Combine contacts where one is surrounding another. Only valid if compiled with XYF_COMBINE_SURROUNDED_CONTACTS */
#endif
    MiscConfig_EnablePalmSettleForTracking = 0x04,      /**< Use the PalmControl_PalmTimeSettleMask time to debounce palm determiniations during PALM_NORMAL state */
#if (XYF_COMBINE_PLATEAU_CONTACTS == 1)
    MiscConfig_EnableCombinePlateauContacts = 0x08,     /**< Combine contacts that are close and appear part of the same contact. Only valid if compiled with XYF_COMBINE_PLATEAU_CONTACTS */
#endif
#if (XYF_CENTER_PALM_MASK_ON_GRID == 1)
    MiscConfig_CenterPalmMaskOnGrid = 0x10,             /**< When testing the palm mask, use the center of the grid mask rather than the FIndex coordinates. Only valid if compiled with XYF_CENTER_PALM_MASK_ON_GRID */
#endif
}Config_Plugin_XYFTrack_MiscConfig_t;

/** Tuning values for Palm Corner detection */
typedef enum PALM_RES_CORNER
{
    PALM_RES_CORNER_NW      = 0x01, /**< Tuning value for Palm rejection algorithm. */
    PALM_RES_CORNER_NE      = 0x02, /**< Tuning value for Palm rejection algorithm. */
    PALM_RES_CORNER_SE      = 0x04, /**< Tuning value for Palm rejection algorithm. */
    PALM_RES_CORNER_SW      = 0x08, /**< Tuning value for Palm rejection algorithm. */
    PALM_RES_CORNER_ADJ_NW  = 0x10, /**< Tuning value for Palm rejection algorithm. */
    PALM_RES_CORNER_ADJ_NE  = 0x20, /**< Tuning value for Palm rejection algorithm. */
    PALM_RES_CORNER_ADJ_SE  = 0x40, /**< Tuning value for Palm rejection algorithm. */
    PALM_RES_CORNER_ADJ_SW  = 0x80, /**< Tuning value for Palm rejection algorithm. */

    PALM_RES_CORNER_N_ALL   = PALM_RES_CORNER_NW|PALM_RES_CORNER_NE|PALM_RES_CORNER_ADJ_NW|PALM_RES_CORNER_ADJ_NE, /**< Tuning value for Palm rejection algorithm. */
    PALM_RES_CORNER_S_ALL   = PALM_RES_CORNER_SW|PALM_RES_CORNER_SE|PALM_RES_CORNER_ADJ_SW|PALM_RES_CORNER_ADJ_SE, /**< Tuning value for Palm rejection algorithm. */
} PALM_RES_CORNER;

/** Tuning values for Palm Edge detection */
typedef enum PALM_RES_EDGE
{
    PALM_RES_EDGE_ADJ   = 0x80, /**< Tuning value for Palm rejection algorithm. */
    PALM_RES_EDGE_MASK  = 0x7F, /**< Tuning value for Palm rejection algorithm. */
} PALM_RES_EDGE;


#pragma pack(1)

/** Const data pertaining to a set of XYF Track settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

    uint16_t    buttonRegionLimitYIn;   /**< Defines trackpad button region */
    uint16_t    buttonRegionLimitYOut;  /**< Defines trackpad button region */

    uint16_t    palmRegionWestMax;      /**< The count value marking the limit of the west edge region used for palm region testing */
    uint16_t    palmRegionEastMin;      /**< The count value marking the limit of the east edge region used for palm region testing */
    uint16_t    palmRegionNorthMin;     /**< The count value marking the limit of the north edge region used for palm region testing */

    uint8_t     miscConfig;             /**< Miscelaneous configuration bits. Use @ref Config_Plugin_XYFTrack_MiscConfig_t to interpret. */
    
    uint8_t     gridCountToUseCenterVal;/**< Number of activated Grid_t cells needed to use central cell's value as peak in area calculation. Only used if XYF_UNPLUGGED_SIGNAL_ALGORITHM is enabled. */

    uint16_t    palmRegionSouthMax;     /**< The count value marking the limit of the south edge region used for palm region testing */
    uint16_t    palmRegionExitMargin;   /**< Additional counts necessary for a contact to exit the palm regions. */
    
} Config_Plugin_XYFTrack_RO_t;

/** RW data pertaining to a set of XYF Track settings */
typedef struct {
    uint8_t     fingerControl;          /**< Finger Control Flags. Use @ref Config_Plugin_XYFTrack_FingerControl_t to interpret. */
    uint8_t     palmControl;            /**< Palm Control Flags. Use @ref Config_Plugin_XYFTrack_PalmControl_t to interpret. */

    uint16_t    detectFingerSeed;       /**< Count value to start looking for a finger */
    uint16_t    downBottom;             /**< Count value of lower limit to finger finding */
    uint16_t    downRange;              /**< Absolute count difference determining finger separation. Less than this value, the two points are the same finger. Greater and they are different fingers. */
    uint16_t    downStep;               /**< Moves the detection range down by this number of counts. The smaller the value, the more CPU will be used. */
    uint16_t    upCheck;                /**< If a finger's peak goes below this value, it will be considered a lift-off event and the finger will not be reported. */
    uint8_t     maxUpSeek;              /**< Max number of times to search for the peak of a moved finger */

    uint8_t     maskScalarX;            /**< Weighted average tuning */
    uint8_t     maskScalarY;            /**< Weighted average tuning */

    uint8_t     palmCornerTimeout;      /**< Palm rejection */
    uint8_t     palmRejectionTimeout;   /**< Palm rejection */
    uint8_t     palmStickyNormalTime;   /**< Palm rejection */
    uint16_t    palmMaskX0;             /**< Palm rejection */
    uint16_t    palmMaskX1;             /**< Palm rejection */
    uint16_t    palmMaskX2;             /**< Palm rejection */
    uint16_t    palmMaskX3;             /**< Palm rejection */
    uint16_t    palmMaskX4;             /**< Palm rejection */
    uint8_t     palmResCorner;          /**< Palm rejection. Use @ref PALM_RES_CORNER values */
    uint8_t     palmResEdgeN;           /**< Palm rejection. Use @ref PALM_RES_EDGE values */
    uint8_t     palmResEdgeEW;          /**< Palm rejection. Use @ref PALM_RES_EDGE values */
    uint8_t     palmResEnd;             /**< Palm rejection */
    uint8_t     palmResMag;             /**< Palm rejection */
    uint8_t     palmResOnset;           /**< Palm rejection */
    
    uint8_t     CWMUseLimit;            /**< results below this not used in weighted average position */

    uint8_t     palmControl2;           /**< Additional palm control flags. Use @ref Config_Plugin_XYFTrack_PalmControl2_t to interpret. */

    int16_t     peakCellValue;          /**< Represents a cell's value when a whole cell has been covered. Set to 95% of cell value in the middle of a large bolt. */

    uint8_t     palmLength_edge;        /**< A Q5.3 formatted value indicating the length (in cells) of a contact that will be considered a palm along the N,E, or W edges */
    uint8_t     palmLength_corner;      /**< A Q5.3 formatted value indicating the length (in cells) of a contact that will be considered a palm in the NW or NE corners */

    uint16_t    downBottomPalm;         /**< Count value of lower limit to palm finding */

    int16_t     widePalmMin;            /**< The minimum cell value threshold used to detect a wide palm */
    uint8_t     widePalmCellCount;      /**< The number of cells, along the horizontal, needed to qualify as a wide palm */

    uint8_t     cdmaTransitionLimit;    /**< The number of times cell values can change direction before being considered a CDMA explosion */
    uint16_t    cdmaValueDifference;    /**< The difference in adjacent cell values needed to be considered for a transition in direction */

    uint8_t     narrowMiddleRowExceptionCount;  /**< Exceptions to the number of rows required to qualify that row for "narrow-middle". DIMENSION_IMAGE_Y - narrowMiddleRowExceptionCount == needed rows */
    uint8_t     narrowMiddleColExceptionCount;  /**< Exceptions to the number of cells in a row required to qualify that row for "narrow-middle". DIMENSION_IMAGE_X - narrowMiddleColExceptionCount == needed cell count */
    uint16_t    narrowMiddleThreshold;  /**< Cells outside the +/- threshold area exceed the narrow-middle threshold */

    uint8_t 	palmLength_center;		/**< A Q5.3 formatted value indicating the length (in cells) of a contact that will be considered a palm in the center */
    uint8_t 	palmLengthEnd_center;	/**< A Q5.3 formatted value indicating the length (in cells) of a contact that will not be considered a palm in the center */
    uint8_t 	palmLength_wide;		/**< A Q5.3 formatted value indicating the length (in cells) of a contact that will be considered a palm without spending time to settle */

    int8_t 		contactGroupingCount;	/**< The contact grouping count. Pos values = # contacts that get their own frame. Neg val = # contacts allowed in first frame */

    uint8_t		palmControl3;			/**< More additional palm control flags.  use @ref Config_Plugin_XYFTrack_PalmControl3_t to interpert. */
    uint8_t 	reserved1;				/**< Reserved space for alignment**/
    uint8_t 	reserved2;				/**< Reserved space for alignment**/
    uint8_t 	reserved3;				/**< Reserved space for alignment**/
} Config_Plugin_XYFTrack_RW_t;
#pragma pack()

#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Plugin_XYFTrack_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_Plugin_XYFTrack_RO_t, 4); /**< config must be aligned to 32-bit boundary */
#endif //__CONFIG_PLUGIN_XYF_TRACK_H__


#ifdef __cplusplus
}
#endif
