#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    ExtAccessCmdInterface.h
 * @brief   This file contains the implementation of the ExtAccess command 
 * 			interface
 *
 * @date    2019-04-11
 * @copyright (C) 2019 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#ifndef __EXTACCESSCMDINTERFACE_H__
/** @cond GUARD_MACRO */
#define __EXTACCESSCMDINTERFACE_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

#include "CmdInterface.h"

//// Ensure CmdInterface buffer is large enough --> 4 byte address + 1 byte data size + 255 byte max data = 260 byte min
//#if (CMDINTERFACE_DATA_BUFFER_SIZE < 260)
//    #error WARNING - CmdInterface data buffer not big enough to accomodate max System data.
//#endif

/**
 * ExtAccessCmdInterfaceCommand
 *
 * @brief Values that represent system interface commands
 */
typedef enum ExtAccessCmdInterfaceCommand
{
    EXTACCESSCMDINTERFACE_CMD_READ = 0,
    EXTACCESSCMDINTERFACE_CMD_WRITE = 1,
    EXTACCESSCMDINTERFACE_CMD_INVALID = 255,
} ExtAccessCmdInterfaceCommand;

/**
 * ExtAccessCmdInterfaceResponse
 *
 * @brief Values that represent systems interface responses
 */
typedef enum ExtAccessCmdInterfaceResponse
{
    EXTACCESSCMDINTERFACE_RESP_SUCCESS = 0,		
    EXTACCESSCMDINTERFACE_RESP_CHECKSUM_ERROR = 1,
    EXTACCESSCMDINTERFACE_RESP_INVALID_OPERAND = 2,    

} ExtAccessCmdInterfaceResponse;

extern CmdInterface_Info_t ExtAccessCmdInterface; /**< Information describing the system command interface */

/**
 * @fn bool ExtAccessCmdInterface_ProcessCommand( CmdInterface_Info_t* pCmdInterface );
 *
 * @brief ExtAccess command interface process command
 *
 * @param [in,out] pCmdInterface If non-null, the command interface.
 *
 * @return True if it succeeds, false if it fails.
 */
bool ExtAccessCmdInterface_ProcessCommand( CmdInterface_Info_t* pCmdInterface );

/**
 * @fn void ExtAccessCmdInterface_SendByteBuffer( uint8_t* pBuffer, uint32_t numBytes );
 *
 * @brief A project-defined function used by the ExtAccessCmd interface to send response data.
 *
 * @param [   out] pBuffer A buffer of data to be sent out the interface
 * @param          numBytes The number of valid bytes in pBuffer to send
 */
void ExtAccessCmdInterface_SendByteBuffer( uint8_t* pBuffer, uint32_t numBytes );

#endif // __EXTACCESSCMDINTERFACE_H__


#ifdef __cplusplus
}
#endif
