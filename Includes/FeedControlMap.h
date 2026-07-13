/*--------------------------------------------------------------------------*\
 
    Filename       : FeedControlMap.h
    Description    : Maps feed control registers and bits
  ------------------
    Date           : 07/15/14
    Copyright      : (C) 2014 by Cirque Corporation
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
    D.Taylor    07/15/14    born

\*--------------------------------------------------------------------------*/

#ifndef __FEEDCONTROLMAP_H__
#define __FEEDCONTROLMAP_H__

#include "Config_FeedControl.h"

// common
#define DATA_PORT_LOCK_REG                      (FeedControlConfig->feedConfig2)
#define DATA_PORT_LOCK__LOCK_BIT                (FeedConfig2_LockDataPort)

#define DATA_PORT_SELECT_REG                    (FeedControlConfig->feedConfig2)
#define DATA_PORT_SELECT__PORT_BIT              (FeedConfig2_DataPort_Primary0_Secondary1)
#define DATA_PORT_SELECT__PRIMARY_PORT_VALUE    (0)
#define DATA_PORT_SELECT__SECONDARY_PORT_VALUE  (DATA_PORT_SELECT__PORT_BIT)

#define INTERFACE_PRIORITY_CTRL_REG             (FeedControlConfig->feedConfig3)

#define FEED_CTRL_REG                           (FeedControlConfig->feedConfig3)
#define FEED_DATA_TYPE_REG                      (FeedControlConfig->feedConfig4)
#define FEED_DATA_ADV_REG                       (FeedControlConfig->feedConfig4)

#define PRIMARY_FEED_REG                        (FeedControlConfig->feedConfig2)
#define PRIMARY_FEED__MASK                      (FeedConfig2_PrimaryFeedMask)
#define PRIMARY_FEED__SHIFT                     (FeedConfig2_PrimaryFeedShift)

#define SECONDARY_FEED_REG                      (FeedControlConfig->feedConfig2)
#define SECONDARY_FEED__MASK                    (FeedConfig2_SecondaryFeedMask)
#define SECONDARY_FEED__SHIFT                   (FeedConfig2_SecondaryFeedShift)

// I2C
#define I2C_FEED_CTRL_REG                       (FeedControlConfig->feedConfig3)
#define I2C_FEED_CTRL__FEED_ENABLE_BIT          (FeedConfig3_I2C_FeedEnable)
#define I2C_FEED_CTRL__ENABLE_VALUE             (I2C_FEED_CTRL__FEED_ENABLE_BIT)
#define I2C_FEED_CTRL__DISABLE_VALUE            (0)

#define I2C_DATA_TYPE_REG                       (FeedControlConfig->feedConfig4)
#define I2C_DATA_TYPE__DATA_TYPE_BIT            (FeedConfig4_I2C_DataType_Rel0_Abs1)
#define I2C_DATA_TYPE__RELATIVE_VALUE           (0)
#define I2C_DATA_TYPE__ABSOLUTE_VALUE           (I2C_DATA_TYPE__DATA_TYPE_BIT)

#define I2C_DATA_ADV_REG                        (FeedControlConfig->feedConfig4)
#define I2C_DATA_ADV__DATA_TYPE_BIT             (FeedConfig4_I2C_DataType_Norm0_Adv1)
#define I2C_DATA_ADV__NORMAL_VALUE              (0)
#define I2C_DATA_ADV__ADVANCED_VALUE            (I2C_DATA_ADV__DATA_TYPE_BIT)

#define I2C_PRIORITY_CTRL_BIT                   (FeedConfig3_I2C_InterfacePriority)

// PS2
#define PS2_FEED_CTRL_REG                       (FeedControlConfig->feedConfig3)
#define PS2_FEED_CTRL__FEED_ENABLE_BIT          (FeedConfig3_PS2_FeedEnable)
#define PS2_FEED_CTRL__ENABLE_VALUE             (PS2_FEED_CTRL__FEED_ENABLE_BIT)
#define PS2_FEED_CTRL__DISABLE_VALUE            (0)

#define PS2_DATA_TYPE_REG                       (FeedControlConfig->feedConfig4)
#define PS2_DATA_TYPE__DATA_TYPE_BIT            (FeedConfig4_PS2_DataType_Rel0_Abs1)
#define PS2_DATA_TYPE__RELATIVE_VALUE           (0)
#define PS2_DATA_TYPE__ABSOLUTE_VALUE           (PS2_DATA_TYPE__DATA_TYPE_BIT)

#define PS2_DATA_ADV_REG                        (FeedControlConfig->feedConfig4)
#define PS2_DATA_ADV__DATA_TYPE_BIT             (FeedConfig4_PS2_DataType_Norm0_Adv1)
#define PS2_DATA_ADV__NORMAL_VALUE              (0)
#define PS2_DATA_ADV__ADVANCED_VALUE            (PS2_DATA_ADV__DATA_TYPE_BIT)

#define PS2_PRIORITY_CTRL_BIT                   (FeedConfig3_PS2_InterfacePriority)

// USB
#define USB_FEED_CTRL_REG                       (FeedControlConfig->feedConfig3)
#define USB_FEED_CTRL__FEED_ENABLE_BIT          (FeedConfig3_USB_FeedEnable)
#define USB_FEED_CTRL__ENABLE_VALUE             (USB_FEED_CTRL__FEED_ENABLE_BIT)
#define USB_FEED_CTRL__DISABLE_VALUE            (0)

#define USB_DATA_TYPE_REG                       (FeedControlConfig->feedConfig4)
#define USB_DATA_TYPE__DATA_TYPE_BIT            (FeedConfig4_USB_DataType_Rel0_Abs1)
#define USB_DATA_TYPE__RELATIVE_VALUE           (0)
#define USB_DATA_TYPE__ABSOLUTE_VALUE           (USB_DATA_TYPE__DATA_TYPE_BIT)

#define USB_DATA_ADV_REG                        (FeedControlConfig->feedConfig4)
#define USB_DATA_ADV__DATA_TYPE_BIT             (FeedConfig4_USB_DataType_Norm0_Adv1)
#define USB_DATA_ADV__NORMAL_VALUE              (0)
#define USB_DATA_ADV__ADVANCED_VALUE            (USB_DATA_ADV__DATA_TYPE_BIT)

#define USB_PRIORITY_CTRL_BIT                   (FeedConfig3_USB_InterfacePriority)

#endif //__FEEDCONTROLMAP_H__

