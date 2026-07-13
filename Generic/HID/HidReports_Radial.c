// HidReports_Radial.c

#include "HidReports_Radial.h"
#include "Utils.h"
#include <string.h>

#if (DEBUG_TRACING == 1)
#include "QuickMeasView.h"
#endif

//!!!!!!?
//#include "LegacyXYF/xyf.h"
//#include "ProjectConfig.h"
#define NUM_X_I (12)
#define NUM_Y_I (12)
#define NUM_CNTS_PER_I   (256)

uint16_t ApproxArcTan(int32_t x, int32_t y);

////////////////////////////////////////////////////////

void Filter_Init(ComboFilterData * ctx, unsigned short X, unsigned short Y );
void Filter_ApplyFilter(ComboFilterData * ctx, unsigned short X, unsigned short Y );

#define SAME_DIR_MIN        1
//#define SAME_DIR_MAX        8         // in CFG1

#define OPPOSITE_DIR_MIN    0
//#define OPPOSITE_DIR_MAX    8         // in CFG1

void ResetJitterFilterData(JitterFilterData* pJitterFilterData, unsigned short NewValue );
unsigned short ProcessJitterFilterData(JitterFilterData* pJitterFilterData, unsigned short NewValue );

#define FILTER_EXPONENT_INIT    10

////////////////////////////////////////////////////////

osStatus HidReports_Radial_Init(HidReports_Radial_Ctx_t *projectAllocatedRadialContext, Hid_Input_ContextFormatterPair_t *formatterPair, const Config_GenericMouseGestures_RO_t *gestureConfigRO)
{
    if ((projectAllocatedRadialContext == NULL) ||
        (formatterPair == NULL) ||
        (gestureConfigRO == NULL))
    {
        return osErrorParameter;
    }


    formatterPair->context = projectAllocatedRadialContext;
    formatterPair->handler = &HidReports_Radial;

//!!!! it so happens that init to 0 is generally a pretty useful init
// but I think we need better in terms of locality and self documentation.
// two documentation problems:  when 0 happens to be the right value
// but is eg from an enum, which inits matter and which are coincidental
// a comment regarding what I want to be 0 is better than nothing
// (and anything less won't do for sure
// --nothing forces comment to be updated when it should be)
// turns out 0 is fine for all currently (mostly inited later so actually don't care)
    memset(projectAllocatedRadialContext, 0, sizeof(*projectAllocatedRadialContext));
    // lastValidMask = 0
    
    GenericMouseGestures_NoTwoRest_NoPan_NoMechButton_Reset(gestureConfigRO);

    return osOK;
}

