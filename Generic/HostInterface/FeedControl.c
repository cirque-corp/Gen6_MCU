/*--------------------------------------------------------------------------*\
 
    Filename       : FeedControl.c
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

#include "FeedControl.h"

Config_FeedControl_RW_t *FeedControlConfig;

void FeedControl__Init( Config_FeedControl_RW_t *configRW, FeedInterface primary, FeedInterface secondary )
{
    FeedControlConfig = configRW;

    PRIMARY_FEED_REG &= (uint8_t)~( PRIMARY_FEED__MASK );
    PRIMARY_FEED_REG |= ( primary << PRIMARY_FEED__SHIFT ) & PRIMARY_FEED__MASK;

    SECONDARY_FEED_REG &= (uint8_t)~( SECONDARY_FEED__MASK );
    SECONDARY_FEED_REG |= ( secondary << SECONDARY_FEED__SHIFT ) & SECONDARY_FEED__MASK;
}

// Feed Control
//  PS2
void FeedControl__Enable_PS2( void )
{
    PS2_FEED_CTRL_REG &= (uint8_t)~PS2_FEED_CTRL__FEED_ENABLE_BIT;
    PS2_FEED_CTRL_REG |= PS2_FEED_CTRL__ENABLE_VALUE;
}

void FeedControl__Disable_PS2( void )
{
    PS2_FEED_CTRL_REG &= (uint8_t)~PS2_FEED_CTRL__FEED_ENABLE_BIT;
    PS2_FEED_CTRL_REG |= PS2_FEED_CTRL__DISABLE_VALUE;
}

bool FeedControl__IsFeedEnabled_PS2( void )
{
    return(bool)( (PS2_FEED_CTRL_REG & PS2_FEED_CTRL__FEED_ENABLE_BIT) == PS2_FEED_CTRL__ENABLE_VALUE );
}

//  USB
void FeedControl__Enable_USB( void )
{
    USB_FEED_CTRL_REG &= (uint8_t)~USB_FEED_CTRL__FEED_ENABLE_BIT;
    USB_FEED_CTRL_REG |= USB_FEED_CTRL__ENABLE_VALUE;
}

void FeedControl__Disable_USB( void )
{
    USB_FEED_CTRL_REG &= (uint8_t)~USB_FEED_CTRL__FEED_ENABLE_BIT;
    USB_FEED_CTRL_REG |= USB_FEED_CTRL__DISABLE_VALUE;
}

bool FeedControl__IsFeedEnabled_USB( void )
{
    return(bool)( (USB_FEED_CTRL_REG & USB_FEED_CTRL__FEED_ENABLE_BIT) == USB_FEED_CTRL__ENABLE_VALUE );
}

//  I2C
void FeedControl__Enable_I2C( void )
{
    I2C_FEED_CTRL_REG &= (uint8_t)~I2C_FEED_CTRL__FEED_ENABLE_BIT;
    I2C_FEED_CTRL_REG |= I2C_FEED_CTRL__ENABLE_VALUE;
}

void FeedControl__Disable_I2C( void )
{
    I2C_FEED_CTRL_REG &= (uint8_t)~I2C_FEED_CTRL__FEED_ENABLE_BIT;
    I2C_FEED_CTRL_REG |= I2C_FEED_CTRL__DISABLE_VALUE;
}

bool FeedControl__IsFeedEnabled_I2C( void )
{
    return(bool)( (I2C_FEED_CTRL_REG & I2C_FEED_CTRL__FEED_ENABLE_BIT) == I2C_FEED_CTRL__ENABLE_VALUE );
}

// Feed Interface
bool FeedControl__SetFeedInterface_PS2( bool bLockInterface )
{
    if( DATA_PORT_LOCK_REG & DATA_PORT_LOCK__LOCK_BIT )
    {
        return( false );
    }

    if ( ( ( PRIMARY_FEED_REG & PRIMARY_FEED__MASK ) >> PRIMARY_FEED__SHIFT ) == PS2_FEED_INTERFACE )
    {
        DATA_PORT_SELECT_REG &= (uint8_t)~DATA_PORT_SELECT__PORT_BIT;
    }
    else
    {
        DATA_PORT_SELECT_REG |= DATA_PORT_SELECT__PORT_BIT;
    }
    
    if( bLockInterface )
    {
        DATA_PORT_LOCK_REG |= DATA_PORT_LOCK__LOCK_BIT;
    }
    
    return( true );
}

bool FeedControl__SetFeedInterface_USB( bool bLockInterface )
{
    if( DATA_PORT_LOCK_REG & DATA_PORT_LOCK__LOCK_BIT )
    {
        return( false );
    }

    if ( ( ( PRIMARY_FEED_REG & PRIMARY_FEED__MASK ) >> PRIMARY_FEED__SHIFT ) == USB_FEED_INTERFACE )
    {
        DATA_PORT_SELECT_REG &= (uint8_t)~DATA_PORT_SELECT__PORT_BIT;
    }
    else
    {
        DATA_PORT_SELECT_REG |= DATA_PORT_SELECT__PORT_BIT;
    }
    
    if( bLockInterface )
    {
        DATA_PORT_LOCK_REG |= DATA_PORT_LOCK__LOCK_BIT;
    }
    
    return( true );
}

bool FeedControl__SetFeedInterface_I2C( bool bLockInterface )
{
    if( DATA_PORT_LOCK_REG & DATA_PORT_LOCK__LOCK_BIT )
    {
        return( false );
    }

    if ( ( ( PRIMARY_FEED_REG & PRIMARY_FEED__MASK ) >> PRIMARY_FEED__SHIFT ) == I2C_FEED_INTERFACE )
    {
        DATA_PORT_SELECT_REG &= (uint8_t)~DATA_PORT_SELECT__PORT_BIT;
    }
    else
    {
        DATA_PORT_SELECT_REG |= DATA_PORT_SELECT__PORT_BIT;
    }
    
    if( bLockInterface )
    {
        DATA_PORT_LOCK_REG |= DATA_PORT_LOCK__LOCK_BIT;
    }
    
    return( true );
}

FeedInterface FeedControl__GetFeedInterface( void )
{
    if( (DATA_PORT_SELECT_REG & DATA_PORT_SELECT__PORT_BIT) == DATA_PORT_SELECT__PRIMARY_PORT_VALUE )
    {
        return( PRIMARY_FEED_INTERFACE );
    }

    return( SECONDARY_FEED_INTERFACE );
}

FeedInterface FeedControl__GetHwInterface( void )
{
    if ( ( DATA_PORT_SELECT_REG & DATA_PORT_SELECT__PORT_BIT ) == DATA_PORT_SELECT__PRIMARY_PORT_VALUE )
    {
        // primary interface
        return ( FeedInterface ) ( ( PRIMARY_FEED_REG & PRIMARY_FEED__MASK ) >> PRIMARY_FEED__SHIFT );
    }
    else
    {
        // secondary interface
        return ( FeedInterface ) ( ( SECONDARY_FEED_REG & SECONDARY_FEED__MASK ) >> SECONDARY_FEED__SHIFT );
    }
}
    

// Lock Priority
bool FeedControl__GetLockPriority_PS2( void )
{
    return(bool)( ( INTERFACE_PRIORITY_CTRL_REG & PS2_PRIORITY_CTRL_BIT ) != 0 );
}

bool FeedControl__GetLockPriority_USB( void )
{
    return(bool)( ( INTERFACE_PRIORITY_CTRL_REG & USB_PRIORITY_CTRL_BIT ) != 0 );
}

bool FeedControl__GetLockPriority_I2C( void )
{
    return(bool)( ( INTERFACE_PRIORITY_CTRL_REG & I2C_PRIORITY_CTRL_BIT ) != 0 );
}

// Feed Type Control
//  PS2
void FeedControl__SetFeedTypeAbsolute_PS2( void )
{
    PS2_DATA_TYPE_REG &= (uint8_t)~PS2_DATA_TYPE__DATA_TYPE_BIT;
    PS2_DATA_TYPE_REG |= PS2_DATA_TYPE__ABSOLUTE_VALUE;
}

void FeedControl__SetFeedTypeRelative_PS2( void )
{
    PS2_DATA_TYPE_REG &= (uint8_t)~PS2_DATA_TYPE__DATA_TYPE_BIT;
    PS2_DATA_TYPE_REG |= PS2_DATA_TYPE__RELATIVE_VALUE;
}

void FeedControl__SetFeedTypeAdvanced_PS2( void )
{
    PS2_DATA_ADV_REG &= (uint8_t)~PS2_DATA_ADV__DATA_TYPE_BIT;
    PS2_DATA_ADV_REG |= PS2_DATA_ADV__ADVANCED_VALUE;
}

void FeedControl__SetFeedTypeNormal_PS2( void )
{
    PS2_DATA_ADV_REG &= (uint8_t)~PS2_DATA_ADV__DATA_TYPE_BIT;
    PS2_DATA_ADV_REG |= PS2_DATA_ADV__NORMAL_VALUE;
}

//  USB
void FeedControl__SetFeedTypeAbsolute_USB( void )
{
    USB_DATA_TYPE_REG &= (uint8_t)~USB_DATA_TYPE__DATA_TYPE_BIT;
    USB_DATA_TYPE_REG |= USB_DATA_TYPE__ABSOLUTE_VALUE;
}

void FeedControl__SetFeedTypeRelative_USB( void )
{
    USB_DATA_TYPE_REG &= (uint8_t)~USB_DATA_TYPE__DATA_TYPE_BIT;
    USB_DATA_TYPE_REG |= USB_DATA_TYPE__RELATIVE_VALUE;
}

void FeedControl__SetFeedTypeAdvanced_USB( void )
{
    USB_DATA_ADV_REG &= (uint8_t)~USB_DATA_ADV__DATA_TYPE_BIT;
    USB_DATA_ADV_REG |= USB_DATA_ADV__ADVANCED_VALUE;
}

void FeedControl__SetFeedTypeNormal_USB( void )
{
    USB_DATA_ADV_REG &= (uint8_t)~USB_DATA_ADV__DATA_TYPE_BIT;
    USB_DATA_ADV_REG |= USB_DATA_ADV__NORMAL_VALUE;
}

//  I2C
void FeedControl__SetFeedTypeAbsolute_I2C( void )
{
    I2C_DATA_TYPE_REG &= (uint8_t)~I2C_DATA_TYPE__DATA_TYPE_BIT;
    I2C_DATA_TYPE_REG |= I2C_DATA_TYPE__ABSOLUTE_VALUE;
}

void FeedControl__SetFeedTypeRelative_I2C( void )
{
    I2C_DATA_TYPE_REG &= (uint8_t)~I2C_DATA_TYPE__DATA_TYPE_BIT;
    I2C_DATA_TYPE_REG |= I2C_DATA_TYPE__RELATIVE_VALUE;
}

void FeedControl__SetFeedTypeAdvanced_I2C( void )
{
    I2C_DATA_ADV_REG &= (uint8_t)~I2C_DATA_ADV__DATA_TYPE_BIT;
    I2C_DATA_ADV_REG |= I2C_DATA_ADV__ADVANCED_VALUE;
}

void FeedControl__SetFeedTypeNormal_I2C( void )
{
    I2C_DATA_ADV_REG &= (uint8_t)~I2C_DATA_ADV__DATA_TYPE_BIT;
    I2C_DATA_ADV_REG |= I2C_DATA_ADV__NORMAL_VALUE;
}

void FeedControl__SetFeedTypeAbsolute_ActiveInterface( void )
{
    uint8_t mask = 0x1 << ( FeedControl__GetHwInterface() * 2 );
    FEED_DATA_TYPE_REG |= mask;
}

void FeedControl__SetFeedTypeRelative_ActiveInterface( void )
{
    uint8_t mask = 0x1 << ( FeedControl__GetHwInterface() * 2 );
    FEED_DATA_TYPE_REG &= ~mask;
}

void FeedControl__SetFeedTypeAdvanced_ActiveInterface( void )
{
    uint8_t mask = 0x2 << ( FeedControl__GetHwInterface() * 2 );
    FEED_DATA_ADV_REG |= mask;
}

void FeedControl__SetFeedTypeNormal_ActiveInterface( void )
{
    uint8_t mask = 0x2 << ( FeedControl__GetHwInterface() * 2 );
    FEED_DATA_ADV_REG &= ~mask;
}


// Feed Type Query
//  PS2
bool FeedControl__IsFeedTypeRelative_PS2( void )
{
    if( (PS2_DATA_TYPE_REG & PS2_DATA_TYPE__DATA_TYPE_BIT) == PS2_DATA_TYPE__RELATIVE_VALUE )
        return( true );
    
    return( false );
}

bool FeedControl__IsFeedTypeAbsolute_PS2( void )
{
    return(bool)( !FeedControl__IsFeedTypeRelative_PS2() );
}

bool FeedControl__IsFeedTypeAdvanced_PS2( void )
{
    if ( ( PS2_DATA_ADV_REG & PS2_DATA_ADV__DATA_TYPE_BIT ) == PS2_DATA_ADV__ADVANCED_VALUE )
        return( true );

    return( false );
}

bool FeedControl__IsFeedTypeNormal_PS2( void )
{
    return(bool)( !FeedControl__IsFeedTypeAdvanced_PS2() );
}

//  USB
bool FeedControl__IsFeedTypeRelative_USB( void )
{
    if( (USB_DATA_TYPE_REG & USB_DATA_TYPE__DATA_TYPE_BIT) == USB_DATA_TYPE__RELATIVE_VALUE )
        return( true );
    
    return( false );
}

bool FeedControl__IsFeedTypeAbsolute_USB( void )
{
    return(bool)( !FeedControl__IsFeedTypeRelative_USB() );
}

bool FeedControl__IsFeedTypeAdvanced_USB( void )
{
    if ( ( USB_DATA_ADV_REG & USB_DATA_ADV__DATA_TYPE_BIT ) == USB_DATA_ADV__ADVANCED_VALUE )
        return( true );

    return( false );
}

bool FeedControl__IsFeedTypeNormal_USB( void )
{
    return(bool)( !FeedControl__IsFeedTypeAdvanced_USB() );
}

//  I2C
bool FeedControl__IsFeedTypeRelative_I2C( void )
{
    if( (I2C_DATA_TYPE_REG & I2C_DATA_TYPE__DATA_TYPE_BIT) == I2C_DATA_TYPE__RELATIVE_VALUE )
        return( true );
    
    return( false );
}

bool FeedControl__IsFeedTypeAbsolute_I2C( void )
{
    return(bool)( !FeedControl__IsFeedTypeRelative_I2C() );
}

bool FeedControl__IsFeedTypeAdvanced_I2C( void )
{
    if ( ( I2C_DATA_ADV_REG & I2C_DATA_ADV__DATA_TYPE_BIT ) == I2C_DATA_ADV__ADVANCED_VALUE )
        return( true );

    return( false );
}

bool FeedControl__IsFeedTypeNormal_I2C( void )
{
    return(bool)( !FeedControl__IsFeedTypeAdvanced_I2C() );
}

// Active Interface
bool FeedControl__IsFeedEnabled_ActiveInterface( void )
{
    uint8_t mask = 0x1 << FeedControl__GetHwInterface();
    if ( mask & FEED_CTRL_REG )
        return ( true );
    
    return( false );
}
    
bool FeedControl__IsFeedTypeRelative_ActiveInterface( void )
{
    uint8_t mask = 0x1 << ( FeedControl__GetHwInterface() * 2 );
    if ( mask & FEED_DATA_TYPE_REG )
        return ( false );

    return( true );
}

bool FeedControl__IsFeedTypeAbsolute_ActiveInterface( void )
{
    return(bool)( !FeedControl__IsFeedTypeRelative_ActiveInterface() );
}

bool FeedControl__IsFeedTypeNormal_ActiveInterface( void )
{
    uint8_t mask = 0x2 << ( FeedControl__GetHwInterface() * 2 );
    if ( mask & FEED_DATA_TYPE_REG )
        return ( false );

    return( true );
}

bool FeedControl__IsFeedTypeAdvanced_ActiveInterface( void )
{
    return(bool)( !FeedControl__IsFeedTypeNormal_ActiveInterface() );
}
