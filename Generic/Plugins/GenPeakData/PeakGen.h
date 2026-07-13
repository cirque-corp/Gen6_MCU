/*--------------------------------------------------------------------------*\

    Filename       : PeakGen.h
    Description    : 
 
  ------------------
    Date           : May 14, 2012
    Copyright      : (C) 2012 by Cirque Corporation
 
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
 
|*--------------------------------------------------------------------------*|

       Revision Log:

       WHO        WHEN                          WHAT                                            
    ---------   --------    ------------------------------------------------
 
\*--------------------------------------------------------------------------*/



#ifndef __PEAKGEN_H__
#define __PEAKGEN_H__

#include <stdint.h>
#include "MeasResultDescriptor.h"

void GenPeakData(uint16_t xSize, uint16_t ySize, int16_t *buffer, uint16_t *pXPeak, uint16_t *pYPeak);

#endif /* __PEAKGEN_H__ */
