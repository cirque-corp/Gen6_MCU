#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    QuickMemAccess.h
 * @brief   This file contains the implementation of the QuickMemAccess
 * 		    interface
 *
 * @date    2016-06-13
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

#ifndef __QUICKMEMACCESS_H__
/** @cond GUARD_MACRO */
#define __QUICKMEMACCESS_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

#include "CmdInterface.h"

// Ensure CmdInterface buffer is large enough --> 4 byte address + 1 byte data size + 255 byte max data = 260 byte min
#if (CMDINTERFACE_DATA_BUFFER_SIZE < 260)
    #error WARNING - CmdInterface data buffer not big enough to accomodate max QMA data.
#endif

/**
 * QMA_Command
 *
 * @brief Values that represent qma commands
 */
typedef enum QMA_Command
{
    QMA_CMD_WRITE = 0,  /**< An enum constant representing the qma command write option */
    QMA_CMD_READ,		/**< An enum constant representing the qma command read option */
    
} QMA_Command;

/**
 * QMA_Response
 *
 * @brief Values that represent qma responses
 */
typedef enum QMA_Response
{
    QMA_RESP_SUCCESS = 0,		/**< An enum constant representing the qma resp success option */
    QMA_RESP_CHECKSUM_ERROR,	/**< An enum constant representing the qma resp checksum error option */   

} QMA_Response;

extern CmdInterface_Info_t QMACmdInterfaceInfo; /**< Information describing the qma command interface */

/**
 * @fn bool QuickMemAccess_ProcessCommand( CmdInterface_Info_t* pCmdInterface );
 *
 * @brief Quick memory access process command
 *
 * @param [in,out] pCmdInterface If non-null, the command interface.
 *
 * @return True if it succeeds, false if it fails.
 */
bool QuickMemAccess_ProcessCommand( CmdInterface_Info_t* pCmdInterface );

/**
 * @fn void QuickMemAccess_SendByteBuffer( uint8_t* pBuffer, uint32_t numBytes );
 *
 * @brief A project-defined function used by the QuickMemAccess interface to send response data.
 *
 * @param [   out] pBuffer A buffer of data to be sent out the interface
 * @param          numBytes The number of valid bytes in pBuffer to send
 */
void QuickMemAccess_SendByteBuffer( uint8_t* pBuffer, uint32_t numBytes );

#endif // __QUICKMEMACCESS_H__


#ifdef __cplusplus
}
#endif
