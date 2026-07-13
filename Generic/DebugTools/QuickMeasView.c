/**
 ******************************************************************************
 * @file    QuickMeasView.c
 * @brief   This file contains the implementation of the QuickMeasView
 * 		    interface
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

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "PositionInfo.h"
#include "Utils.h"
#include "Config_QuickMeasView.h"
#include "QuickMeasView.h"
#include "CirqueApi.h"
#include "CRQ_DebugOutApi.h"
#include "PlatformFunctions.h"

bool QuickMeasView_BuildMeasPacket( uint16_t PacketID, 
									uint16_t NumXElements, uint16_t NumYElements, 
									int16_t* pMeasData, uint8_t* pOutBuffer, uint32_t OutBufferLength)
{
	// number of bytes to send is (NumXElements * NumYElements * 2) so don't allow uint32_t overflow
	if( (uint32_t)(NumXElements * NumYElements) > 0x7FFFFFFFul ) 
		return(false);
	
	// bail if the OutBuffer isn't big enough
	if( OutBufferLength < 
			sizeof(QuickMeasViewHeaderUnion_t) + 					// header 
			(NumXElements * NumYElements * sizeof(uint16_t)) + 		// elements
			sizeof(uint32_t))										// footer
	{
		return(false);
	}
	
	QuickMeasViewHeaderUnion_t tempHeaderUnion;
	size_t OutBufferIndex = 0;
	uint32_t i;
	
	tempHeaderUnion.header.quickMeasViewId =  STORE_LITTLE_ENDIAN_32(QUICKMEASVIEW_HEADER_ID);
	tempHeaderUnion.header.packetTypeID =     STORE_LITTLE_ENDIAN_16(PacketID);
	tempHeaderUnion.header.numXAxisElements = STORE_LITTLE_ENDIAN_16(NumXElements);
	tempHeaderUnion.header.numYAxisElements = STORE_LITTLE_ENDIAN_16(NumYElements);

	tempHeaderUnion.header.checksum = STORE_LITTLE_ENDIAN_16(Fletcher16(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.header) - sizeof(tempHeaderUnion.header.checksum)));

	memcpy(pOutBuffer, &tempHeaderUnion, sizeof(QuickMeasViewHeaderUnion_t));
	OutBufferIndex += sizeof(QuickMeasViewHeaderUnion_t);
	
	for(i = 0; i < (uint32_t)(NumXElements * NumYElements); ++i)
	{
		pOutBuffer[OutBufferIndex++] = (uint8_t)(pMeasData[i] & 0xFF);
		pOutBuffer[OutBufferIndex++] = (uint8_t)((pMeasData[i] >> 8) & 0xFF);
	}

// !!This assignment does not work on STM32 if buffer index not on 32bit element boundary!!	
//	*((uint32_t*)&pOutBuffer[OutBufferIndex]) = STORE_LITTLE_ENDIAN_32(QUICKMEASVIEW_FOOTER_ID);
// Just do it manually...
	pOutBuffer[OutBufferIndex++] = QUICKMEASVIEW_FOOTER_ID & 0xFF;
	pOutBuffer[OutBufferIndex++] = (QUICKMEASVIEW_FOOTER_ID >> 8) & 0xFF;
	pOutBuffer[OutBufferIndex++] = (QUICKMEASVIEW_FOOTER_ID >> 16) & 0xFF;
	pOutBuffer[OutBufferIndex++] = (QUICKMEASVIEW_FOOTER_ID >> 24) & 0xFF;
	
	return(true);
}

void QuickMeasView_SendMeasPacket( uint8_t QMVInfoIndex, uint16_t PacketID, uint16_t NumXElements, uint16_t NumYElements, const int16_t* pMeasData )
{
    QuickMeasViewHeaderUnion_t tempHeaderUnion;

    // number of bytes to send is (NumXElements * NumYElements * 2) so don't allow uint32_t overflow
    if( (uint32_t)(NumXElements * NumYElements) > 0x7FFFFFFFul ) return;
    
    CRQ_DebugOutApi_t* Cirque_DebugOutApi = (CRQ_DebugOutApi_t*)Cirque_DebugOutApiList[QMV_TRANSPORT(QMVInfoIndex)];
    if( Cirque_DebugOutApi == NULL ) return;
    

    uint32_t intStatus = Platform_DisableInterrupts();

    {
        if(!Cirque_DebugOutApi->CanSend(sizeof(QuickMeasViewHeaderUnion_t) +
                                        (NumXElements * NumYElements * 2u) +
                                        sizeof(uint32_t) + 64u))
        {

            Platform_EnableInterrupts(intStatus);
            return;
        }

        tempHeaderUnion.header.quickMeasViewId =  STORE_LITTLE_ENDIAN_32(QUICKMEASVIEW_HEADER_ID);
        tempHeaderUnion.header.packetTypeID =     STORE_LITTLE_ENDIAN_16(PacketID);
        tempHeaderUnion.header.numXAxisElements = STORE_LITTLE_ENDIAN_16(NumXElements);
        tempHeaderUnion.header.numYAxisElements = STORE_LITTLE_ENDIAN_16(NumYElements);

        tempHeaderUnion.header.checksum = STORE_LITTLE_ENDIAN_16(Fletcher16(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.header) - sizeof(tempHeaderUnion.header.checksum)));

        Cirque_DebugOutApi->SendByteBuffer(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.headerBytes));

    #if (IS_BIG_ENDIAN == 1)
        uint8_t tempBuf[2];
        for( uint32_t i = 0; i < NumXElements * NumYElements; ++i)
        {
            LE_set_u16(tempBuf, (uint16_t)pMeasData[i]);
            Cirque_DebugOutApi->SendByteBuffer(tempBuf, 2);
        }
    #else
        Cirque_DebugOutApi->SendByteBuffer((uint8_t*)pMeasData, NumXElements * NumYElements * 2u);
    #endif

        Cirque_DebugOutApi->SendLong(QUICKMEASVIEW_FOOTER_ID);
    }

    Platform_EnableInterrupts(intStatus);
}

void QuickMeasView_RLECallback_SendElement(RLEElement element, void *context)
{
	CRQ_DebugOutApi_t* Cirque_DebugOutApi = (CRQ_DebugOutApi_t*)context;
	Cirque_DebugOutApi->SendByteBuffer((uint8_t*)&element, sizeof(RLEElement));
}

void QuickMeasView_SendRLEMeasPacket( uint8_t QMVInfoIndex, uint16_t PacketID, uint8_t NumXElements, uint8_t NumYElements,
		const int16_t* pMeasData, int16_t posThreshold, int16_t negThreshold )
{
    QuickMeasViewRLEHeaderUnion_t tempHeaderUnion;
    tempHeaderUnion.header.quickMeasViewId =  QUICKMEASVIEWRLE_HEADER_ID;
	tempHeaderUnion.header.packetTypeID =     PacketID;
	tempHeaderUnion.header.numXAxisElements = NumXElements;
	tempHeaderUnion.header.numYAxisElements = NumYElements;

	uint16_t numRLEElements = CalculateRLESize(pMeasData, NumXElements * NumYElements, posThreshold, negThreshold);
	tempHeaderUnion.header.numRLEElements = numRLEElements;

    CRQ_DebugOutApi_t* Cirque_DebugOutApi = (CRQ_DebugOutApi_t*)Cirque_DebugOutApiList[QMV_TRANSPORT(QMVInfoIndex)];
    if( Cirque_DebugOutApi == NULL ) return;

    if(!Cirque_DebugOutApi->CanSend(sizeof(QuickMeasViewRLEHeaderUnion_t) +
    		(numRLEElements * sizeof(RLEElement)) +
    		sizeof(uint32_t) + 64u))
	{
    	return;
	}

    tempHeaderUnion.header.checksum = Fletcher16(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.header) - sizeof(tempHeaderUnion.header.checksum));

    Cirque_DebugOutApi->SendByteBuffer(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.headerBytes));

    CompressRLEWithCallback(pMeasData, NumXElements * NumYElements, QuickMeasView_RLECallback_SendElement, Cirque_DebugOutApi, posThreshold, negThreshold);

    Cirque_DebugOutApi->SendLong(QUICKMEASVIEWRLE_FOOTER_ID);
}

void QuickMeasView_SendContactPacket( uint8_t QMVInfoIndex, uint16_t PacketID, uint8_t NumContacts, Position_t* pPositionDataArray )
{
    QuickMeasViewHeaderUnion_t tempHeaderUnion;
    uint32_t temp;
    
	CRQ_DebugOutApi_t* Cirque_DebugOutApi = (CRQ_DebugOutApi_t*)Cirque_DebugOutApiList[QMV_TRANSPORT(QMVInfoIndex)];
    if( Cirque_DebugOutApi == NULL ) return;

    tempHeaderUnion.header.quickMeasViewId =  STORE_LITTLE_ENDIAN_32(QUICKMEASVIEW_HEADER_ID);
    tempHeaderUnion.header.packetTypeID =     STORE_LITTLE_ENDIAN_16(PacketID);
    tempHeaderUnion.header.numXAxisElements = STORE_LITTLE_ENDIAN_16(4);
    tempHeaderUnion.header.numYAxisElements = STORE_LITTLE_ENDIAN_16(NumContacts);
    tempHeaderUnion.header.checksum = STORE_LITTLE_ENDIAN_16(Fletcher16(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.header) - sizeof(tempHeaderUnion.header.checksum)));
    
    uint32_t intStatus = Platform_DisableInterrupts();
    {
        Cirque_DebugOutApi->SendByteBuffer(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.headerBytes));
        
        for( temp = 0; temp < NumContacts; temp++ )
        {
            Cirque_DebugOutApi->SendShort( (uint16_t)temp );

            if( pPositionDataArray[temp].bValid )
            {
                Cirque_DebugOutApi->SendShort( pPositionDataArray[temp].X );
                Cirque_DebugOutApi->SendShort( pPositionDataArray[temp].Y );
                Cirque_DebugOutApi->SendShort( pPositionDataArray[temp].Zx );
            }
            else
            {
                Cirque_DebugOutApi->SendShort( 0 );
                Cirque_DebugOutApi->SendShort( 0 );
                Cirque_DebugOutApi->SendShort( 0 );
            }
        }

        Cirque_DebugOutApi->SendLong(QUICKMEASVIEW_FOOTER_ID);
    }
    Platform_EnableInterrupts(intStatus);
}

void QuickMeasView_SendTextPacket( uint8_t QMVInfoIndex, char* pTextString )
{
    QuickMeasViewHeaderUnion_t tempHeaderUnion;
    
	CRQ_DebugOutApi_t* Cirque_DebugOutApi = (CRQ_DebugOutApi_t*)Cirque_DebugOutApiList[QMV_TRANSPORT(QMVInfoIndex)];
    if( Cirque_DebugOutApi == NULL ) return;

    uint32_t StrLen = strlen((const char*)pTextString);
    uint32_t SendLen = StrLen;
    if( (SendLen & 0x01) == 0x01 ) SendLen++;

    tempHeaderUnion.header.quickMeasViewId =  STORE_LITTLE_ENDIAN_32(QUICKMEASVIEW_HEADER_ID);
    tempHeaderUnion.header.packetTypeID =     STORE_LITTLE_ENDIAN_16(QmvId_Text);
    tempHeaderUnion.header.numXAxisElements = STORE_LITTLE_ENDIAN_16(SendLen / 2);
    tempHeaderUnion.header.numYAxisElements = STORE_LITTLE_ENDIAN_16(1);

    tempHeaderUnion.header.checksum = STORE_LITTLE_ENDIAN_16(Fletcher16(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.header) - sizeof(tempHeaderUnion.header.checksum)));

    uint32_t intStatus = Platform_DisableInterrupts();
    {
        Cirque_DebugOutApi->SendByteBuffer(tempHeaderUnion.headerBytes, sizeof(tempHeaderUnion.headerBytes));
        Cirque_DebugOutApi->SendByteBuffer((uint8_t*)pTextString, StrLen);
        if(StrLen != SendLen) Cirque_DebugOutApi->SendByte(0x00);
        Cirque_DebugOutApi->SendLong(QUICKMEASVIEW_FOOTER_ID);
    }
    Platform_EnableInterrupts(intStatus);
}

void QuickMeasView_SendSignedValueAsTextPacket( uint8_t QMVInfoIndex, int32_t Value, bool bZeroPad )
{
    uint8_t TextBuf[12];

    SignedValueToAsciiString(Value, bZeroPad, TextBuf);

    QuickMeasView_SendTextPacket(QMVInfoIndex, (char*)TextBuf);
}
