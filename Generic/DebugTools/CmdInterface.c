/**
 ******************************************************************************
 * @file    CmdInterface.c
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

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

//#include "CirqueAPI.h"
#include "CRQ_DebugOutApi.h"
#include "Utils.h"
#include "CmdInterface.h"    


void CmdInterface_StreamPort( CmdInterface_Info_t* pCmdInterfaceInfo, uint8_t StreamByteIn )
{
    switch( pCmdInterfaceInfo->CmdInterfaceState )
    {
        case CMDINTERFACESTATE_AQUIRING_HEADER:
        {
            switch (pCmdInterfaceInfo->ByteIndex)
            {
                case 0: // HeaderID 0
                case 1: // HeaderID 1
                case 2: // HeaderID 2
                case 3: // HeaderID 3
                {
                    if (StreamByteIn != pCmdInterfaceInfo->HeaderID[pCmdInterfaceInfo->ByteIndex])
                    {
                        pCmdInterfaceInfo->ByteIndex = 0;
                        break;
                    }

                    pCmdInterfaceInfo->ByteIndex++;
                    pCmdInterfaceInfo->CmdBufferIndex = 0;
                    break;
                }
                         
                case 4: // TransactionID
                case 5: // Command 
                {
                    pCmdInterfaceInfo->pCmdBuffer->CmdRespStructBytes[pCmdInterfaceInfo->CmdBufferIndex] = StreamByteIn;
                    pCmdInterfaceInfo->CmdBufferIndex++;
                    pCmdInterfaceInfo->ByteIndex++;
                    break;
                }
                
                case 6: // Number Bytes (low)
                {
                	pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.NumBytes = StreamByteIn;
                    pCmdInterfaceInfo->CmdBufferIndex++;
                    pCmdInterfaceInfo->ByteIndex++;
                    break;
                }
                
                case 7: // Number Bytes (high)
                {
                	pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.NumBytes |= (uint16_t)StreamByteIn << 8;
                    pCmdInterfaceInfo->CmdBufferIndex++;

                    if( pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.NumBytes > 0 )
                    {
                        pCmdInterfaceInfo->CmdInterfaceState = CMDINTERFACESTATE_AQUIRING_ELEMENTS;
                        pCmdInterfaceInfo->CmdBufferIndex = 0;
                    }
                    else
                    {
                        pCmdInterfaceInfo->CmdInterfaceState = CMDINTERFACESTATE_AQUIRING_CHECKSUM;
                    }
    
                    pCmdInterfaceInfo->ByteIndex = 0;
                    break;
                }
                
                default:
                {
                    pCmdInterfaceInfo->ByteIndex = 0;
                    break;
                }
            }
            break;
        }
        
        case CMDINTERFACESTATE_AQUIRING_CHECKSUM:
        {
            if( pCmdInterfaceInfo->ByteIndex == 0 )
            {
                pCmdInterfaceInfo->Checksum = StreamByteIn;
                pCmdInterfaceInfo->ByteIndex++;
            }
            else
            {
                pCmdInterfaceInfo->Checksum |= (uint16_t)StreamByteIn << 8;
                pCmdInterfaceInfo->ByteIndex = 0;
                pCmdInterfaceInfo->CmdInterfaceState = CMDINTERFACESTATE_AQUIRING_FOOTER;
            }
            break;
        }
        
        case CMDINTERFACESTATE_AQUIRING_FOOTER:
        {
            switch (pCmdInterfaceInfo->ByteIndex)
            {
                case 0: // FooterID 0
                case 1: // FooterID 1
                case 2: // FooterID 2
                case 3: // FooterID 3
                {
                    if (StreamByteIn != pCmdInterfaceInfo->FooterID[pCmdInterfaceInfo->ByteIndex])
                    {
                        pCmdInterfaceInfo->ByteIndex = 0;
                        pCmdInterfaceInfo->CmdInterfaceState = CMDINTERFACESTATE_AQUIRING_HEADER;
                        break;
                    }

                    if( pCmdInterfaceInfo->ByteIndex == 3 )
                    {
                        // still needs checksum checked but I don't want the checksum done here in ISR.
                        // checksum will be validated in main context cmd processing
                        pCmdInterfaceInfo->CommandPending = true;
                        pCmdInterfaceInfo->CmdInterfaceState = CMDINTERFACESTATE_AWAITING_PROCESSING;
                    }
                    else
                    {
                        pCmdInterfaceInfo->ByteIndex++;
                    }
                    
                    break;
                }
            }
            break;
        }
        
        case CMDINTERFACESTATE_AQUIRING_ELEMENTS:
        {
            // don't allow buffer overrun
            if( pCmdInterfaceInfo->CmdBufferIndex < CMDINTERFACE_DATA_BUFFER_SIZE )
            {
                pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.DataBuffer[pCmdInterfaceInfo->CmdBufferIndex] = StreamByteIn;
            }
            
            pCmdInterfaceInfo->CmdBufferIndex++;
            
            if( pCmdInterfaceInfo->CmdBufferIndex >= pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.NumBytes )
            {
                pCmdInterfaceInfo->CmdInterfaceState = CMDINTERFACESTATE_AQUIRING_CHECKSUM;
                pCmdInterfaceInfo->ByteIndex = 0;
            }
            break;
        }
        
        case CMDINTERFACESTATE_AWAITING_PROCESSING:
        {
            break;
        }       
                
        default:
        {
            pCmdInterfaceInfo->CmdInterfaceState = CMDINTERFACESTATE_AQUIRING_HEADER;
            pCmdInterfaceInfo->ByteIndex = 0;
            break;
        }
    }
}

bool CmdInterface_IsCommandPending( CmdInterface_Info_t* pCmdInterfaceInfo )
{   
    return (bool)( pCmdInterfaceInfo->CmdInterfaceState == CMDINTERFACESTATE_AWAITING_PROCESSING );
}

bool CmdInterface_IsBufferOverrun( CmdInterface_Info_t* pCmdInterfaceInfo )
{
    return(pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.NumBytes > CMDINTERFACE_DATA_BUFFER_SIZE ? true : false);
}

bool CmdInterface_IsCmdChecksumValid( CmdInterface_Info_t* pCmdInterfaceInfo )
{
    // buffer overflow always fails checksum
    if( pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.NumBytes > CMDINTERFACE_DATA_BUFFER_SIZE) 
    {
        return(false);
    }
    else
    {
    	// calc checksum
    	// checksum from host is always based on little endian header data
    	uint8_t LEHeaderInfo[CMDINTERFACE_CMDRESP_HEADER_SIZE] = 
		{
			pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.TransactionID,
			pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.CmdResp,
			(uint8_t)(pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.NumBytes & 0xFF),
			(uint8_t)((pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.NumBytes >> 8) & 0xFF),
		};

    	uint16_t checksum = Fletcher16(LEHeaderInfo, (uint32_t)CMDINTERFACE_CMDRESP_HEADER_SIZE);
		checksum = Fletcher16_Continue(pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.DataBuffer, 
										pCmdInterfaceInfo->pCmdBuffer->CmdRespStruct.NumBytes, 
										checksum);
		
		return (checksum == pCmdInterfaceInfo->Checksum ? true : false);
    }
}
        
void CmdInterface_SendResponse( CmdInterface_Info_t* pCmdInterfaceInfo, CmdInterface_SendByteBuffer_t SendByteBuffer ) //, CmdInterface_CmdRespStructUnion* pRespStruct )
{
    // send response info
    // host expects header info to be little endian
    uint8_t LEHeaderInfo[CMDINTERFACE_CMDRESP_HEADER_SIZE] = 
    {
    	pCmdInterfaceInfo->pRespBuffer->CmdRespStruct.TransactionID,
    	pCmdInterfaceInfo->pRespBuffer->CmdRespStruct.CmdResp,
    	(uint8_t)(pCmdInterfaceInfo->pRespBuffer->CmdRespStruct.NumBytes & 0xFF),
    	(uint8_t)((pCmdInterfaceInfo->pRespBuffer->CmdRespStruct.NumBytes >> 8) & 0xFF),
    };
    
    // calc checksum
	uint16_t checksum = Fletcher16(LEHeaderInfo, (uint32_t)CMDINTERFACE_CMDRESP_HEADER_SIZE);
	checksum = Fletcher16_Continue(pCmdInterfaceInfo->pRespBuffer->CmdRespStruct.DataBuffer, 
									pCmdInterfaceInfo->pRespBuffer->CmdRespStruct.NumBytes, 
									checksum);
	// send headerID
    SendByteBuffer((uint8_t*)pCmdInterfaceInfo->HeaderID, sizeof(pCmdInterfaceInfo->HeaderID));
	// send header info
    SendByteBuffer(LEHeaderInfo, CMDINTERFACE_CMDRESP_HEADER_SIZE);
    
    // send response bytes if applicable
    if( pCmdInterfaceInfo->pRespBuffer->CmdRespStruct.NumBytes > 0 )
    {
        SendByteBuffer(pCmdInterfaceInfo->pRespBuffer->CmdRespStruct.DataBuffer, pCmdInterfaceInfo->pRespBuffer->CmdRespStruct.NumBytes);
    }
    
    // send checksum
    LE_set_u16( ( uint8_t* ) &checksum, checksum );
    SendByteBuffer( ( uint8_t* ) &checksum, sizeof( checksum ));
    // send footer
    SendByteBuffer((uint8_t*)pCmdInterfaceInfo->FooterID, sizeof(pCmdInterfaceInfo->FooterID));
}

void CmdInterface_ResetState( CmdInterface_Info_t* pCmdInterfaceInfo )
{
    // transition to aquiring header
    pCmdInterfaceInfo->ByteIndex = 0;
    pCmdInterfaceInfo->CmdInterfaceState = CMDINTERFACESTATE_AQUIRING_HEADER;
    pCmdInterfaceInfo->CommandPending = false;
}
