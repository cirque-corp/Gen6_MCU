/**
 ******************************************************************************
 * @file    ExtAccessCmdInterface.c
 * @brief   This file contains the implementation of the ExtAccess command 
 * 			interface
 *
 * @date    2018-07-05
 * @copyright (C) 2018 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "CirqueAPI.h"
#include "CRQ_DebugOutApi.h"
#include "Utils.h"
#include "HidHandler_ExtendedAccess.h"
#include "CmdInterface.h"
#include "ExtAccessCmdInterface.h"

uint32_t Address;
uint16_t Length;

bool ExtAccessCmdInterface_ProcessCommand( CmdInterface_Info_t* pCmdInterface )
{
    if( !CmdInterface_IsCommandPending( pCmdInterface ) )
        return( false );
    
    if( !CmdInterface_IsCmdChecksumValid( pCmdInterface ) )
    {
        // checksum error
        pCmdInterface->pRespBuffer->CmdRespStruct.TransactionID = pCmdInterface->pCmdBuffer->CmdRespStruct.TransactionID;
        pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = EXTACCESSCMDINTERFACE_RESP_CHECKSUM_ERROR;
        pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
        
        CmdInterface_SendResponse( pCmdInterface, ExtAccessCmdInterface_SendByteBuffer );
    }
    else
    {
        pCmdInterface->pRespBuffer->CmdRespStruct.TransactionID = pCmdInterface->pCmdBuffer->CmdRespStruct.TransactionID;
        pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = EXTACCESSCMDINTERFACE_RESP_SUCCESS;
        
        switch( pCmdInterface->pCmdBuffer->CmdRespStruct.CmdResp )
        {
			case EXTACCESSCMDINTERFACE_CMD_READ:
			{
				// pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer is already formatted same as ExtAccessHeader_t
				ExtAccessHeader_t* pExtAccessHeaderIn = (ExtAccessHeader_t*)pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer;
				ExtAccessHeader_t extAccessHeaderOut;

				//// ensure little endian
				LE_set_u32( (uint8_t*)&extAccessHeaderOut.address, pExtAccessHeaderIn->address );
				LE_set_u16( (uint8_t*)&extAccessHeaderOut.length, pExtAccessHeaderIn->length );
				
				CRQ_HidData_t responses = {
					.validCount = 1,
					.lengths = { extAccessHeaderOut.length },
					.data = { pCmdInterface->pRespBuffer->CmdRespStruct.DataBuffer },
				};

				if ( osOK == ExtendedAccess_ProcessGetRequest( NULL, pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer, 
																sizeof( ExtAccessHeader_t ), &responses ) )
				{
					// success
					pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = EXTACCESSCMDINTERFACE_RESP_SUCCESS;
					pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = extAccessHeaderOut.length;
				}
				else
				{
					// failure
					pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = EXTACCESSCMDINTERFACE_RESP_INVALID_OPERAND;
					pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
				}
				
				break;
			}
                    
            case EXTACCESSCMDINTERFACE_CMD_WRITE:
            {

            	// pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer is already formatted same as ExtAccessHeader_t
				if( osOK == ExtendedAccess_ProcessSetRequest( NULL, pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer, 
														pCmdInterface->pCmdBuffer->CmdRespStruct.NumBytes ) )
				{
					// success	
					pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = EXTACCESSCMDINTERFACE_RESP_SUCCESS;
					pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
				}
				else
				{
					// failure
					pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = EXTACCESSCMDINTERFACE_RESP_INVALID_OPERAND;
					pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
				}
                break;
            }
            
            default:
            {
                pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = EXTACCESSCMDINTERFACE_RESP_INVALID_OPERAND;
				pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
                break;
            }
        }
        
        // send response
        CmdInterface_SendResponse( pCmdInterface, ExtAccessCmdInterface_SendByteBuffer );
    }

    CmdInterface_ResetState( pCmdInterface ); 
    return(true);
}