static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
    )
{
    HidReports_Radial_Ctx_t *ctx;

//!!!! debug time only for ROM space?
    if ((hFormatterContext == NULL) ||
        ((ctx = (HidReports_Radial_Ctx_t*)*hFormatterContext) == NULL) ||
        (contactData == NULL) ||
        (outputBuffer == NULL) ||
        (bufferLength == NULL))
    {
        return osErrorParameter;
    }
    
    // Process gesture code
    GenericMouseGestures_NoTwoRest_NoPan_NoMechButton_ProcessFrame(contactData, &ctx->gestureData);

//!!!!!! need new
int32_t NewTrack = 0;
int32_t lastang = 0;
//!!!!!! need allocation
int32_t Alloc [10] = { 0 };
int32_t FTrack[10] = { 0 };
#define ALLOC_0 (0)
    if (1 & contactData->contactValidMask)
    {
        if (0 == (1 & ctx->lastValidMask)) { NewTrack = 1; }
        else { FTrack[Alloc[ALLOC_0]] = 2; }
    }
    ctx->lastValidMask = contactData->contactValidMask;

    //////////////////////////////////////////////////////////////////////////
    // DIAL_SWIRL

    uint16_t cx;
    uint16_t cy;
    int32_t abdx;
    int32_t abdy;
    int32_t bcdx;
    int32_t bcdy;
    uint32_t abLen;
    uint32_t bcLen;
    bool abIsSeg;
    bool bcIsSeg;
    int32_t cross;
    int32_t swirlDial;

//    cx = FX[Alloc[ALLOC_0]];
//    cy = FY[Alloc[ALLOC_0]];
//!!!!!! need allocation
    cx = contactData->contacts[0].x;
    cy = contactData->contacts[0].y;

//!!!! could clean this up better (as in generic touchdowns and liftoffs)
//!!!!!! accumulate if unable to send?
    swirlDial = 0;

    if (   NewTrack || (0 == FTrack[Alloc[ALLOC_0]])
        || (1 == FTrack[Alloc[ALLOC_0]]) // !!!! I have the Age increment of FTrack out of order but NewTrack handles
       )
    {
        Filter_Init(&(ctx->SwirlFilterData), cx, cy);
        // initial touch
        // strategy for filtering A and B always filtered, C not (ie responsive)
        ctx->dial_ax = ctx->dial_bx = ctx->SwirlFilterData.FilteredX;
        ctx->dial_ay = ctx->dial_by = ctx->SwirlFilterData.FilteredY;
        ctx->dial_lastCross = 0;
    }
    else if (0 < FTrack[Alloc[ALLOC_0]])
    {

        abdx = ctx->dial_bx - ctx->dial_ax;
        abdy = ctx->dial_by - ctx->dial_ay;
        bcdx = cx - ctx->dial_bx;
        bcdy = cy - ctx->dial_by;

        abLen = BaptistaApproxDistance(abdx, abdy);
        bcLen = BaptistaApproxDistance(bcdx, bcdy);

#define DIAL_MIN_SEGMENT (8)
//#define DIAL_MIN_SEGMENT (15)
//#define DIAL_MIN_SEGMENT (30)
        abIsSeg = ((DIAL_MIN_SEGMENT < abLen) ? true : false); // !!!!opt: really 0 or IsSeg
        bcIsSeg = ((DIAL_MIN_SEGMENT < bcLen) ? true : false);

        // below this point C is filtered (except bcIsSeg is responsive)
        Filter_ApplyFilter(&(ctx->SwirlFilterData), cx, cy);

        if (bcIsSeg)
        {
            if (abIsSeg)
            {
                bcdx = ctx->SwirlFilterData.FilteredX - ctx->dial_bx;
                bcdy = ctx->SwirlFilterData.FilteredY - ctx->dial_by;

                // this sign of cross product gives clockwise is up volume
                cross = ((bcdx * abdy) - (abdx * bcdy));

#define DIAL_SWIRL_SCALE (4)
                swirlDial = cross;

                swirlDial /= DIAL_SWIRL_SCALE;

                if (0 < cross)
                {
                    if (0 > ctx->dial_lastCross)
                    {
                        swirlDial = 0;
                    }
                    ctx->dial_lastCross = 1;
                }
                else if (0 > cross)
                {
                    if (0 < ctx->dial_lastCross)
                    {
                        swirlDial = 0;
                    }
                    ctx->dial_lastCross = -1;
                }
                else
                {
                    ctx->dial_lastCross = 0;
                }
            }

            // either had both segments, or just bc
            // either way save bc as ab
            ctx->dial_ax = ctx->dial_bx;
            ctx->dial_ay = ctx->dial_by;
            ctx->dial_bx = ctx->SwirlFilterData.FilteredX;
            ctx->dial_by = ctx->SwirlFilterData.FilteredY;
        }
    }

    //////////////////////////////////////////////////////////////////////////
    // DIAL_EXPICIT_CENTER

    uint16_t ang = 0;
    int16_t dang;
    uint32_t dist;
    uint16_t fx, fy;
    int32_t dial;

#define CENTER_X (NUM_CNTS_PER_I * (NUM_X_I + 1) / 2)
#define CENTER_Y (NUM_CNTS_PER_I * (NUM_Y_I + 1) / 2)

//    fx = FX[Alloc[ALLOC_0]];
//    fy = FY[Alloc[ALLOC_0]];
//!!!!!! need allocation
    fx = contactData->contacts[0].x;
    fy = contactData->contacts[0].y;

    // translated absolute position is also delta position from center
    dist = BaptistaApproxDistance(fx - CENTER_X, fy - CENTER_Y);

//!!!! could clean this up better (as in generic touchdowns and liftoffs)
//!!!!!! accumulate if unable to send?
    dial = 0;

#define DIAL_KEEP_OUT (2 * NUM_CNTS_PER_I)

    if (
           NewTrack
        || (0 == FTrack[Alloc[ALLOC_0]])
        || (1 == FTrack[Alloc[ALLOC_0]]) // !!!! I have the Age increment of FTrack out of order but NewTrack handles
        || (dist < DIAL_KEEP_OUT)
        )
    {
        Filter_Init(&(ctx->CentFilterData), fx, fy);
    }
    else if (0 < FTrack[Alloc[ALLOC_0]])
    {
        // this sign gives clockwise is up volume
        // (which definitely seems backwards--maybe it is because Microsoft likes positive Y down the screen)
        //        dang = (lastang - ang);
        //! amazingly enough, because overflow in both spaces match
        // there is no fixup around angle 0
        //        Dial = (3600 * (dang)) >> 16;

        // filtering in this implementation is somewhere between
        // a kludge and elegant reuse of existing filter.
        // take last filtered position as current start,
        // filter in new position and use result as current change
        // (in process filter is updated for next time)

        lastang = ApproxArcTan(ctx->CentFilterData.FilteredX - CENTER_X, ctx->CentFilterData.FilteredY - CENTER_Y);
        Filter_ApplyFilter(&(ctx->CentFilterData), fx, fy);
        ang = ApproxArcTan(ctx->CentFilterData.FilteredX - CENTER_X, ctx->CentFilterData.FilteredY - CENTER_Y);
        dang = (int16_t) (lastang - ang);

        //! scaling here is pseudo absolute, I think, as in
        // we are outputting the change in actual physical angle
        dial = (HID_REPORTS_RADIAL_UNIT_SCALE * (dang)) >> 16;
    }

#if (DEBUG_TRACING == 1)
    QuickMeasView_SendTextPacket(QMV_TextData, "\nR ");
    QuickMeasView_SendSignedValueAsTextPacket(QMV_TextData, lastang, false);
    QuickMeasView_SendSignedValueAsTextPacket(QMV_TextData, contactData->contactValidMask, false);
    QuickMeasView_SendTextPacket(QMV_TextData, " ");
    QuickMeasView_SendSignedValueAsTextPacket(QMV_TextData, fx, false);
    QuickMeasView_SendTextPacket(QMV_TextData, " ");
    QuickMeasView_SendSignedValueAsTextPacket(QMV_TextData, fy, false);
    QuickMeasView_SendTextPacket(QMV_TextData, " ");
    QuickMeasView_SendSignedValueAsTextPacket(QMV_TextData, ctx->SwirlFilterData.FilteredX - CENTER_X, false);
    QuickMeasView_SendTextPacket(QMV_TextData, " ");
    QuickMeasView_SendSignedValueAsTextPacket(QMV_TextData, ctx->SwirlFilterData.FilteredY - CENTER_Y, false);
    QuickMeasView_SendTextPacket(QMV_TextData, " ");
    QuickMeasView_SendSignedValueAsTextPacket(QMV_TextData, ang, false);
    QuickMeasView_SendTextPacket(QMV_TextData, " ");
    QuickMeasView_SendSignedValueAsTextPacket(QMV_TextData, dial, false);
    QuickMeasView_SendTextPacket(QMV_TextData, " ");
    QuickMeasView_SendSignedValueAsTextPacket(QMV_TextData, swirlDial, false);
#endif

#define REPORT_SIZE (2 + 1 + 2) // Report size: Length(2), report ID, dial(2)

    dial = swirlDial; //!!!!!!!!!!!

     //!!!!!!!!! in the current contactData->contacts space this is backwards of what I would expect
    // (is it in the second or fourth quadrant?)
    dial = -dial;

    if ((0 != dial) || (ctx->LastTapSingleSentValue != ctx->gestureData.TapSingle))
    {
        outputBuffer[0] = REPORT_SIZE;
        outputBuffer[1] = 0;
        outputBuffer[2] = HID_Rep_ID_Radial;
        // I don't see this as a question of endianness, I see it as a question of HID spec
        outputBuffer[3] = (uint8_t) ((dial << 1) & 0xFE) | ((ctx->gestureData.TapSingle) ? 0x01 : 0); // bottom bit is button
        outputBuffer[4] = (uint8_t) ((dial >> 7) & 0xFF);

        // Send data via HW layer
//!!!!!! can this fail?
// if so, probably I'm the one that needs to know
        Cirque_HidHw->PendData(hidHwContext, REPORT_SIZE, outputBuffer);
        

        ctx->LastTapSingleSentValue = ctx->gestureData.TapSingle;
    }

    return HID_NO_REPORT_RETURN_VALUE;  // Report no return value because this function is either calling PendData itself, or no report is needed.
}

