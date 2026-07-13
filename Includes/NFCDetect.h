#ifdef __cplusplus
extern "C" {
#endif

/**
******************************************************************************
* @file    NFCDetect.h
* @brief   This file contains the NFC detect declarations
*
* @date    2017-12-12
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

#ifndef __NFCDETECT_H__
#define __NFCDETECT_H__

#include <stdbool.h>

/**
 * @typedef struct NFCDetectData
 *
 * @brief Defines the structure representing the NFC Detect Data.
 */
typedef struct NFCDetectData NFCDetectData;

/**
 * @fn void NFCDetect_Init(NFCDetectData* pNFCDetectData);
 *
 * @brief Nfc detect initialize
 *
 * @param [in,out] pNFCDetectData If non-null, information describing the nfc detect.
 */
void NFCDetect_Init(NFCDetectData* pNFCDetectData);

/**
 * @fn void NFCDetect_EnableDetection(NFCDetectData* pNFCDetectData);
 *
 * @brief Nfc detect enable detection
 *
 * @param [in,out] pNFCDetectData If non-null, information describing the nfc detect.
 */
void NFCDetect_EnableDetection(NFCDetectData* pNFCDetectData);

/**
 * @fn void NFCDetect_DisableDetection(NFCDetectData* pNFCDetectData);
 *
 * @brief Nfc detect disable detection
 *
 * @param [in,out] pNFCDetectData If non-null, information describing the nfc detect.
 */
void NFCDetect_DisableDetection(NFCDetectData* pNFCDetectData);

/**
 * @fn bool NFCDetect_WasEventDetected(NFCDetectData* pNFCDetectData);
 *
 * @brief Determines if we can nfc detect was event detected
 *
 * @param [in,out] pNFCDetectData If non-null, information describing the nfc detect.
 *
 * @return True if it succeeds, false if it fails.
 */
bool NFCDetect_WasEventDetected(NFCDetectData* pNFCDetectData);

/**
 * @fn bool NFCDetect_WasEventDetectedPreviously(NFCDetectData* pNFCDetectData);
 *
 * @brief Determines if an NFC event was detected before the last call to NFCDetect_DisableDetection
 *
 * @param [in,out] pNFCDetectData If non-null, information describing the nfc detect.
 *
 * @return True if it succeeds, false if it fails.
 */
bool NFCDetect_WasEventDetectedPreviously(NFCDetectData* pNFCDetectData);

#endif // __NFCDETECT_H__

#ifdef __cplusplus
}
#endif
