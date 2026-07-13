#ifndef __LEGACY_XYF_H__
#define __LEGACY_XYF_H__

#include "Config_Plugin_XYFTrack.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

//#define NUM_ALLOC (7)
#define NUM_ALLOC (8)

#define NUM_W (9U)


#define NUM_SUPPORTED_FINGERS 5
// (includes resting, of course)
//#define NUM_F   (4)
//#define NUM_F   (5)
//#define NUM_F   (6)
#define NUM_F   (NUM_SUPPORTED_FINGERS + 1)
#define NUM_G  (1 + NUM_F)

// Include PALM_RES_CORNER_* defines here so that XYF_PalmTestCorners
// can use them. Ideally, we wouldn't need this, but I don't want to
// refactor palm rejection in this porting effort.
#define PALM_RES_CORNER_NW      (0x01)
#define PALM_RES_CORNER_NE      (0x02)
#define PALM_RES_CORNER_SE      (0x04)
#define PALM_RES_CORNER_SW      (0x08)
#define PALM_RES_CORNER_ADJ_NW  (0x10)
#define PALM_RES_CORNER_ADJ_NE  (0x20)
#define PALM_RES_CORNER_ADJ_SE  (0x40)
#define PALM_RES_CORNER_ADJ_SW  (0x80)

#define PALM_INIT     (0) // hard coded
#define PALM_SETTLE   (1)
#define PALM_NORMAL   (2)
#define PALM_REJECT   (0x80) // hard coded >= 0x80 means reject
#define PALM_PALM     (0x80)
#define PALM_MERGED   (0x81)
#define PALM_EDGE     (0x82)
#define PALM_CORNER   (0x83)
#define PALM_CURTAIN  (0x84)




/** Helper macro to allow input to XYFTrack_Context to use macro-defined values */
#define XYFTrack_Context_Helper(Name, GridInitSize) XYFTrackContext##GridInitSize##_##Name##_staticallyAllocatedMemory
/** Macro to access XYF Context that was allocated via macro */
#define XYFTrack_Context(Name, GridInitSize) XYFTrack_Context_Helper(Name, GridInitSize)

/** Helper macro to allow input to XYFTrackGridStructure to use macro-defined values */
#define XYFTrackGridStructure_Helper(Name, GridInitSize) XYFTrackGrid##GridInitSize##_##Name##_staticallyAllocated
/** Macro to access XYF grid structure that was allocated via macro */
#define XYFTrackGridStructure(Name, GridInitSize) XYFTrackGridStructure_Helper(Name, GridInitSize)


/** Helper macro to allow input to XYFTrackContextStaticAlloc to use macro-defined values */
#define XYFTrackContextStaticAlloc_Helper(Name, GridInitSize, XCount, GridType) \
GridType XYFTrackGridStructure(Name, GridInitSize) [ XCount * NUM_G ]; \
LegacyXYF_t XYFTrack_Context(Name, GridInitSize);

/** Macro to statically allocate a context structure for XYFTrack */
#define XYFTrackContextStaticAlloc(Name, GridInitSize, XCount, GridType) XYFTrackContextStaticAlloc_Helper(Name, GridInitSize, XCount, GridType)


/**
 * @struct LegacyXYF_t
 *
 * @brief Data structure representing previously global XYF data
 */