const Hid_InputFormatter_t   HidReports_Radial = {
    .id = HID_Rep_ID_Radial,
    .inputReportMode = Hid_InputReportMode_Relative,
    .Formatter = HidReport_FormatReport
};


/****** Helper functions ******/

// I'm not bothering to reverse engineer "format" comments
// as it was it returned full scale int16_t for signed full scale angle (-PI to +PI)
// reinterpretting as uint16_t means for unsigned full scale angle (0 to 2PI)

// I don't see how the internal documentation of this is self consistent
// (eg the division being further divided by 4)
// but it seems to deliver a good approximation

// folding and 1.15
// http://arch.ced.berkeley.edu/kap/discuss/index.php?p=/discussion/1208/quick-and-dirty-approximation-for-arctan-function
// site says 5 degrees error using FPDIV(y,x).  sounds hard to believe, but other than that works, I think.

uint16_t ApproxArcTan(int32_t x, int32_t y)
{
   uint8_t flags = 0;
//   int16_t tmp;
   int32_t tmp;
   int16_t atan;

#define NEG_Y (0x01)
#define NEG_X (0x02)
#define SWAP_XY (0x80)

// these macros treat 16 bit signed integers as 16-bit fixed point 
// quantities in 1.15 format.
#define FPMUL(x, y) ((int16_t)(((int32_t)x * (int32_t)y) >> 15))
#define FP_ONE (0x8000)
#define FP_HALF (0x4000)

//#define FPDIV(x, y) ((int16_t)(((int32_t)x << 15) / (int32_t) y))
//!? hard to believe this bug was masked in some (original) implementation
// with prior when x == y this comes out 0x8000 which is negative
// not sure about all x == y, but x = 1, y = 1 is clear enough
// clear enough that we have positive operands, lets get an unsigned result
// I even double checked the source web page.  Did he use a compiler/processor where shift of negative int doesn't sign extend?
#define FPDIV(x, y) ( (uint32_t) ( ((uint32_t)x << 15) / (uint32_t) y) )

   // fold input values into first 45 degree sector
   if (y < 0) {
      flags |= NEG_Y;
      y = -y;
   }

   if (x < 0) {
      flags |= NEG_X;
      x = -x;
   }

   if (y > x)
   {
      flags |= SWAP_XY;
      tmp = x;
      x = y;
      y = tmp;
   }

   // compute ratio y/x in 0.15 format.
   if (x == 0) {
   	 atan = 0;
   } else {
//!? this doesn't warn (even after I fixed FPDIV) in VS2013!  Do we have the warning turned off?
//	 atan = FPDIV(y, x) >> 2;
// I think it doesn't matter if type of atan is signed or unsigned.  Is there a cleaner/clearer way?
	 atan = (int16_t) (FPDIV(y, x) >> 2);
   }

   // unfold result
   if (flags & SWAP_XY)
   {
      atan = FP_HALF - atan;
   }

   if (flags & NEG_X)
   {
      atan = (int16_t)(FP_ONE - atan);
   }

   if (flags & NEG_Y)
   {
      atan = -atan;
   }

   return((uint16_t) atan);
}

