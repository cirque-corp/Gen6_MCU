/**
******************************************************************************
* @file    MemoryAccess.h
* @brief   This file contains the memory access declarations
*
* @date    2017-12-18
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

#include <stdint.h>
#include <stdbool.h>

/** Platform-provided address value of first RAM location. */
extern const uint32_t RawMemoryRamOffset;
/** Platform-provided address value of first Flash memory location. */
extern const uint32_t RawMemoryFlashOffset;
/** Platform-provided address value of first SFR memory location. */
extern const uint32_t RawMemorySFROffset;
/** Platform-provided address value of first SFR2 memory location. */
extern const uint32_t RawMemorySFR2Offset;

/**
 * @fn bool ReadRawMemory(uint32_t address, uint32_t length, uint8_t *data);
 *
 * @brief Reads raw memory
 *
 * @param 		   address The address.
 * @param 		   length  The length.
 * @param [in,out] data    If non-null, the data.
 *
 * @return True if it succeeds, false if it fails.
 */
bool ReadRawMemory(uint32_t address, uint32_t length, uint8_t *data);

/**
 * @fn bool WriteRawMemory(uint32_t address, uint32_t length, const uint8_t *data);
 *
 * @brief Writes a raw memory
 *
 * @param address The address.
 * @param length  The length.
 * @param data    The data.
 *
 * @return True if it succeeds, false if it fails.
 */
bool WriteRawMemory(uint32_t address, uint32_t length, const uint8_t *data);