typedef struct {
    Config_Plugin_XYFTrack_RO_t *configRO;  /**< The configuration ro */
    Config_Plugin_XYFTrack_RW_t *configRW;  /**< The configuration rw */

#ifdef UNUSED_CODE
    int8_t      Alloc[NUM_ALLOC];   /**< The alloc[ number alloc] */
    int8_t      LastAlloc[NUM_ALLOC];   /**< The last alloc[ number alloc] */
#endif
    
    uint8_t     NumF;   /**< Number of Fingers */

    int8_t      FTrack[NUM_F];  /**< The track[ number f] */
    int8_t      LastTrack[NUM_F];   /**< The last track[ number f] */
    int16_t     FIndexX[NUM_F]; /**< The index x[num f] */
    int16_t     FIndexY[NUM_F]; /**< The index y[num f] */
    uint16_t    FX[NUM_F];  /**< The fx[num f] */
    uint16_t    FY[NUM_F];  /**< The fy[num f] */
#ifdef UNUSED_CODE
    uint8_t     FMoving[NUM_F]; /**< The moving[ number f] */
#endif
    uint16_t    FLastX[NUM_F];  /**< The last x[num f] */
    uint16_t    FLastY[NUM_F];  /**< The last y[num f] */
    uint8_t     FPalm[NUM_F];   /**< The palm[ number f] */
    int16_t     FAnticipateX[NUM_F];	/**< The anticipate x[num f] */
    int16_t     FAnticipateY[NUM_F];	/**< The anticipate y[num f] */
#ifdef UNUSED_CODE
    bool        FKilroy[NUM_F]; /**< True to kilroy[ number f] */
#endif
    uint8_t     FPalmTime[NUM_F];   /**< The palm time[ number f] */
#ifdef UNUSED_CODE
    uint16_t    FStillX[NUM_F]; /**< The still x[num f] */
    uint16_t    FStillY[NUM_F]; /**< The still y[num f] */
    uint16_t    FZX[NUM_F]; /**< The fzx[num f] */
    uint16_t    FZY[NUM_F]; /**< The fzy[num f] */
#endif

    uint8_t     NUM_X_I;	/**< Number of x coordinate is */
    uint8_t     NUM_Y_I;	/**< Number of y coordinate is */
    void 	    *Grid[NUM_G];   /**< The grid[ number g] */

#ifdef UNUSED_CODE
    uint8_t     Gesture;	/**< The gesture */
    uint8_t     GestureCounter; /**< The gesture counter */
    uint8_t     SuppressDeltas; /**< The suppress deltas */
    bool        lastMechButton; /**< True to last mech button */
    bool        TapSingle;  /**< True to tap single */
    bool        TapSingSec; /**< True to tap sing secondary */
#endif

    uint8_t     FPalmStickyNormal;  /**< The palm sticky normal */	// Initialize to 0
#ifdef UNUSED_CODE
    bool        NewPalm;	/**< True to new palm */	// palm detected is new and must be sent
    bool        AnyPalm;	/**< True to any palm */	// palm detected at all
    uint8_t     AllocStat;  /**< The allocate stat */
#endif

    uint8_t     WA[NUM_F][NUM_W][NUM_W];	/**< The wa[num f][num w][num w] */

    //!!!!opt these are globals just for debug
    int8_t      WAIX[NUM_F];	/**< The waix[num f] */
    int8_t      WAIY[NUM_F];	/**< The waiy[num f] */

    uint8_t		PalmRegionSafeZoneReached;	/**< Contact mask indicating if a contact has reached the safe zone at least once */

    int16_t     *ImageData; /**< Information describing the image */	// size of NUM_X_I x NUM_Y_I

    uint8_t     ContactSize_Q3[NUM_F];     /**< A Q5.3 formatted number indicating the number of cells and partial cells the contact occupies */
#if (CONTACTS_USE_DIMENSIONS == 1)
    uint8_t     ContactHeight_Q3[NUM_F];   /**< A Q5.3 formatted number indicating the number of cells in the vertical direction */
    uint8_t     ContactWidth_Q3[NUM_F];    /**< A Q5.3 formatted number indicating the number of cells in the horizontal direction */
#else
    uint8_t     MaxContactLength_Q3[NUM_F];/**< A Q5.3 formatted number indicating the number of cells in the longest length, vertical or horizontal */
#endif //(CONTACTS_USE_DIMENSIONS == 1)
#if (XYF_CALC_EXT_CONTACT_DIAMETERS == 1)
    uint8_t     ContactCellsX_Q3[NUM_F];/**< A Q5.3 formatted number indicating the number of horizontal cells in the contact */
    uint8_t     ContactCellsY_Q3[NUM_F];/**< A Q5.3 formatted number indicating the number of vertical cells in the contact */
#endif
#if (XYF_UNPLUGGED_SIGNAL_ALGORITHM == 1)
    uint8_t     UnpluggedSignalMask;        /**< A bit mask representing each NUM_F slot that was discovered using the unplugged signal algorithm. */
    int16_t     UnpluggedSignalMin[NUM_F];  /**< The min value of an unplugged signal. Used for determining contact size, etc. */
#endif

#if (NFC_DETECT == 1) && ( (XYF_NO_NEW_FINGERS_DURING_NFC == 1) || (XYF_NO_PALMS_DURING_NFC == 1) )
    NFCDetectData   *nfcData;
#endif

    uint8_t     PossibleCDMAExplosionContactMask;   /**< Mask of contacts that might be on a sense row with CDMA explosion characteristics */
    uint8_t     DontReportContactMask;      /**< Mask of contacts to keep track of but not to report (CDMA explosion contact, etc.) */

#if (XYF_PREVENT_MERGE_OF_VERY_CLOSE_CONTACTS == 1)
    uint8_t     gridMinWest[NUM_F];           /**< The column number of the furthest west cells in this contact. */
    uint8_t     gridMaxEast[NUM_F];           /**< The column number of the furthest east cells in this contact. */
#endif

#if (XYF_HINDER_PALMING_MOVING_CONTACTS == 1)
    uint8_t     immatureCount[NUM_F];
    uint8_t     increase_array[NUM_F]
#endif // XYF_HINDER_PALMING_MOVING_CONTACTS
} LegacyXYF_t;


