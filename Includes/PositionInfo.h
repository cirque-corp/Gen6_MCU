#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    PositionInfo.h
 * @brief   This file contains the declaration of the Position Info.
 *
 * @date    2016-04-24
 * @copyright (C) 2016 by Cirque Corporation
 *
 * @attention
 *
 * This Software is copyrighted and owned by Cirque Corporation and is being
 * licensed, not sold.  Licensee acknowledges that the Software contains
 * copyrighted and proprietary material and Licensee may not decompile,
 * reverse engineer or otherwise reduce the object code form of the
 * Software.  Licensee may not modify, sell, rent, lease, loan, distribute,
 * or create derivative works based upon the Software in whole or in part.
 * Licensee may not remove any copyright or other proprietary notices from
 * the Software.  Licensee may not copy or reproduce the Software.  Cirque
 * Corporation does not grant any express or implied right to Licensee
 * under any patents, copyrights, trademarks, trade secret or any other
 * intellectual property or proprietary right.
 *
 ******************************************************************************
 */

#ifndef __POSITION_INFO_H__
/** @cond GUARD_MACRO */
#define __POSITION_INFO_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>

/** Data representing a contact's position. */
typedef struct Position_s
{
    uint32_t bValid;	/**< The position valid state*/
    uint16_t X;			/**< The X position */
    uint16_t Y;			/**< The Y position */
    uint16_t Zx;		/**< The Zx value */
    uint16_t Zy;		/**< The Zy vlaue */

} Position_t;

#endif // __POSITION_INFO_H__


#ifdef __cplusplus
}
#endif
