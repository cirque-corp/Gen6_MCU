/*--------------------------------------------------------------------------*\
 
    Filename       : xyf.h
    Description    : 
 
  ------------------
    Date           : 
    Copyright      : (C) 2013 by Cirque Corporation
    Author         : Mike Layton
 
    This Software is copyrighted and owned by Cirque Corporation and is being
    licensed, not sold.  Licensee acknowledges that the Software contains
    copyrighted and proprietary material and Licensee may not decompile,
    reverse engineer or otherwise reduce the object code form of the
    Software.  Licensee may not modify, sell, rent, lease, loan, distribute,
    or create derivative works based upon the Software in whole or in part.
    Licensee may not remove any copyright or other proprietary notices from
    the Software.  Licensee may not copy or reproduce the Software.  Cirque
    Corporation does not grant any express or implied right to Licensee
    under any patents, copyrights, trademarks, trade secret or any other
    intellectual property or proprietary right.
 
|*---------------------------------------------------------------------------*|

       Revision Log:

       WHO        WHEN                          WHAT                                            
    ---------   --------   ------------------------------------------------
    M.Layton               born
 
\*--------------------------------------------------------------------------*/

//////////////////////////////////////////////////////////////////////
// xyf.h
//////////////////////////////////////////////////////////////////////
#ifndef __XYF_H_INCL__
#define __XYF_H_INCL__
#include <stdint.h>
#include <stdbool.h>
#include "LegacyXYF.h"
#include "Utils.h"

//#include "project_config.h"
//#include "MeasData.h"
//#include "SystemDefs.h"

#define GenericMouse (! (CFG1.HOSTREG__FEEDCONFIG1 & HOSTREG__FEEDCONFIG1__DATA_TYPE__REL0_ABS1))

// actual frame rate divided by nominal (CPS)
#define TIME_ADJUST        (((float) 83) / 100)


#ifdef UNUSED_CODE
#ifdef BUTTON_X_EXISTS
    #define mechButton ((Buttons_GetButtons() & BUTTON_X) != 0)  
#else
    #define mechButton (0)
#endif
#endif //def UNUSED_CODE


static bool XYFTrack(LegacyXYF_t * xyfData);

#ifdef UNUSED_CODE
static int8_t AllocNextAvailable(LegacyXYF_t * xyfData);
static int8_t ReAllocFromRange(LegacyXYF_t * xyfData, uint8_t start, uint8_t end);
#endif //UNUSED_CODE

static bool XYFProcess(LegacyXYF_t * xyfData);

extern uint16_t FilteredX;
extern uint16_t FilteredY;
extern int8_t XDeltaAccum;
extern int8_t YDeltaAccum;
extern int8_t XPanDeltaAccum;
extern int8_t YPanDeltaAccum;

#define ALLOC_0  (0)
#define ALLOC_1  (1)
#define ALLOC_2  (2)
#define ALLOC_3  (3)
#define ALLOC_4  (4)
#define ALLOC_5  (5)
#define ALLOC_RL (6)
#define ALLOC_RR (7)

#define ALLOC_NORM (0)
#define ALLOC_NEW  (1)
#define ALLOC_SWAP (2)

#define Y_INVALID (0xFFFF)

//#define RESTING_MOTION_LIMIT (50)
//#define RESTING_MOTION_TIME  ((int32_t) (TIME_ADJUST * 20))
#define RESTING_MOTION_LIMIT (80)
#define RESTING_MOTION_TIME  ((int32_t) (TIME_ADJUST * 15))

#define NUM_CNTS_PER_I   (256)
#define CNTS_PER_I_SHIFT (  8)
#define CNTS_PER_I_UP   (2)
#define CNTS_PER_I_DOWN (6)

#define CNTS_X (NUM_CNTS_PER_I * xyfData->NUM_X_I)
#define CNTS_Y (NUM_CNTS_PER_I * xyfData->NUM_Y_I)

// x range now 256 * 1 to 256 * NUM_X_I
// so midpoint is now
//                  = [256 + (256 * NUM_X_I)] / 2
//                  = [256 * (NUM_X_I + 1)] / 2
#define BUTTON_REGION_LIMIT_L ((NUM_CNTS_PER_I * (xyfData->NUM_X_I + 1) / 2) - 20)
#define BUTTON_REGION_LIMIT_R ((NUM_CNTS_PER_I * (xyfData->NUM_X_I + 1) / 2) + 20)

extern bool ButtonsProcessToken;

#if (XYF_COMBINE_SURROUNDED_CONTACTS == 1) && (XYF_UNPLUGGED_SIGNAL_ALGORITHM__NEGATIVE_SIGNAL == 1)
    static void XYF_InvertAndAdd( LegacyXYF_t * xyfData, uint8_t f, uint8_t g );
#endif
#if (XYF_COMBINE_SURROUNDED_CONTACTS == 1) || (XYF_COMBINE_PLATEAU_CONTACTS == 1)
    static void XYF_Combine(LegacyXYF_t * xyfData, uint8_t f, uint8_t g);
