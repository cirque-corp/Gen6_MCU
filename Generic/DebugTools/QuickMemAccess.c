/**
 ******************************************************************************
 * @file    QuickMemAccess.c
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

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "CirqueAPI.h"
#include "CRQ_DebugOutApi.h"
#include "Utils.h"
#include "CmdInterface.h"
#include "QuickMemAccess.h"

bool QuickMemAccess_ProcessCommand( CmdInterface_Info_t* pCmdInterface )
{
    if( !CmdInterface_IsCommandPending( pCmdInterface ) )
        return( false );
    
    if( !CmdInterface_IsCmdChecksumValid( pCmdInterface ) )
    {
        // checksum error
        pCmdInterface->pRespBuffer->CmdRespStruct.TransactionID = pCmdInterface->pCmdBuffer->CmdRespStruct.TransactionID;
        pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = QMA_RESP_CHECKSUM_ERROR;
        pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
        
        CmdInterface_SendResponse( pCmdInterface, QuickMemAccess_SendByteBuffer );
    }
    else
    {
        pCmdInterface->pRespBuffer->CmdRespStruct.TransactionID = pCmdInterface->pCmdBuffer->CmdRespStruct.TransactionID;
        pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = QMA_RESP_SUCCESS;
        
        if( pCmdInterface->pCmdBuffer->CmdRespStruct.CmdResp == QMA_CMD_WRITE )
        {
            uint32_t Index = 0;
            
            uint32_t DestAddress = pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[Index++];
            DestAddress |= (uint32_t)pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[Index++] << 8;
            DestAddress |= (uint32_t)pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[Index++] << 16;
            DestAddress |= (uint32_t)pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[Index++] << 24;
            
            uint8_t NumBytes = pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[Index++];
            
            // write inbound data from buffer to memory
            for( uint32_t i = 0; i < NumBytes; i++ )
            {
                *((uint8_t*)DestAddress + i) = pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[Index++];
            }

            // set num response bytes
            pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
        }
        else if ( pCmdInterface->pCmdBuffer->CmdRespStruct.CmdResp == QMA_CMD_READ)
        {
            uint32_t temp = 0;
            
            uint32_t DestAddress = pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[temp++];
            DestAddress |= (uint32_t)pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[temp++] << 8;
            DestAddress |= (uint32_t)pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[temp++] << 16;
            DestAddress |= (uint32_t)pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[temp++] << 24;
            
            uint8_t NumBytes = pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer[temp++];
            
            // write outbound data from memory to buffer
            for( temp = 0; temp < NumBytes; temp++ )
            {
                pCmdInterface->pRespBuffer->CmdRespStruct.DataBuffer[temp] = *((uint8_t*)DestAddress + temp);
            }
            
            // set num response bytes
            pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = NumBytes;
        }
        
        // send response
        CmdInterface_SendResponse( pCmdInterface, QuickMemAccess_SendByteBuffer );
    }

    CmdInterface_ResetState( pCmdInterface ); 
    return(true);
}
