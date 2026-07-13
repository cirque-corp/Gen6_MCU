#include <string.h>
#include "QuickMeasView.h"
#include "NoiseProcessing_Olympus.h"
#include "ProjectConfig.h"

static void AfeResultProcess( const Config_Plugin_NoiseAvoidance_RO_t *configRO, size_t iteration, size_t electrodeIndex, int16_t *results )
{
    Config_Olympus_NoiseAvoidance_NonPersist_t *configNonPersist = ( Config_Olympus_NoiseAvoidance_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
    Noise_EvalData_t *noiseEvalData = &configNonPersist->base.noiseEvalData;
    int32_t temporarySum = 0;
    size_t i;

    // Sum up all ADC results
    for ( i = 0; i < configRO->adcCount; ++i )
    {
        // Add up absolute values
        if(results[i] > 0)
            temporarySum += results[i];
        else
            temporarySum -= results[i];
    }

    size_t sumsIdxOffset = (electrodeIndex * NOISE_MEAS_PER_FREQUENCY);
    size_t sumsResultIdx = sumsIdxOffset + iteration;
    noiseEvalData->sums[sumsResultIdx] = ( temporarySum > UINT16_MAX ) ? UINT16_MAX : ( uint16_t ) temporarySum;

    if ( iteration == ( NOISE_MEAS_PER_FREQUENCY - 1 ) )
    {
        int32_t volatility = 0;
        int32_t noiseLevel = 0;

        // Store results for this ADC config
        for ( i = 0; i < NOISE_MEAS_PER_FREQUENCY; ++i )
        {
        	size_t thisIndex = sumsIdxOffset + i;
        	size_t diffIndex = thisIndex + 1;

        	if( i < NOISE_MEAS_PER_FREQUENCY - 1 )
            {
        		// report full scale if either input full scale, else report difference
        		int32_t diff = (noiseEvalData->sums[thisIndex] == UINT16_MAX ||
        						noiseEvalData->sums[diffIndex] == UINT16_MAX) ?
									UINT16_MAX :
									(int32_t)noiseEvalData->sums[thisIndex] - (int32_t)noiseEvalData->sums[diffIndex];

				if ( diff >= 0 )
				{
					volatility += diff;
				}
				else
				{
					volatility -= diff;
				}
            }

            noiseLevel += noiseEvalData->sums[thisIndex];
        }
        
        //volatility /= configRO->adcCount;
        noiseLevel /= configRO->adcCount;
        
        noiseEvalData->coreData.volatility[electrodeIndex] = ( volatility > UINT16_MAX ) ? UINT16_MAX : ( uint16_t ) volatility;
        noiseEvalData->coreData.noiseLevel[electrodeIndex] = ( noiseLevel > UINT16_MAX ) ? UINT16_MAX : ( uint16_t ) noiseLevel;
    }
}

void NoiseOlympus_Init( const Config_Plugin_NoiseAvoidance_RO_t *configRO, const MeasEngineSet_Olympus_t *noiseMeasSet)
{
    Config_Olympus_NoiseAvoidance_NonPersist_t *configNonPersist = ( Config_Olympus_NoiseAvoidance_NonPersist_t* ) configRO->configDataHeader.nonPersistData;

    memset( configRO->configDataHeader.nonPersistData, 0, configRO->configDataHeader.nonPersistLength );

    // Record measurement set pointer for noise
    configNonPersist->noiseMeasSet = ( MeasEngineSet_Olympus_t * )noiseMeasSet;
}

MeasEngineStatus_t NoiseOlympus_StartMeas( const Config_Plugin_NoiseAvoidance_RO_t *configRO, MeasEngine_Olympus_t *measEngine, Noise_TemporaryData_t *measBuffer )
{
    Config_Plugin_NoiseAvoidance_RW_t *configRW = ( Config_Plugin_NoiseAvoidance_RW_t* ) configRO->configDataHeader.rwData;

    if ( configRW->enabled )
    {
        Config_Olympus_NoiseAvoidance_NonPersist_t *configNonPersist = ( Config_Olympus_NoiseAvoidance_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
        MeasEngineSet_Olympus_t measSet = *configNonPersist->noiseMeasSet;

        measSet.resultBaseAddr = measBuffer->results;

        // Setup state variables
        configNonPersist->base.measBuffer = measBuffer;

        return StartMeasSet_Olympus( measEngine, &measSet );
    }
    else
    {
        return MeasEngineStatus_Inactive;
    }
}

uint8_t NoiseOlympus_Process( const Config_Plugin_NoiseAvoidance_RO_t *configRO )
{
    Config_Olympus_NoiseAvoidance_NonPersist_t *configNonPersist = ( Config_Olympus_NoiseAvoidance_NonPersist_t* ) configRO->configDataHeader.nonPersistData;
    Config_Plugin_NoiseAvoidance_RW_t *configRW = ( Config_Plugin_NoiseAvoidance_RW_t* ) configRO->configDataHeader.rwData;
    uint32_t combinedNoise = UINT32_MAX;
    uint8_t combinedNoise_Index = UINT8_MAX;
    size_t averagingShift = configRW->averagingShift;
    size_t averagingDenominator = 1 << averagingShift;
    size_t newSignalPortion = configRW->averagingNumerator;
    size_t oldSignalPortion = averagingDenominator - newSignalPortion;
    uint32_t weightedNoise[NOISE_MAX_FREQ_COUNT];
    // Olympus 1pX must store results in pairs, so round up if odd
    uint8_t resultSetIncrement = configRO->adcCount + ( configRO->adcCount & 0x1 );
    Noise_EvalDataCore_t *coreData = &configNonPersist->base.noiseEvalData.coreData;

    if ( configRW->enabled == false )
    {
        return coreData->currentNoiseChannel;
    }

    // Process each measurement set
    {
        int16_t *results = &configNonPersist->base.measBuffer->results[0];
        for ( int i = 0; i < configRO->adcConfigCount * NOISE_MEAS_PER_FREQUENCY; ++i )
        {
            AfeResultProcess( configRO, i % NOISE_MEAS_PER_FREQUENCY, i / NOISE_MEAS_PER_FREQUENCY, results );
            results += resultSetIncrement;
        }
    }

    // Handle averages and weighted noise
    for ( uint8_t i = 0; i < configRO->adcConfigCount; ++i )
    {
        uint32_t average;

        // Average in new volatility
        average = ( ( newSignalPortion * (int32_t)coreData->volatility[i] ) + ( oldSignalPortion * (int32_t)coreData->avgVolatility[i] ) ) >> averagingShift;
        coreData->avgVolatility[i] = ( average > UINT16_MAX ) ? UINT16_MAX : ( uint16_t ) average;

        // Average in new noiseLevel
        average = ( ( newSignalPortion * coreData->noiseLevel[i] ) + ( oldSignalPortion * coreData->avgNoiseLevel[i] ) ) >> averagingShift;

        coreData->avgNoiseLevel[i] = ( average > UINT16_MAX ) ? UINT16_MAX : ( uint16_t ) average;

        weightedNoise[i] = ( uint32_t ) ( ( coreData->avgVolatility[i] * configRW->volatilityRatioQ8 ) >> 8 ) + coreData->avgNoiseLevel[i];

        coreData->weightedNoise[i] = (weightedNoise[i] > UINT16_MAX) ? UINT16_MAX : (uint16_t) weightedNoise[i];

        if ( weightedNoise[i] < combinedNoise )
        {
            combinedNoise = weightedNoise[i];
            combinedNoise_Index = i;
        }
    }

#if (DEBUG_TRACING == 1)
    if ( QMV_IS_ENABLED( QMV_noise ) )
    {
    	configNonPersist->base.noiseEvalData.currentLowestNoise = (combinedNoise > UINT16_MAX) ? UINT16_MAX : (uint16_t) combinedNoise;
    	configNonPersist->base.noiseEvalData.currentLowestNoiseIndex = combinedNoise_Index;
    	configNonPersist->base.noiseEvalData.lastLowestNoise = (weightedNoise[coreData->currentNoiseChannel] > UINT16_MAX) ?
				UINT16_MAX : (uint16_t)weightedNoise[coreData->currentNoiseChannel];
    	configNonPersist->base.noiseEvalData.lastLowestNoiseIndex = coreData->currentNoiseChannel;
    }
#endif // DEBUG_TRACING

    // Add some hysteresis so we don't switch too often
    uint32_t hysteresisDiff = weightedNoise[coreData->currentNoiseChannel] - combinedNoise;
    if ( hysteresisDiff > configRW->switchDifference )
    {
        coreData->currentNoiseChannel = combinedNoise_Index;
    }

#if (DEBUG_TRACING == 1)
    coreData->currentSwitchDifference = (hysteresisDiff > configRW->switchDifference) ? (uint16_t)hysteresisDiff : 0;

	// Full noise data
    if ( QMV_IS_ENABLED( QMV_noise ) )
    {
    	configNonPersist->base.noiseEvalData.packetID++;
    	QuickMeasView_SendMeasPacket(QMV_NoiseEval, QmvId_Noise_EvalDataFull, sizeof(Noise_EvalData_t)/sizeof(int16_t), 1, (int16_t*)(int8_t*)&configNonPersist->base.noiseEvalData);
    	QuickMeasView_SendMeasPacket(QMV_noise, QmvId_Noise_RawData, (uint16_t)(resultSetIncrement * 2 * configRO->adcConfigCount), 1, configNonPersist->base.measBuffer->results);
    }
	// Noise eval data (if not sending full noise data)
    else if ( QMV_IS_ENABLED( QMV_NoiseEval ) )
	{
		QuickMeasView_SendMeasPacket(QMV_NoiseEval, QmvId_Noise_EvalData, sizeof(Noise_EvalDataCore_t)/sizeof(int16_t), 1, (int16_t*)(int8_t*)&configNonPersist->base.noiseEvalData.coreData);
	}
#endif // DEBUG_TRACING


    return coreData->currentNoiseChannel;
}
