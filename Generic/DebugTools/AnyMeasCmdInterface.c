/**
 ******************************************************************************
 * @file    AnyMeasCmdInterface.c
 * @brief   This file contains the implementation of the AnyMeas Cmd
 * 		    interface
 *
 * @date    2018-11-14
 * @copyright (C) 2017 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "AnyMeas.h"
#include "CirqueAPI.h"
#include "CRQ_DebugOutApi.h"
#include "Utils.h"
#include "PersistentStorage_AnyMeas.h"
#include "CRQ_PersistentStorageApi.h"
#include "AnyMeasCmdInterface.h"    

extern const AnyMeasCmdInterfaceFuncs_t AnyMeasCmdInterfaceFuncs;

bool AnyMeasCmdInterface_ProcessCommand( AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface )
{
    if( !CmdInterface_IsCommandPending( pCmdInterface ) )
    {
        return( false );
    }
    
    if( !CmdInterface_IsCmdChecksumValid( pCmdInterface ) )
    {
		AnyMeasCmdInterface_GenSimpleResponse(pCmdInterface, ANYMEAS_RESP_CHECKSUM_ERROR);
    }
    else
    {
        switch( pCmdInterface->pCmdBuffer->CmdRespStruct.CmdResp )
        {
			case ANYMEAS_CMD_READ_ARRAY:
			{
				AnyMeasCmdInterfaceFuncs.ReadAnyMeasArrayFunc(pAnyMeasInterfaceInfo, pCmdInterface);
				break;
			}

			case ANYMEAS_CMD_WRITE_ARRAY:
			{
				AnyMeasCmdInterfaceFuncs.WriteAnyMeasArrayFunc(pAnyMeasInterfaceInfo, pCmdInterface);
				break;
			}

			case ANYMEAS_CMD_READ_INTERFACE_INFO:
			{
				AnyMeasCmdInterfaceFuncs.ReadInterfaceInfoFunc(pAnyMeasInterfaceInfo, pCmdInterface);
				break;
			}

			case ANYMEAS_CMD_WRITE_INTERFACE_INFO:
			{
				AnyMeasCmdInterfaceFuncs.WriteInterfaceInfoFunc(pAnyMeasInterfaceInfo, pCmdInterface);
				break;
			}

            case ANYMEAS_CMD_START_ANYMEAS:
            {
				AnyMeasCmdInterfaceFuncs.StartAnyMeasFunc(pAnyMeasInterfaceInfo, pCmdInterface);
                break;
            }

			case ANYMEAS_CMD_STOP_ANYMEAS:
			{
				AnyMeasCmdInterfaceFuncs.StopAnyMeasFunc(pAnyMeasInterfaceInfo, pCmdInterface);
				break;
			}
            
            case ANYMEAS_CMD_SAVE_ANYMEAS_STATE:
			{
				AnyMeasCmdInterfaceFuncs.PersistAnyMeasFunc(pAnyMeasInterfaceInfo, pCmdInterface);
				break;
			}

			case ANYMEAS_CMD_RESTORE_ANYMEAS_STATE:
			{
				AnyMeasCmdInterfaceFuncs.RestoreAnyMeasFunc(pAnyMeasInterfaceInfo, pCmdInterface);
				break;
			}

             default:
            {
                AnyMeasCmdInterface_GenSimpleResponse(pCmdInterface, ANYMEAS_RESP_INVALID_OPERAND);
                break;
            }
        }
    }

    CmdInterface_SendResponse( pCmdInterface, AnyMeasCmdInterface_SendByteBuffer );
	CmdInterface_ResetState(pCmdInterface);
    return(true); 
}

void AnyMeasCmdInterface_GenSimpleResponse(CmdInterface_Info_t* pCmdInterface, uint8_t Response)
{
	pCmdInterface->pRespBuffer->CmdRespStruct.TransactionID = pCmdInterface->pCmdBuffer->CmdRespStruct.TransactionID;
	pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = Response;
	pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
}