/////////////////////////////////////////////////////
/*--------------------------------------------------------------------------*\
 
    Filename       : Filters.c
    Description    : 
 
  ------------------
    Date           : 11/30/10
    Copyright      : (C) 2010 by Cirque Corporation
 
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
    ---------   --------   ------------------------------------------------ - ported from Pinnacle 007:09D
    P.Jain      08/17/11   Ported from MSP430FR5739 to MSP430F2370
    M.Layton               modified for orthogonal patterns
 
\*--------------------------------------------------------------------------*/

//#include <stdint.h>
////#include "device.h"
//
//#include <stdbool.h>
//
//#include "HostRegs.h"
//#include "MeasData.h"
//#include "PersistentStorage.h"
//
//#include "AdaptExpFilter.h"
//#include "JitterFilter.h"
//#include "filters.h"

//unsigned short XPosHistory[NUM_POS_HIST_VALS];
//unsigned short YPosHistory[NUM_POS_HIST_VALS];
//
//unsigned short FilteredX = 0;
//unsigned short FilteredY = 0;
//
//unsigned short LeastChangeXHist = 0;
//unsigned short LeastChangeYHist = 0;                                                 
//
//signed char FilterExponent = 0;
//
//// External Variables -----------------------------------------
////  from JitterFilter4.c
//extern JitterFilterData XJitterFilterData;
//extern JitterFilterData YJitterFilterData;

