#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    CmdInterface.h
 * @brief   This file contains the implementation of the command interface
 *
 * @date    2017-10-27
 * @copyright (C) 2017 by Cirque Corporation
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

#ifndef __CMDINTERFACE_H__
/** @cond GUARD_MACRO */
#define __CMDINTERFACE_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

#include "CmdInterfaceHeaderFooters.h"

/**
 * @def CMDINTERFACE_CMDRESP_HEADER_SIZE
 *
 * @brief A macro that defines cmdinterface cmdresp header size
 */
#define CMDINTERFACE_CMDRESP_HEADER_SIZE  (1 + 1 + 2)	/**< ID, cmd/resp, num bytes */

/**
 * @def CMDINTERFACE_DATA_BUFFER_SIZE
 *
 * @brief A macro that defines cmdinterface data buffer size
 */
#ifndef CMDINTERFACE_DATA_BUFFER_SIZE
#define CMDINTERFACE_DATA_BUFFER_SIZE    (260)
#endif

/** Command Interface states */
typedef enum CmdInterface_States
{
    CMDINTERFACESTATE_AQUIRING_HEADER = 0,  /**< An enum constant representing the cmdinterfacestate aquiring header option */
    CMDINTERFACESTATE_AQUIRING_ELEMENTS,	/**< An enum constant representing the cmdinterfacestate aquiring elements option */
    CMDINTERFACESTATE_AQUIRING_CHECKSUM,	/**< An enum constant representing the cmdinterfacestate aquiring checksum option */
    CMDINTERFACESTATE_AQUIRING_FOOTER,		/**< An enum constant representing the cmdinterfacestate aquiring footer option */
    CMDINTERFACESTATE_AWAITING_PROCESSING,  /**< An enum constant representing the cmdinterfacestate awaiting processing option */

} CmdInterface_States;

#pragma pack(1)

/**
 * CmdInterface_CmdRespStruct_t
 *
 * @brief A command interface command resp structure t.
 */
typedef struct CmdInterface_CmdRespStruct_t
{
    uint8_t TransactionID;								/**< Identifier for the transaction */
    uint8_t CmdResp;									/**< The command resp */
    uint16_t NumBytes;									/**< Number of bytes */
    uint8_t DataBuffer[CMDINTERFACE_DATA_BUFFER_SIZE];  /**< The data buffer[ cmdinterface data buffer size] */
    
} CmdInterface_CmdRespStruct_t;
#pragma pack()

/**
 * CmdInterface_CmdRespStruct_tUnion
 *
 * @brief A command interface command resp structure t union.
 */
typedef union CmdInterface_CmdRespStruct_tUnion 
{
    CmdInterface_CmdRespStruct_t CmdRespStruct;							/**< The command resp structure */
    uint8_t CmdRespStructBytes[sizeof(CmdInterface_CmdRespStruct_t)];   /**< The command resp structure bytes[sizeof( command interface command resp structure t)] */

} CmdInterface_CmdRespStructUnion;

/**
 * CmdInterface_Info_t
 *
 * @brief A command interface information t.
 */
typedef struct CmdInterface_Info_t
{
    uint8_t HeaderID[4];							/**< The header id[ 4] */
    uint8_t FooterID[4];							/**< The footer id[ 4] */

    CmdInterface_States CmdInterfaceState;			/**< State of the command interface */
    uint32_t ByteIndex;								/**< Zero-based index of the byte */

    uint16_t CmdBufferIndex;						/**< Zero-based index of the command buffer */
    uint16_t Checksum;								/**< The checksum */
    bool CommandPending;							/**< True to command pending */

    CmdInterface_CmdRespStructUnion* pCmdBuffer;	/**< Buffer for command data */
    CmdInterface_CmdRespStructUnion* pRespBuffer;   /**< Buffer for resp data */

} CmdInterface_Info_t;

/** Send a byte buffer
 *  @param pBuffer A pointer to the byte buffer
 *  @param numBytes Number of bytes to send
 */
typedef void( *CmdInterface_SendByteBuffer_t )( uint8_t* pBuffer, uint32_t numBytes );

/**
 * @fn void CmdInterface_StreamPort( CmdInterface_Info_t* pCmdInterfaceInfo, uint8_t StreamByteIn );
 *
 * @brief Command interface stream port
 *
 * @param [in,out] pCmdInterfaceInfo If non-null, information describing the command interface.
 * @param 		   StreamByteIn		 The stream byte in.
 */
void CmdInterface_StreamPort( CmdInterface_Info_t* pCmdInterfaceInfo, uint8_t StreamByteIn );

/**
 * @fn bool CmdInterface_IsCommandPending( CmdInterface_Info_t* pCmdInterfaceInfo );
 *
 * @brief Command interface is command pending
 *
 * @param [in,out] pCmdInterfaceInfo If non-null, information describing the command interface.
 *
 * @return True if it succeeds, false if it fails.
 */
bool CmdInterface_IsCommandPending( CmdInterface_Info_t* pCmdInterfaceInfo );

/**
 * @fn bool CmdInterface_IsBufferOverrun( CmdInterface_Info_t* pCmdInterfaceInfo );
 *
 * @brief Command interface is buffer overrun
 *
 * @param [in,out] pCmdInterfaceInfo If non-null, information describing the command interface.
 *
 * @return True if it succeeds, false if it fails.
 */
bool CmdInterface_IsBufferOverrun( CmdInterface_Info_t* pCmdInterfaceInfo );

/**
 * @fn bool CmdInterface_IsCmdChecksumValid( CmdInterface_Info_t* pCmdInterfaceInfo );
 *
 * @brief Command interface is command checksum valid
 *
 * @param [in,out] pCmdInterfaceInfo If non-null, information describing the command interface.
 *
 * @return True if it succeeds, false if it fails.
 */
bool CmdInterface_IsCmdChecksumValid( CmdInterface_Info_t* pCmdInterfaceInfo );

/**
 * @fn void CmdInterface_SendResponse( CmdInterface_Info_t* pCmdInterfaceInfo, CmdInterface_SendByteBuffer_t SendByteBuffer );
 *
 * @brief Command interface send response
 *
 * @param [in,out] pCmdInterfaceInfo If non-null, information describing the command interface.
 * @param [in,out] SendByteBuffer Function pointer to routine used to send out response data.
 */
void CmdInterface_SendResponse( CmdInterface_Info_t* pCmdInterfaceInfo, CmdInterface_SendByteBuffer_t SendByteBuffer );

/**
 * @fn void CmdInterface_ResetState( CmdInterface_Info_t* pCmdInterfaceInfo );
 *
 * @brief Command interface reset state
 *
 * @param [in,out] pCmdInterfaceInfo If non-null, information describing the command interface.
 */
void CmdInterface_ResetState( CmdInterface_Info_t* pCmdInterfaceInfo );

#endif // __CMDINTERFACE_H__


#ifdef __cplusplus
}
#endif
