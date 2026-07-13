/**
 ******************************************************************************
 * @file    XYFTrackEvalCmdInterface.c
 * @brief   This file contains the implementation of the XYFTrackEval command 
 * 			interface
 *
 * @date    2018-07-05
 * @copyright (C) 2018 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */
#include "XYFTrackEvalCmdInterface.h"

#if (CMDINTERFACE_XYF_TRACK_EVAL == 1)

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "CirqueAPI.h"
#include "CRQ_DebugOutApi.h"
#include "Utils.h"
#include "XYFTrackEval.h"
#include "CmdInterface.h"
#include "Stopwatch.h"

#include "CRQ_TimestampApi.h"

#include "LegacyXYF.h"
// Statically allocated context data for XYF
#if (DIMENSION_IMAGE_Y > 64)
	#error Too many senses!
#elif (DIMENSION_IMAGE_Y > 32)
	#define GRID_INIT_SIZE 64
	#define GRID_TYPE uint64_t
#elif (DIMENSION_IMAGE_Y > 16)
	#define GRID_INIT_SIZE 32
	#define GRID_TYPE uint32_t
#elif (DIMENSION_IMAGE_Y > 8)
	#define GRID_INIT_SIZE 16
	#define GRID_TYPE uint16_t
#elif (DIMENSION_IMAGE_Y > 0)
	#define GRID_INIT_SIZE 8
	#define GRID_TYPE uint8_t
#else
	#error DIMENSION_IMAGE_Y must be greater than zero
#endif
XYFTrackContextStaticAlloc( Eval, GRID_INIT_SIZE, DIMENSION_IMAGE_X, GRID_TYPE );

#define GEN_XYF_INITIALIZE_CONTEXT_NAME_HELPER(x) XYFInitContextData_ ## x
#define GEN_XYF_INITIALIZE_CONTEXT_NAME(xyfData) GEN_XYF_INITIALIZE_CONTEXT_NAME_HELPER(xyfData)

#define GEN_XYF_PROCESS_NAME_HELPER(x) XYFProcess_ ## x
#define GEN_XYF_PROCESS_NAME(xyfData) GEN_XYF_PROCESS_NAME_HELPER(xyfData)

uint8_t StopwatchMemory[STOPWATCH_BYTES_NEEDED_FOR_GIVEN_NUM_OF_STOPWATCHES(XYFTRACKEVAL_NUM_PROCESSED_RESULTS)];
Stopwatch_t *Stopwatch = NULL;


