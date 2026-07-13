#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    QuickMeasView.h
 * @brief   This file contains the declaration of the QuickMeasView
 * 		   interface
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

#ifndef __QUICK_MEAS_VIEW_H__
/** @cond GUARD_MACRO */
#define __QUICK_MEAS_VIEW_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Utils.h"
#include "PositionInfo.h"
#include "QuickMeasViewDataControl.h"
#include "RLEops.h"

/**
 * @brief @defgroup QuickMeasView Constants
 */
#define QUICKMEASVIEW_HEADER_ID         (0xAA55DB72) /**< Header value for QuickMeasView packet */
#define QUICKMEASVIEW_FOOTER_ID         (0xBB66CA61) /**< Footer value for QuickMeasView packet */

#define QUICKMEASVIEWRLE_HEADER_ID      (0xCC776375) /**< Header value for QuickMeasView RLE packet */
#define QUICKMEASVIEWRLE_FOOTER_ID     	(0xDD885264) /**< Footer value for QuickMeasView RLE packet */

#pragma pack (1)
/** @brief Defines an alias representing the QuickMeasView header. (Stored in little endian format) */
typedef struct QuickMeasViewHeader_s
{
    uint32_t quickMeasViewId;   /**< QuickMeasView Header ID */
    uint16_t packetTypeID;		/**< Identifier for the packet type, use values from QMV_PacketId_t */
    uint16_t numXAxisElements;  /**< Number of x coordinate axis elements */
    uint16_t numYAxisElements;  /**< Number of y coordinate axis elements */
    uint16_t checksum;			/**< The checksum */

} QuickMeasViewHeader_t;

/** @brief Defines an alias representing the QuickMeasView RLE header. (Stored in little endian format) */
typedef struct QuickMeasViewRLEHeader_s
{
    uint32_t quickMeasViewId;   /**< QuickMeasView Header ID */
    uint16_t packetTypeID;		/**< Identifier for the packet type, use values from QMV_PacketId_t */
    uint8_t numXAxisElements;  	/**< Number of x coordinate axis elements */
    uint8_t numYAxisElements;  	/**< Number of y coordinate axis elements */
    uint16_t numRLEElements; 	/**< Number of RLE elements */
    uint16_t checksum;			/**< The checksum */

} QuickMeasViewRLEHeader_t;

/** Defines an alias representing the QuickMeasView header union. */
typedef union QuickMeasViewHeaderUnion_u
{
    QuickMeasViewHeader_t   header;						/**< The header */
    uint8_t headerBytes[sizeof(QuickMeasViewHeader_t)];	/**< The header bytes[sizeof( quick meas view header)] */

} QuickMeasViewHeaderUnion_t;

/** Defines an alias representing the QuickMeasView header union. */
typedef union QuickMeasViewRLEHeaderUnion_u
{
    QuickMeasViewRLEHeader_t   header;						/**< The header */
    uint8_t headerBytes[sizeof(QuickMeasViewRLEHeader_t)];	/**< The header bytes[sizeof( quick meas view header)] */

} QuickMeasViewRLEHeaderUnion_t;
#pragma pack ()

/**
 * @fn bool QuickMeasView_BuildMeasPacket( uint16_t PacketID, uint16_t NumXElements, uint16_t NumYElements, int16_t* pMeasData, uint8_t* pOutBuffer, uint32_t OutBufferLength);
 *
 * @brief Quick meas view build meas packet.
 *
 * @param 		   PacketID		   Identifier for the packet.
 * @param 		   NumXElements    Number of x coordinate elements.
 * @param 		   NumYElements    Number of y coordinate elements.
 * @param [in,out] pMeasData	   If non-null, information describing the meas.
 * @param [in,out] pOutBuffer	   If non-null, buffer for out data.
 * @param 		   OutBufferLength Length of the out buffer.
 *
 * @return True if it succeeds, false if it fails.
 */
bool QuickMeasView_BuildMeasPacket( uint16_t PacketID, 
									uint16_t NumXElements, uint16_t NumYElements, 
									int16_t* pMeasData, uint8_t* pOutBuffer, uint32_t OutBufferLength);

/**
 * @fn void QuickMeasView_SendMeasPacket( uint8_t QMVInfoIndex, uint16_t PacketID, uint16_t NumXElements, uint16_t NumYElements, const int16_t* pMeasData );
 *
 * @brief QuickMeasView send meas packet.
 *
 * @param QMVInfoIndex		 The index of the info in the QMVDataControl array.
 * @param PacketID			 Identifier for the packet channel.
 * @param NumXElements		 Number of x axis elements in the measurement data.
 * @param NumYElements		 Number of y axis elements in the measurement data.
 * @param [in] pMeasData	 Pointer to the measurement data.
 */
void QuickMeasView_SendMeasPacket( uint8_t QMVInfoIndex, uint16_t PacketID, uint16_t NumXElements, uint16_t NumYElements, const int16_t* pMeasData );

/**
 * @fn void QuickMeasView_SendRLEMeasPacket( uint8_t QMVInfoIndex, uint16_t PacketID, uint8_t NumXElements, uint8_t NumYElements,
 *		const int16_t* pMeasData, int16_t posThreshold, int16_t negThreshold )
 *
 * @brief QuickMeasView send meas packet.
 *
 * @param  QMVInfoIndex Zero-based index of the qmv information.
 * @param  PacketID	    Identifier for the packet.
 * @param  NumXElements Number of x coordinate elements.
 * @param  NumYElements Number of y coordinate elements.
 * @param  pMeasData    Information describing the meas.
 * @param  posThreshold The position threshold.
 * @param  negThreshold The negative threshold.
 */
void QuickMeasView_SendRLEMeasPacket( uint8_t QMVInfoIndex, uint16_t PacketID, uint8_t NumXElements, uint8_t NumYElements,
		const int16_t* pMeasData, int16_t posThreshold, int16_t negThreshold );

/**
 * @fn void QuickMeasView_SendContactPacket( uint8_t QMVInfoIndex, uint16_t PacketID, uint8_t NumContacts, Position_t* pPositionDataArray );
 *
 * @brief QuickMeasView send contact packet.
 *
 * @param QMVInfoIndex				  The index of the info in the QMVDataControl array.
 * @param PacketID					  Identifier for the packet.
 * @param NumContacts				  Number of contacts.
 * @param [in,out] pPositionDataArray Pointer to array of position data.
 */
void QuickMeasView_SendContactPacket( uint8_t QMVInfoIndex, uint16_t PacketID, uint8_t NumContacts, Position_t* pPositionDataArray );

/**
 * @fn void QuickMeasView_SendTextPacket( uint8_t QMVInfoIndex, char* pTextString );
 *
 * @brief QuickMeasView send text packet.
 *
 * @param QMVInfoIndex The index of the info in the QMVDataControl array.
 * @param [in,out] pTextString If non-null, the text string.
 */
void QuickMeasView_SendTextPacket( uint8_t QMVInfoIndex, char* pTextString );

/**
 * @fn void QuickMeasView_SendSignedValueAsTextPacket( uint8_t QMVInfoIndex, int32_t Value, bool bZeroPad );
 *
 * @brief QuickMeasView send signed value as text packet.
 *
 * @param QMVInfoIndex The index of the info in the QMVDataControl array.
 * @param Value    The value.
 * @param bZeroPad true to left zero pad the number.
 */
void QuickMeasView_SendSignedValueAsTextPacket( uint8_t QMVInfoIndex, int32_t Value, bool bZeroPad );

#endif // __QUICK_MEAS_VIEW_H__


#ifdef __cplusplus
}
#endif
