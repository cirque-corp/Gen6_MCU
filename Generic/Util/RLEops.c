/**
 *******************************************************************************
 * @file    RLEops.c
 * @brief   This file contains the implementation of the RLE operations
 *
 * @date    2025-01-23
 * @copyright (C) 2025 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 *******************************************************************************
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "RLEops.h"

bool CompressRLE(const int16_t *input, size_t inputSize,
		RLEElement *output, size_t maxOutputSize, size_t *outputSize,
		int16_t posThreshold, int16_t negThreshold)
{
    size_t index = 0;
    size_t i = 0;
    uint16_t count = 0;
    int16_t currentValue;
    int16_t previousValue = input[0];

    // Zero out the initial previousValue if it meets the threshold conditions
    if ((previousValue > 0 && previousValue < posThreshold) || 
        (previousValue < 0 && previousValue > negThreshold))
    {
        previousValue = 0;
    }

    while (i < inputSize)
    {
        currentValue = input[i];

        // Zero out the current value if it meets the threshold conditions
        if ((currentValue > 0 && currentValue < posThreshold) || 
            (currentValue < 0 && currentValue > negThreshold))
        {
            currentValue = 0;
        }

        // Add RLE element on value change
        if (currentValue != previousValue && count > 0)
        {
            if (index >= maxOutputSize)
            {
                *outputSize = index;
                return false;
            }
            output[index].value = previousValue;
            output[index].count = count;
            ++index;
            count = 0;
        }

        previousValue = currentValue;

        while (i < inputSize)
        {
            currentValue = input[i];

            // Zero out the current value if it meets the threshold conditions
            if ((currentValue > 0 && currentValue < posThreshold) || 
                (currentValue < 0 && currentValue > negThreshold))
            {
                currentValue = 0;
            }

            if (currentValue != previousValue)
            {
                break;
            }

            ++count;
            ++i;

            if (count == 255)
            {
                if (index >= maxOutputSize)
                {
                    *outputSize = index;
                    return false;
                }
                output[index].value = currentValue;
                output[index].count = count;
                ++index;
                count = 0;
            }
        }
    }

    // Add the last RLE element if it exists
    if (count > 0 && index < maxOutputSize)
    {
        output[index].value = currentValue;
        output[index].count = count;
        ++index;
    }

    *outputSize = index;
    return true;
}

void CompressRLEWithCallback(const int16_t *input, size_t inputSize,
                             RLECallback callback, void *context, int16_t posThreshold, int16_t negThreshold)
{
    if (callback == NULL)
    {
        return;
    }

    size_t i = 0;
    uint16_t count = 0;
    int16_t currentValue;
    int16_t previousValue = input[0];

    // Zero out the initial previousValue if it meets the threshold conditions
    if ((previousValue > 0 && previousValue < posThreshold) || 
        (previousValue < 0 && previousValue > negThreshold))
    {
        previousValue = 0;
    }

    while (i < inputSize)
    {
        currentValue = input[i];

        // Zero out the current value if it meets the threshold conditions
        if ((currentValue > 0 && currentValue < posThreshold) || 
            (currentValue < 0 && currentValue > negThreshold))
        {
            currentValue = 0;
        }

        // Call callback on value change
        if (currentValue != previousValue && count > 0)
        {
            RLEElement element = {previousValue, count};
            callback(element, context);
            count = 0;
        }

        previousValue = currentValue;

        while (i < inputSize)
        {
            currentValue = input[i];

            // Zero out the current value if it meets the threshold conditions
            if ((currentValue > 0 && currentValue < posThreshold) || 
                (currentValue < 0 && currentValue > negThreshold))
            {
                currentValue = 0;
            }

            if (currentValue != previousValue)
            {
                break;
            }

            ++count;
            ++i;

            if (count == 255)
            {
                RLEElement element = {currentValue, count};
                callback(element, context);
                count = 0;
            }
        }
    }

    // Call callback for the last RLE element if it exists
    if (count > 0)
    {
        RLEElement element = {currentValue, count};
        callback(element, context);
    }
}

size_t CalculateRLESize(const int16_t *input, size_t inputSize, int16_t posThreshold, int16_t negThreshold)
{
    size_t rleSize = 0;
    size_t i = 0;
    uint16_t count = 0;
    int16_t currentValue;
    int16_t previousValue = input[0];

    // Zero out the initial previousValue if it meets the threshold conditions
    if ((previousValue > 0 && previousValue < posThreshold) || 
        (previousValue < 0 && previousValue > negThreshold))
    {
        previousValue = 0;
    }

    while (i < inputSize)
    {
        currentValue = input[i];

        // Zero out the current value if it meets the threshold conditions
        if ((currentValue > 0 && currentValue < posThreshold) || 
            (currentValue < 0 && currentValue > negThreshold))
        {
            currentValue = 0;
        }

        if (currentValue != previousValue && count > 0)
        {
            ++rleSize;
            count = 0;
        }

        previousValue = currentValue;

        while (i < inputSize)
        {
            currentValue = input[i];

            // Zero out the current value if it meets the threshold conditions
            if ((currentValue > 0 && currentValue < posThreshold) || 
                (currentValue < 0 && currentValue > negThreshold))
            {
                currentValue = 0;
            }

            if (currentValue != previousValue)
            {
                break;
            }

            ++count;
            ++i;

            if (count == 255)
            {
                ++rleSize;
                count = 0;
            }
        }
    }

    if (count > 0)
    {
        ++rleSize;
    }

    return rleSize;
}
