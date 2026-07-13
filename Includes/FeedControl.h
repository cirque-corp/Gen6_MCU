/*--------------------------------------------------------------------------*\
 
    Filename       : FeedControl.h
    Description    : 
  ------------------
    Date           : 01/15/13
    Copyright      : (C) 2013 by Cirque Corporation
    Author         : David Taylor
 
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
    D.Taylor    01/15/13    born

\*--------------------------------------------------------------------------*/

#ifndef __FEEDCONTROL_H__
#define __FEEDCONTROL_H__

#include <stdbool.h>

#include "FeedControlMap.h"

void FeedControl__Init( Config_FeedControl_RW_t *configRW, FeedInterface primary, FeedInterface secondary );

// Feed Control
void FeedControl__Enable_PS2( void );
void FeedControl__Disable_PS2( void );
bool FeedControl__IsFeedEnabled_PS2( void );

void FeedControl__Enable_USB( void );
void FeedControl__Disable_USB( void );
bool FeedControl__IsFeedEnabled_USB( void );

void FeedControl__Enable_I2C( void );
void FeedControl__Disable_I2C( void );
bool FeedControl__IsFeedEnabled_I2C( void );

bool FeedControl__IsFeedEnabled_ActiveInterface( void );

// Feed Interface
bool FeedControl__SetFeedInterface_PS2( bool bLockInterface );
bool FeedControl__SetFeedInterface_USB( bool bLockInterface );
bool FeedControl__SetFeedInterface_I2C( bool bLockInterface );

FeedInterface FeedControl__GetFeedInterface( void );
FeedInterface FeedControl__GetHwInterface( void );

// Lock Priority
bool FeedControl__GetLockPriority_PS2( void );
bool FeedControl__GetLockPriority_USB( void );
bool FeedControl__GetLockPriority_I2C( void );

// Feed Type control
void FeedControl__SetFeedTypeAbsolute_PS2( void );
void FeedControl__SetFeedTypeRelative_PS2( void );
void FeedControl__SetFeedTypeAdvanced_PS2( void );
void FeedControl__SetFeedTypeNormal_PS2( void );

void FeedControl__SetFeedTypeAbsolute_USB( void );
void FeedControl__SetFeedTypeRelative_USB( void );
void FeedControl__SetFeedTypeAdvanced_USB( void );
void FeedControl__SetFeedTypeNormal_USB( void );

void FeedControl__SetFeedTypeAbsolute_I2C( void );
void FeedControl__SetFeedTypeRelative_I2C( void );
void FeedControl__SetFeedTypeAdvanced_I2C( void );
void FeedControl__SetFeedTypeNormal_I2C( void );

void FeedControl__SetFeedTypeAbsolute_ActiveInterface( void );
void FeedControl__SetFeedTypeRelative_ActiveInterface( void );
void FeedControl__SetFeedTypeAdvanced_ActiveInterface( void );
void FeedControl__SetFeedTypeNormal_ActiveInterface( void );

// Feed Type Query
bool FeedControl__IsFeedTypeRelative_PS2( void );
bool FeedControl__IsFeedTypeAbsolute_PS2( void );
bool FeedControl__IsFeedTypeAdvanced_PS2( void );
bool FeedControl__IsFeedTypeNormal_PS2( void );

bool FeedControl__IsFeedTypeRelative_USB( void );
bool FeedControl__IsFeedTypeAbsolute_USB( void );
bool FeedControl__IsFeedTypeAdvanced_USB( void );
bool FeedControl__IsFeedTypeNormal_USB( void );

bool FeedControl__IsFeedTypeRelative_I2C( void );
bool FeedControl__IsFeedTypeAbsolute_I2C( void );
bool FeedControl__IsFeedTypeAdvanced_I2C( void );
bool FeedControl__IsFeedTypeNormal_I2C( void );

bool FeedControl__IsFeedTypeRelative_ActiveInterface( void );
bool FeedControl__IsFeedTypeAbsolute_ActiveInterface( void );

bool FeedControl__IsFeedTypeNormal_ActiveInterface( void );
bool FeedControl__IsFeedTypeAdvanced_ActiveInterface( void );

#endif //__FEEDCONTROL_H__