void Filter_Init(ComboFilterData * ctx, unsigned short X, unsigned short Y )
{
    uint32_t temp;

    for( temp = 0; temp < NUM_POS_HIST_VALS; temp++ )
    {
        ctx->XPosHistory[temp] = X;
        ctx->YPosHistory[temp] = Y;
    }

    ctx->LeastChangeXHist = X;
    ctx->LeastChangeYHist = Y;

    ctx->FilteredX = X;
    ctx->FilteredY = Y;

    ctx->FilterExponent = FILTER_EXPONENT_INIT;

    ResetJitterFilterData(&(ctx->XJitterFilterData), X );
    ResetJitterFilterData(&(ctx->YJitterFilterData), Y );
}

void Filter_ApplyFilter(ComboFilterData * ctx, unsigned short X, unsigned short Y )
{
//! these type changes saved space generally (some benign)
//    unsigned char temp;
    uint32_t temp;
//    unsigned short MinAbsDiff = 0x7FFF;
    uint32_t MinAbsDiff = 0x7FFF;
//    unsigned short CurrentAbsDiff;
    uint32_t CurrentAbsDiff;
//    signed short temp16;
    int32_t temp16;
    //bool bLowNoiseFiltering = false;
//    unsigned char NumLeastChangeElements = NUM_POS_HIST_VALS;
    uint32_t NumLeastChangeElements = NUM_POS_HIST_VALS;

//!!!!! space?
    unsigned short Xtemp;
    unsigned short Ytemp;
//!!!! I think this is actually signed
    unsigned char Oppositetemp;
//!!!! I think this is actually signed
    unsigned char Sametemp;
    unsigned long temp32;

    Xtemp = X;
    Ytemp = Y;

    ProcessJitterFilterData( &(ctx->XJitterFilterData), X );
    ProcessJitterFilterData( &(ctx->YJitterFilterData), Y );

    Oppositetemp = (unsigned char) (ctx->XJitterFilterData.DirOpposite + ctx->YJitterFilterData.DirOpposite) / 2;
    Sametemp = (unsigned char) (ctx->XJitterFilterData.DirSame + ctx->YJitterFilterData.DirSame) / 2;

    ctx->XJitterFilterData.DirOpposite = ctx->YJitterFilterData.DirOpposite = (int8_t) Oppositetemp;
    ctx->XJitterFilterData.DirSame = ctx->YJitterFilterData.DirSame = (int8_t) Sametemp;
    
    //------

    ProcessJitterFilterData( &(ctx->XJitterFilterData), Xtemp );
    ProcessJitterFilterData( &(ctx->YJitterFilterData), Ytemp );

//!!!!!!hardcode enable
//    if( CFG1.HOSTREG__FILTER_CONTROL & HOSTREG__FILTER_CONTROL__JITTER_ENABLE )
    {
        X = ctx->XJitterFilterData.Filtered;
        Y = ctx->YJitterFilterData.Filtered;
    }

    // add x/y to position history
    for( temp = 0; temp < (NumLeastChangeElements - 1); temp++ )
    {
        ctx->XPosHistory[temp] = ctx->XPosHistory[temp + 1];
        ctx->YPosHistory[temp] = ctx->YPosHistory[temp + 1];
    }

    ctx->XPosHistory[NumLeastChangeElements - 1] = X;
    ctx->YPosHistory[NumLeastChangeElements - 1] = Y;

    // least change
    for( temp = 0; temp < NumLeastChangeElements; temp++ )
    {
        temp16 = ctx->FilteredX - ctx->XPosHistory[temp];
        if( temp16 < 0 ) temp16 = -temp16;
        CurrentAbsDiff = (uint32_t) temp16;

        temp16 = ctx->FilteredY - ctx->YPosHistory[temp];
        if( temp16 < 0 ) temp16 = -temp16;
        CurrentAbsDiff += (uint16_t)temp16;

        if( CurrentAbsDiff < MinAbsDiff )
        {
//!!!!!!hardcode enable
//            if( CFG1.HOSTREG__FILTER_CONTROL & HOSTREG__FILTER_CONTROL__LEAST_CHANGE_ENABLE )
            {
                X = ctx->XPosHistory[temp];
                Y = ctx->YPosHistory[temp];
            }
            MinAbsDiff = CurrentAbsDiff;
        }
    }

    temp16 = X - ctx->LeastChangeXHist;
    if( temp16 < 0 ) temp16 = -temp16;
    CurrentAbsDiff = (uint32_t) temp16;
    temp16 = Y - ctx->LeastChangeYHist;
    if( temp16 < 0 ) temp16 = -temp16;
    CurrentAbsDiff += (uint16_t)temp16;

    // smoothing
    temp16 = X + ctx->LeastChangeXHist;
    ctx->LeastChangeXHist = X;
//!!!!!!hardcode enable
//    if( (CFG1.HOSTREG__FILTER_CONTROL & HOSTREG__FILTER_CONTROL__SMOOTHING_ENABLE) ) //&& !bLowNoiseFiltering )
    {
        X = (uint16_t) (temp16 >> 1);
    }

    temp16 = Y + ctx->LeastChangeYHist;
    ctx->LeastChangeYHist = Y;
//!!!!opt Code for the cost of a local, repeated code can be eliminated

//!!!!!!hardcode enable
//    if( (CFG1.HOSTREG__FILTER_CONTROL & HOSTREG__FILTER_CONTROL__SMOOTHING_ENABLE) ) //&& !bLowNoiseFiltering )
    {
        Y = (uint16_t) (temp16 >> 1);
    }
    
    // exponential
    temp16 = (int32_t) (CurrentAbsDiff << 1);
//!!!!!! hardcode
//    temp16 -= CFG1.ExponentialDXY;
    temp16 -= 70;
    temp16 += (signed short)ctx->FilterExponent;

    if( temp16 < 0 )
        ctx->FilterExponent++;
    else if( temp16 > 0 )
        ctx->FilterExponent -= 3;

    if( ctx->FilterExponent < 2 ) 
        ctx->FilterExponent = 2;
    else if(ctx->FilterExponent > 56 )
        ctx->FilterExponent = 56;

    CurrentAbsDiff = (uint32_t) (ctx->FilterExponent >> 1);
    //! CurrentAbsDiff is temp containing exponent to apply

//!!!!!!hardcode enable
//    if( CFG1.HOSTREG__FILTER_CONTROL & HOSTREG__FILTER_CONTROL__ADAPTIVE_EXP_ENABLE )
    {
        temp32 = (unsigned long)ctx->FilteredX;
        temp32 *= CurrentAbsDiff;
        temp32 += ((unsigned long)X * (32 - CurrentAbsDiff));
        temp32 >>= 5;
        ctx->FilteredX = (unsigned short)temp32;
    
        temp32 = (unsigned long)ctx->FilteredY;
        temp32 *= CurrentAbsDiff;
        temp32 += ((unsigned long)Y * (32 - CurrentAbsDiff));
        temp32 >>= 5;
        ctx->FilteredY = (unsigned short)temp32;
    }
    //else
    //{
    //    FilteredX = X;
    //    FilteredY = Y;
    //}
}

