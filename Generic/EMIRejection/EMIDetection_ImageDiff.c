#include <stddef.h>
#include "EMIDetection_ImageDiff.h"
#include "Utils.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

/********** Helper functions ***************/

//TODO Should this use the true drive count or the Hadamard measurement count?
#if (HADAMARD_MEAS_COUNT > DIMENSION_IMAGE_X)
#define X_COUNT (HADAMARD_MEAS_COUNT)
#else
#define X_COUNT (DIMENSION_IMAGE_X)
#endif

#define SENSE_COUNT_ROUNDED_UP_TO_EVEN (DIMENSION_MEAS_SENSE + DIMENSION_MEAS_SENSE % 2)

bool EMIDetection_ImageDiff_Process(
    const Config_EMIDet_ImgDiff_RO_t *configRO,
    const int16_t *compImage,
    const int16_t *currentImage,
    int8_t *affectedList)
{
    return EMIDetection_ImageDiff_Process_Ex(
        configRO,
        compImage,
        currentImage,
        affectedList,
        INT32_MAX); // Legacy behavior was to assume the affectedList was always large enough
}

bool EMIDetection_ImageDiff_Process_Ex(
    const Config_EMIDet_ImgDiff_RO_t *configRO,
    const int16_t *compImage,
    const int16_t *currentImage,
    int8_t *affectedList,
    const int32_t affectedLength)
{
    Config_EMIDet_ImgDiff_RW_t *configRW = ( Config_EMIDet_ImgDiff_RW_t* ) configRO->configDataHeader.rwData;
    int32_t affectedIndex = 0;
    uint64_t affectedMask = 0;
    uint32_t maxColumnSearch = (configRW->AbnormalColumnMax != 0) ? configRW->AbnormalColumnMax : configRO->PatternCount;
    uint32_t abnormalColumnCount = 0;

    for ( uint8_t pattern = 0; pattern < configRO->PatternCount; ++pattern )
    {
        size_t abnormalCellCount = 0;
    	size_t index;
#if ALL_ONES_SPLIT_PATTERN_COUNT > 1
    	if (pattern < X_COUNT)
    	{
    		index = pattern;
    	}
    	else
    	{
    		index = X_COUNT * SENSE_COUNT_ROUNDED_UP_TO_EVEN + (pattern - X_COUNT) * SENSE_COUNT_ROUNDED_UP_TO_EVEN;
    	}
#else
        index = pattern;
#endif

        for ( uint8_t adc = 0; adc < configRO->ADCCount; ++adc )
        {
            int32_t diff = currentImage[index];

            if ( compImage != NULL )
            {
                diff -= compImage[index];
            }

            if ( ( diff >= configRW->MaxLimit ) || ( diff <= configRW->MinLimit ) )
            {
                ++abnormalCellCount;
            }

            if ( abnormalCellCount >= configRW->AbnormalCellMin )
            {
                affectedMask |= ( 1ull << pattern );
                ++abnormalColumnCount;
                break;
            }

            // Increment index
#if ALL_ONES_SPLIT_PATTERN_COUNT > 1
			if (pattern < X_COUNT)
			{
				index += X_COUNT;
			}
			else
			{
				index += 1;
			}
#else
			index += configRO->PatternCount;
#endif
        }

        // Stop searching if max has been reached
        if(abnormalColumnCount > maxColumnSearch) break;
    }

    if ( affectedMask != 0
    		&&
			(
				(configRW->AbnormalColumnMax == 0)
				||
				(configRW->AbnormalColumnMax >= abnormalColumnCount)
			)
		)
    {
		if ( configRW->FlagNeighbors )
		{
			affectedMask |= ( affectedMask >> 1 ) | ( affectedMask << 1 );
		}

        for ( uint8_t pattern = 0; (pattern < configRO->PatternCount) && (affectedIndex < (affectedLength - 1)); ++pattern )
        {
            if ( ( 1ull << pattern ) & affectedMask )
            {
                affectedList[affectedIndex++] = (int8_t)pattern;
            }
        }
        if (affectedIndex < affectedLength)
        {
            affectedList[affectedIndex] = -1;
        }
        return true;
    }
    else
    {
        return false;
    }
}

/********** Helper functions ***************/

