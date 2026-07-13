#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    RLEops.h
 * @brief   This file contains the declaration of the RLE operations
 *
 * @date    2025-01-23
 * @copyright (C) 2025 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#ifndef __RELOPS_H__
#define __RELOPS_H__

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

/**
 * @brief   A Run-Length Encoded (RLE) element structure
 */
#pragma pack(1)
typedef struct {
    int16_t value; /**< The value being encoded */
    uint8_t count; /**< The number of times the value is repeated */
} RLEElement;
#pragma pack()

/**
 * @brief   Callback function prototype for RLE elements
 *
 * @param   element The RLE element.
 * @param   context The context to pass to the callback function.
 */
typedef void (*RLECallback)(RLEElement element, void *context);

/**
 * Compress RLE
 *
 * @param 		   input		 The input.
 * @param 		   inputSize	 Size of the input.
 * @param [in,out] output		 If non-null, the output.
 * @param 		   maxOutputSize The maximum size of the output.
 * @param [out]	   outputSize    If non-null, size of the output.
 * @param 		   posThreshold  The positive threshold. Positive input values < posThreshold are forced to 0.
 * @param 		   negThreshold  The negative threshold. Negative input values > negThreshold are forced to 0.
 *
 * @returns True if it succeeds, false if it fails.
 */
bool CompressRLE(const int16_t *input, size_t inputSize,
		RLEElement *output, size_t maxOutputSize, size_t *outputSize,
		int16_t posThreshold, int16_t negThreshold);

/**
 * Calculate the number of RLE elements required for compression
 *
 * @param   input       The input array.
 * @param   inputSize   The size of the input array.
 * @param   posThreshold The positive threshold. Positive input values < posThreshold are forced to 0.
 * @param   negThreshold The negative threshold. Negative input values > negThreshold are forced to 0.
 *
 * @returns The number of RLE elements required.
 */
size_t CalculateRLESize(const int16_t *input, size_t inputSize, int16_t posThreshold, int16_t negThreshold);

/**
 * Compress RLE with callback
 *
 * @param   input       The input array.
 * @param   inputSize   The size of the input array.
 * @param   callback    The callback function to call for each RLE element.
 * @param   context     The context to pass to the callback function.
 * @param   posThreshold The positive threshold. Positive input values < posThreshold are forced to 0.
 * @param   negThreshold The negative threshold. Negative input values > negThreshold are forced to 0.
 */
void CompressRLEWithCallback(const int16_t *input, size_t inputSize,
                             RLECallback callback, void *context, int16_t posThreshold, int16_t negThreshold);

#endif //__RELOPS_H__

#ifdef __cplusplus
}
#endif
