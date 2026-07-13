#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    XYFTrackEvalCmdInterface.h
 * @brief   This file contains the implementation of the XYFTrackEval command 
 * 			interface
 *
 * @date    2023-03-23
 * @copyright (C) 2023 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#ifndef __XYFTRACKEVALCMDINTERFACE_H__
/** @cond GUARD_MACRO */
#define __XYFTRACKEVALCMDINTERFACE_H__ /**< Guard macro */
/** @endcond */

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#if (CMDINTERFACE_XYF_TRACK_EVAL == 1)

#include <stdint.h>
#include <stdbool.h>

#include "CmdInterface.h"

// Ensure CmdInterface buffer is large enough --> 4 byte address + 1 byte data size + 
//  (NUM_DRIVES * NUM_SENSE * sizeof(int16_t) byte max data 
#if (CMDINTERFACE_DATA_BUFFER_SIZE < (4 + 1 + (DIMENSION_IMAGE_X * DIMENSION_IMAGE_Y * 2)))
    #error WARNING - CmdInterface data buffer not big enough to accomodate frame data.
#endif

/**
 * XYFTrackEvalCmdInterfaceCommand
 *
 * @brief Values that represent system interface commands
 */
typedef enum XYFTrackEvalCmdInterfaceCommand
{
    XYFTRACKEVALCMDINTERFACE_CMD_SEND_SETUP = 0,
    XYFTRACKEVALCMDINTERFACE_CMD_SEND_IMAGE = 1,
    XYFTRACKEVALCMDINTERFACE_CMD_INVALID = 255,
} XYFTrackEvalCmdInterfaceCommand;

/**
 * XYFTrackEvalCmdInterfaceResponse
 *
 * @brief Values that represent systems interface responses
 */
typedef enum XYFTrackEvalCmdInterfaceResponse
{
    XYFTRACKEVALCMDINTERFACE_RESP_SUCCESS = 0,		
    XYFTRACKEVALCMDINTERFACE_RESP_CHECKSUM_ERROR = 1,
    XYFTRACKEVALCMDINTERFACE_RESP_INVALID_OPERAND = 2,    

} XYFTrackEvalCmdInterfaceResponse;

extern CmdInterface_Info_t XYFTrackEvalCmdInterface; /**< Information describing the system command interface */

/**
 * @fn bool XYFTrackEvalCmdInterface_ProcessCommand( CmdInterface_Info_t* pCmdInterface );
 *
 * @brief XYFTrackEval command interface process command
 *
 * @param [in,out] pCmdInterface If non-null, the command interface.
 *
 * @return True if it succeeds, false if it fails.
 */
bool XYFTrackEvalCmdInterface_ProcessCommand( CmdInterface_Info_t* pCmdInterface );

/**
 * @fn void XYFTrackEvalCmdInterface_SendByteBuffer( uint8_t* pBuffer, uint32_t numBytes );
 *
 * @brief A project-defined function used by the XYFTrackEvalCmd interface to send response data.
 *
 * @param [   out] pBuffer A buffer of data to be sent out the interface
 * @param          numBytes The number of valid bytes in pBuffer to send
 */
void XYFTrackEvalCmdInterface_SendByteBuffer( uint8_t* pBuffer, uint32_t numBytes );

#endif // CMDINTERFACE_XYF_TRACK_EVAL

#endif // __XYFTRACKEVALCMDINTERFACE_H__


#ifdef __cplusplus
}
#endif