bool XYFTrackEvalCmdInterface_ProcessCommand( CmdInterface_Info_t* pCmdInterface )
{
    if( !CmdInterface_IsCommandPending( pCmdInterface ) )
        return( false );
    
    if( !CmdInterface_IsCmdChecksumValid( pCmdInterface ) )
    {
        // checksum error
        pCmdInterface->pRespBuffer->CmdRespStruct.TransactionID = pCmdInterface->pCmdBuffer->CmdRespStruct.TransactionID;
        pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = XYFTRACKEVALCMDINTERFACE_RESP_CHECKSUM_ERROR;
        pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
        
        CmdInterface_SendResponse( pCmdInterface, XYFTrackEvalCmdInterface_SendByteBuffer );
    }
    else
    {
        pCmdInterface->pRespBuffer->CmdRespStruct.TransactionID = pCmdInterface->pCmdBuffer->CmdRespStruct.TransactionID;
        pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = XYFTRACKEVALCMDINTERFACE_RESP_SUCCESS;
        
		XYFTrackEvalProcessedInfo_t* pProcessedInfo = (XYFTrackEvalProcessedInfo_t*)pCmdInterface->pRespBuffer->CmdRespStruct.DataBuffer;

        switch( pCmdInterface->pCmdBuffer->CmdRespStruct.CmdResp )
        {
			case XYFTRACKEVALCMDINTERFACE_CMD_SEND_SETUP:
			{
				// pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer is already formatted same as XYFTrackEvalSetupInfo_t
				XYFTrackEvalSetupInfo_t* pXYFTrackEvalSetupInfo = (XYFTrackEvalSetupInfo_t*)pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer;

				// Setup Stopwatches
				Stopwatch = Stopwatch_Init(StopwatchMemory, sizeof(StopwatchMemory));
				Stopwatch_SetDefault(Stopwatch);

				// Initialize XYF
				GEN_XYF_INITIALIZE_CONTEXT_NAME( GRID_INIT_SIZE )(
					&XYFTrack_Context(Eval, GRID_INIT_SIZE),
					&XYFTrackGridStructure(Eval, GRID_INIT_SIZE),
					(Config_Plugin_XYFTrack_RO_t*)&GlobalConfig_RO.fingerFinder,
					pXYFTrackEvalSetupInfo->numElementsX,
					pXYFTrackEvalSetupInfo->numElementsY);

				//--------------------------------------------------------------------------------------------------
				// This is example processing
				if ( 1 )
				{
					// success
					pProcessedInfo->ProcessedResults[0] = pXYFTrackEvalSetupInfo->numElementsX;
					pProcessedInfo->ProcessedResults[1] = pXYFTrackEvalSetupInfo->numElementsY;

					pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = XYFTRACKEVALCMDINTERFACE_RESP_SUCCESS;
					pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = sizeof(XYFTrackEvalProcessedInfo_t);
				}
				else
				{
					// failure
					pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = XYFTRACKEVALCMDINTERFACE_RESP_INVALID_OPERAND;
					pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
				}
				//--------------------------------------------------------------------------------------------------
				
				break;
			}
                    
            case XYFTRACKEVALCMDINTERFACE_CMD_SEND_IMAGE:
            {
            	// pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer is already formatted same as XYFTrackEvalImageInfo_t
            	XYFTrackEvalImageInfo_t* pXYFTrackEvalImageInfo = (XYFTrackEvalImageInfo_t*)pCmdInterface->pCmdBuffer->CmdRespStruct.DataBuffer;

            	// Link-up image to context data
            	LegacyXYF_t * xyfData = &XYFTrack_Context(Eval, GRID_INIT_SIZE);
            	xyfData->ImageData = &pXYFTrackEvalImageInfo->imageData[0];

            	Stopwatch_Default_Reset();

            	// Process image
            	Stopwatch_Default_Start(0);
            	GEN_XYF_PROCESS_NAME(GRID_INIT_SIZE)(xyfData);
            	Stopwatch_Default_Stop(0);

				//--------------------------------------------------------------------------------------------------
				// This is example processing
				if ( 1 )
				{
					// success
					for(size_t i = 0; i < sizeof(pProcessedInfo->FTrack)/sizeof(pProcessedInfo->FTrack[0]); ++i)
					{
						pProcessedInfo->FTrack[i] = xyfData->FTrack[i];
						pProcessedInfo->FPalm[i] = xyfData->FPalm[i];
						pProcessedInfo->FIndexX[i] = xyfData->FIndexX[i];
						pProcessedInfo->FIndexY[i] = xyfData->FIndexY[i];
						pProcessedInfo->FX[i] = xyfData->FX[i];
						pProcessedInfo->FY[i] = xyfData->FY[i];
					}

					for(size_t i = 0; i < XYFTRACKEVAL_NUM_PROCESSED_RESULTS; ++i)
					{
						pProcessedInfo->ProcessedResults[i] = Stopwatch_Default_GetElapsedTime(i);
					}

					pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = XYFTRACKEVALCMDINTERFACE_RESP_SUCCESS;
					pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = sizeof(XYFTrackEvalProcessedInfo_t);
				}
				else
				{
					// failure
					pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = XYFTRACKEVALCMDINTERFACE_RESP_INVALID_OPERAND;
					pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
				}
				//--------------------------------------------------------------------------------------------------

                break;
            }
            
            default:
            {
                pCmdInterface->pRespBuffer->CmdRespStruct.CmdResp = XYFTRACKEVALCMDINTERFACE_RESP_INVALID_OPERAND;
				pCmdInterface->pRespBuffer->CmdRespStruct.NumBytes = 0;
                break;
            }
        }
        
        // send response
        CmdInterface_SendResponse( pCmdInterface, XYFTrackEvalCmdInterface_SendByteBuffer );
    }

    CmdInterface_ResetState( pCmdInterface ); 
    return(true);
}

#endif // CMDINTERFACE_XYF_TRACK_EVAL
