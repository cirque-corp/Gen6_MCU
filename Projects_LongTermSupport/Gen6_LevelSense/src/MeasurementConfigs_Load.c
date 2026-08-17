#include "MeasurementConfigs_Load.h"

#include "CustomMeas_Olympus.h"

// Pull in generated defaults without modifying the generated file.
#define CustomMeasGlobalInfo_t TT3_CustomMeasGlobalInfo_t
#define CustomMeasGroupInfo_t TT3_CustomMeasGroupInfo_t
#define CustomMeasInfo_t TT3_CustomMeasInfo_t
#define CustomMeasNoiseConfig_t TT3_CustomMeasNoiseConfig_t
#include "MeasurementConfigs.c"
#undef CustomMeasGlobalInfo_t
#undef CustomMeasGroupInfo_t
#undef CustomMeasInfo_t
#undef CustomMeasNoiseConfig_t

static uint16_t ToUint16(uint8_t lsb, uint8_t msb)
{
	return (uint16_t)lsb | ((uint16_t)msb << 8);
}

static int16_t ToInt16(uint8_t lsb, uint8_t msb)
{
	return (int16_t)ToUint16(lsb, msb);
}

static size_t MinSize(size_t a, size_t b)
{
	return (a < b) ? a : b;
}

void CustomMeas_LoadFromGenerated(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
	if ((pCustomMeasTaskInfo == NULL) ||
		(pCustomMeasTaskInfo->pCustomMeasConfig == NULL) ||
		(pCustomMeasTaskInfo->pGroupInfoArray == NULL) ||
		(pCustomMeasTaskInfo->pCustomMeasInfoArray == NULL) ||
		(pCustomMeasTaskInfo->pNoiseConfigArray == NULL))
	{
		return;
	}

	pCustomMeasTaskInfo->pCustomMeasConfig->Enable = GlobalInfo.Enable;
	pCustomMeasTaskInfo->pCustomMeasConfig->msFrameTime = ToUint16(GlobalInfo.FrameMillisLSB, GlobalInfo.FrameMillisMSB);
	pCustomMeasTaskInfo->pCustomMeasConfig->Persist = GlobalInfo.Persist;
	pCustomMeasTaskInfo->pCustomMeasConfig->Restore = GlobalInfo.Restore;
	pCustomMeasTaskInfo->pCustomMeasConfig->POR_Enable = GlobalInfo.POR_Enable;
	pCustomMeasTaskInfo->pCustomMeasConfig->LowPowerMode = GlobalInfo.LowPowerMode;

	{
		const size_t generatedGroupCount = sizeof(GroupInfoArray) / sizeof(GroupInfoArray[0]);
		const size_t groupCount = MinSize((size_t)CUSTOMMEAS_NUM_GROUP_INFO_SLOTS, generatedGroupCount);

		for(size_t i = 0; i < groupCount; ++i)
		{
			pCustomMeasTaskInfo->pGroupInfoArray[i].Mode = GroupInfoArray[i].Mode;
			pCustomMeasTaskInfo->pGroupInfoArray[i].CalConfig = GroupInfoArray[i].Calibration;
			pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.framesBetweenComps = ToUint16(GroupInfoArray[i].FrameBetweenCompsLSB, GroupInfoArray[i].FrameBetweenCompsMSB);
			pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.compNegativityThreshold = ToInt16(GroupInfoArray[i].NegativeThresholdLSB, GroupInfoArray[i].NegativeThresholdMSB);
			pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.compSpeedThreshold = ToUint16(GroupInfoArray[i].SpeedThresholdLSB, GroupInfoArray[i].SpeedThresholdMSB);
			pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.activityThreshold = ToUint16(GroupInfoArray[i].ActivityThresholdLSB, GroupInfoArray[i].ActivityThresholdMSB);
			pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.activityTimeout = ToUint16(GroupInfoArray[i].ActivityTimeoutLSB, GroupInfoArray[i].ActivityTimeoutMSB);
		}
	}

	{
		const size_t generatedMeasCount = sizeof(MeasInfoArray) / sizeof(MeasInfoArray[0]);
		const size_t measCount = MinSize((size_t)CUSTOMMEAS_NUM_INFO_SLOTS, generatedMeasCount);

		for(size_t i = 0; i < measCount; ++i)
		{
			const size_t electrodeStateCount = MinSize((size_t)CUSTOMMEAS_ELECTRODE_STATES_ARRAY_SIZE, sizeof(MeasInfoArray[i].ElectrodeStates) / sizeof(MeasInfoArray[i].ElectrodeStates[0]));
			const size_t channelOffsetCount = MinSize((size_t)CUSTOMMEAS_CHANNEL_OFFSETS_ARRAY_SIZE, sizeof(MeasInfoArray[i].ChannelOffsets) / sizeof(MeasInfoArray[i].ChannelOffsets[0]));

			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo = MeasInfoArray[i].Control;
			for(size_t j = 0; j < electrodeStateCount; ++j)
			{
				pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ElectrodeStates[j] = MeasInfoArray[i].ElectrodeStates[j];
			}
			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].Gain = MeasInfoArray[i].Gain;
			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].GlobalOffset = MeasInfoArray[i].GlobalOffset;
			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ChannelOffsetMultiplier = MeasInfoArray[i].ChannelOffsetMultiplier;
			for(size_t j = 0; j < channelOffsetCount; ++j)
			{
				pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ChannelOffsets[j] = MeasInfoArray[i].ChannelOffsets[j];
			}
			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ToggleFrequency = MeasInfoArray[i].ToggleFrequency;
			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ApertureLength = MeasInfoArray[i].ApertureLength;
			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].Waveform = MeasInfoArray[i].Waveform;
			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ADCChannelMask = ToUint16(MeasInfoArray[i].ADCChannelMaskLSB, MeasInfoArray[i].ADCChannelMaskMSB);
		}
	}

	{
		const size_t generatedNoiseCount = sizeof(NoiseConfigArray) / sizeof(NoiseConfigArray[0]);
		const size_t noiseCount = MinSize((size_t)CUSTOMMEAS_NUM_RESULT_SLOTS, generatedNoiseCount);

		for(size_t i = 0; i < noiseCount; ++i)
		{
			pCustomMeasTaskInfo->pNoiseConfigArray[i].AltFreqIndex = (int8_t)NoiseConfigArray[i].AlternateFrequencyIndex;
			pCustomMeasTaskInfo->pNoiseConfigArray[i].NoiseThreshold = ToUint16(NoiseConfigArray[i].NoiseChangeThresholdLSB, NoiseConfigArray[i].NoiseChangeThresholdMSB);
			pCustomMeasTaskInfo->pNoiseConfigArray[i].MaxAltAdjustmentPerFrame = ToUint16(NoiseConfigArray[i].MaxAltAdjustmentPerFrameLSB, NoiseConfigArray[i].MaxAltAdjustmentPerFrameMSB);
			pCustomMeasTaskInfo->pNoiseConfigArray[i].AltAdjustmentFilterWeight = NoiseConfigArray[i].AltOffsetAdjustmentFilterWeight;
			pCustomMeasTaskInfo->pNoiseConfigArray[i].CleanCleanCountThreshold = NoiseConfigArray[i].CleanCleanCountThreshold;
		}
	}
}