#endif
#ifdef UNUSED_CODE
    static void XYF_Copy(LegacyXYF_t * xyfData, uint8_t dst, uint8_t src);
    static void XYF_Mask(LegacyXYF_t * xyfData, uint8_t f, uint8_t g);
#endif //UNUSED_CODE
#if (XYF_UNPLUGGED_SIGNAL_ALGORITHM == 1) && (XYF_UNPLUGGED_SIGNAL_ALGORITHM__NEGATIVE_SIGNAL == 1)
    static void XYF_Remove(LegacyXYF_t * xyfData, uint8_t f, uint8_t m);
#endif
static void XYF_Zero(LegacyXYF_t * xyfData, uint8_t f);

#if defined(ENABLE_XYF_CENTER_PALM_MASK_ON_GRID) || defined(ENABLE_XYF_UNPLUGGED_SIGNAL_ALGORITHM)
static int32_t GetFurthestEastColumnIndex(int32_t startX, Grid_t startColumn, uint8_t NUM_X_I, Grid_t* gridSet, size_t *centerRowIndexSum, bool isZeroASetBit);
static int32_t GetFurthestWestColumnIndex(int32_t startX, Grid_t startColumn, uint8_t NUM_X_I, Grid_t* gridSet, size_t *centerRowIndexSum, bool isZeroASetBit);
static bool DoCoordinatesBorderContact(LegacyXYF_t * xyfData, uint32_t xi, uint32_t yi, uint8_t f2);
#endif

#define XYF_TMP          (0)

#define XYF_F0           (1)
#define XYF_F1           (2)
#define XYF_F2           (3)
#define XYF_F3           (4)
#define XYF_F4           (5)
#define XYF_F5           (6)


static void XYF_CalcWeightedMulti(LegacyXYF_t * xyfData);

//static void XYF_TrackRespective(uint8_t d);
//static void XYF_TrackArbitrary(uint8_t d);

//!!!!debug
#define SER_NUM_F (2)

//static uint8_t XYF_Distance(uint8_t f, uint8_t g);

static void XYF_GetPalmMask(LegacyXYF_t * xyfData);

static void XYF_VelocityRepositioning(LegacyXYF_t * xyfData);
static void XYF_ClimbDescend(LegacyXYF_t * xyfData);
extern void XYF_DetectPalms(void);

static void XYF_Init(LegacyXYF_t * xyfData);

#define NUM_X_I_M1 (xyfData->NUM_X_I - 1U)
#define NUM_X_I_M2 (xyfData->NUM_X_I - 2U)
#define NUM_Y_I_M1 (xyfData->NUM_Y_I - 1U)

static void XYF_Excess(LegacyXYF_t * xyfData, uint8_t f, uint8_t g);
static uint32_t XYF_Count(LegacyXYF_t *xyfData, uint8_t f);

#define GESTURE_IDLE (0)

static void XYF_IndicesFromPos(LegacyXYF_t * xyfData, uint8_t f);

//!!!!!!config?
#define PALM_TIME_SETTLE (1)

static void XYF_Palms(LegacyXYF_t * xyfData);
static void XYF_CoalescePalms(LegacyXYF_t * xyfData);
static uint32_t XYF_PalmTestMask(LegacyXYF_t * xyfData, uint32_t f);
#if (XYF_PALM_CURTAIN == 1)
static bool XYF_PalmLengthCheck( LegacyXYF_t * xyfData, uint32_t f );
#endif
static uint32_t XYF_PalmTestCorners( LegacyXYF_t * xyfData, uint32_t f );
static uint32_t XYF_PalmTestEastWest(LegacyXYF_t * xyfData, uint32_t f);
static uint32_t XYF_PalmTestNorth(LegacyXYF_t * xyfData, uint32_t f);
static bool XYF_PalmTestIsVeryWide(LegacyXYF_t * xyfData, uint32_t f);
static bool XYF_PalmTestIsVeryWideInRows(LegacyXYF_t * xyfData, uint32_t f);
static bool XYF_PalmTestIsVeryWideInSize(LegacyXYF_t * xyfData, uint32_t f);
static bool XYF_TestFrameForCellsExceedingNarrowMiddle(LegacyXYF_t * xyfData);
static void SetCDMAExplosionContactMask(LegacyXYF_t * xyfData);

static inline uint8_t GetMaxLength_Q3(LegacyXYF_t *xyfData, uint32_t f)
{
#if (CONTACTS_USE_DIMENSIONS == 1)
    if (xyfData->ContactHeight_Q3[f] >= xyfData->ContactWidth_Q3[f])
        return xyfData->ContactHeight_Q3[f];
    else
        return xyfData->ContactWidth_Q3[f];
#else
    return xyfData->MaxContactLength_Q3[f];
#endif
}

//////////////////////////////////////////////////////////////////////
#endif //__XYF_H_INCL__