/** Initialize already allocated XYF and Grid data structures
  @param xyfData A pointer to memory that is already allocated but not yet initialized. Use macro XYFTrackContextStaticAlloc
  @param gridData A pointer to memory that is large enough for full Grid array. Use macro XYFTrackContextStaticAlloc
  @param configRO A pointer to the Read-only context structure for this instance of XYFTrack
  @param numOfDrives The number of drives used for this system. Must match was was used to create gridData
  @param numOfSenses The number of senses used for this system.
  */
void XYFInitContextData_8( LegacyXYF_t *xyfData, void *gridData, Config_Plugin_XYFTrack_RO_t* configRO, size_t numOfDrives, size_t numOfSenses );

/**
 * @fn bool XYFProcess_8(LegacyXYF_t * xyfData);
 *
 * @brief Xyf process for uint_8
 *
 * @param [in,out] xyfData If non-null, information describing the xyfdata.
 *
 * @return True if it succeeds, false if it fails.
 */
bool XYFProcess_8(LegacyXYF_t * xyfData);


/** Initialize already allocated XYF and Grid data structures
  @param xyfData A pointer to memory that is already allocated but not yet initialized. Use macro XYFTrackContextStaticAlloc
  @param gridData A pointer to memory that is large enough for full Grid array. Use macro XYFTrackContextStaticAlloc
  @param configRO A pointer to the Read-only context structure for this instance of XYFTrack
  @param numOfDrives The number of drives used for this system. Must match was was used to create gridData
  @param numOfSenses The number of senses used for this system.
  */
void XYFInitContextData_16( LegacyXYF_t *xyfData, void *gridData, Config_Plugin_XYFTrack_RO_t* configRO, size_t numOfDrives, size_t numOfSenses );

/**
* @fn bool XYFProcess_16(LegacyXYF_t * xyfData);
*
* @brief Xyf process for uint_16
*
* @param [in,out] xyfData If non-null, information describing the xyfdata.
*
* @return True if it succeeds, false if it fails.
*/
bool XYFProcess_16(LegacyXYF_t * xyfData);


/** Initialize already allocated XYF and Grid data structures
  @param xyfData A pointer to memory that is already allocated but not yet initialized. Use macro XYFTrackContextStaticAlloc
  @param gridData A pointer to memory that is large enough for full Grid array. Use macro XYFTrackContextStaticAlloc
  @param configRO A pointer to the Read-only context structure for this instance of XYFTrack
  @param numOfDrives The number of drives used for this system. Must match was was used to create gridData
  @param numOfSenses The number of senses used for this system.
  */
void XYFInitContextData_32( LegacyXYF_t *xyfData, void *gridData, Config_Plugin_XYFTrack_RO_t* configRO, size_t numOfDrives, size_t numOfSenses );

/**
* @fn bool XYFProcess_32(LegacyXYF_t * xyfData);
*
* @brief Xyf process for uint_32
*
* @param [in,out] xyfData If non-null, information describing the xyfdata.
*
* @return True if it succeeds, false if it fails.
*/
bool XYFProcess_32(LegacyXYF_t * xyfData);


/** Initialize already allocated XYF and Grid data structures
  @param xyfData A pointer to memory that is already allocated but not yet initialized. Use macro XYFTrackContextStaticAlloc
  @param gridData A pointer to memory that is large enough for full Grid array. Use macro XYFTrackContextStaticAlloc
  @param configRO A pointer to the Read-only context structure for this instance of XYFTrack
  @param numOfDrives The number of drives used for this system. Must match was was used to create gridData
  @param numOfSenses The number of senses used for this system.
  */
void XYFInitContextData_64( LegacyXYF_t *xyfData, void *gridData, Config_Plugin_XYFTrack_RO_t* configRO, size_t numOfDrives, size_t numOfSenses );

/**
* @fn bool XYFProcess_64(LegacyXYF_t * xyfData);
*
* @brief Xyf process for uint_64
*
* @param [in,out] xyfData If non-null, information describing the xyfdata.
*
* @return True if it succeeds, false if it fails.
*/
bool XYFProcess_64(LegacyXYF_t * xyfData);

#endif //__LEGACY_XYF_H__