/*--------------------------------------------------------------------------*\
 
    Filename       : JitterFilter4.cpp
    Description    : Definition of jitter filter 4
  ------------------
    Date           : 7/21/11
    Copyright      : (C) 2011 by Cirque Corporation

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
    ---------   --------   ------------------------------------------------ - ported from PC code
    M.Layton                 modified
 
\*--------------------------------------------------------------------------*/

//#include <stdbool.h>
//#include <stdint.h>
//
//#include <stdlib.h>  
//             
//#include "my_defines.h"             
//#include "HostRegs.h"
//#include "MeasData.h"
//#include "PersistentStorage.h"
//
//#include "JitterFilter.h"

//JitterFilterData XJitterFilterData;
//JitterFilterData YJitterFilterData;

void ResetJitterFilterData( JitterFilterData* pJitterFilterData, unsigned short NewValue )
{
    pJitterFilterData->DirOpposite = 1;
    pJitterFilterData->DirSame = 1;
    pJitterFilterData->Filtered = NewValue;
    pJitterFilterData->LastValue = NewValue;
    pJitterFilterData->LastDir = 0;
    pJitterFilterData->Magnitude = 1;
}

unsigned short ProcessJitterFilterData( JitterFilterData* pJitterFilterData, unsigned short NewValue )
{
    uint16_t temp16_1;
    uint32_t temp32_2;


    pJitterFilterData->Magnitude = (uint16_t)Abs32( (int32_t)NewValue - (int32_t)pJitterFilterData->LastValue );
    if( pJitterFilterData->Magnitude == 0 ) pJitterFilterData->Magnitude = 1;

    if( NewValue > pJitterFilterData->LastValue )
    {
        if( pJitterFilterData->LastDir == 1
//!!!!!! hardcode
//           || pJitterFilterData->Magnitude < CFG1.JitterEngageThreshold
           || pJitterFilterData->Magnitude < 3
          )
        {
            pJitterFilterData->DirSame++;
            pJitterFilterData->DirOpposite--;
        }
        else
        {
            pJitterFilterData->DirOpposite++;
            pJitterFilterData->DirSame--;
        }

        pJitterFilterData->LastDir = 1;
    }
    else if( NewValue < pJitterFilterData->LastValue )
    {
        if( pJitterFilterData->LastDir == -1
//!!!!!! hardcode
//           || pJitterFilterData->Magnitude < CFG1.JitterEngageThreshold
           || pJitterFilterData->Magnitude < 3
          )
        {
            pJitterFilterData->DirSame++;
            pJitterFilterData->DirOpposite--;
        }
        else
        {
            pJitterFilterData->DirOpposite++;
            pJitterFilterData->DirSame--;
        }

        pJitterFilterData->LastDir = -1;
    }
    
    if( pJitterFilterData->DirOpposite < OPPOSITE_DIR_MIN ) pJitterFilterData->DirOpposite = OPPOSITE_DIR_MIN;
//!!!!!!hardcode
//    if( pJitterFilterData->DirOpposite > CFG1.JitterOppositeMax ) pJitterFilterData->DirOpposite = CFG1.JitterOppositeMax;
    if( pJitterFilterData->DirOpposite > 16 ) pJitterFilterData->DirOpposite = 16;

    if( pJitterFilterData->DirSame < SAME_DIR_MIN ) pJitterFilterData->DirSame = SAME_DIR_MIN;
//!!!!!!hardcode
//    if( pJitterFilterData->DirSame > CFG1.JitterSameMax ) pJitterFilterData->DirSame = CFG1.JitterSameMax;
    if( pJitterFilterData->DirSame > 16 ) pJitterFilterData->DirSame = 16;

    temp16_1 = (uint16_t) (pJitterFilterData->DirSame + pJitterFilterData->DirOpposite);
    if( temp16_1 == 0 ) temp16_1 = 1;
    
    temp32_2 = (((unsigned long)NewValue * (unsigned long)(pJitterFilterData->DirSame)) + 
                ((unsigned long)pJitterFilterData->Filtered * ((unsigned long)pJitterFilterData->DirOpposite)));
    temp32_2 /= temp16_1;

    pJitterFilterData->Filtered = (uint16_t) temp32_2;

    pJitterFilterData->LastValue = NewValue;

    return( pJitterFilterData->Filtered );
}

/////////////////////////////////////////////////////
