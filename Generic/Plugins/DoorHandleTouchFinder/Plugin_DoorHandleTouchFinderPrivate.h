#ifndef __PLUGIN__DOOR_HANDLE_TOUCH_FINDER__PRIVATE_H__
#define __PLUGIN__DOOR_HANDLE_TOUCH_FINDER__PRIVATE_H__

#include "stdint.h"

// ********************************************************
// Defines
// ********************************************************
#define ROLLAVG_HAND_VS_RAIN_SIZE 50l
#define ROLLAVG_HAND_VS_RAIN_WEIGHT_PER_SAMPLE	150l	// Make each sample a little less weighty!
#define ROLLAVG_MULTIPLIER 10l
#define MAX_SAMPLES_SINCE_RAIN_DETECT 32500l
#define DEBOUNCE_RAIN_DETECT 100l		// Will stay detected for this many samples to debounce the signal.
#define MAX_SAMPLES_SINCE_HAND_VS_RAIN_DETECT 32500l
#define DEBOUNCE_HAND_VS_RAIN_DETECT 150l	// Will stay detected for this many samples to debounce the signal.

typedef struct 
{
	// ********************************************************
	// Vars to keep track of hand detection.
	// ********************************************************
	// Hand vs Rain Detection variables
	int32_t avgsHandVsRain[ROLLAVG_HAND_VS_RAIN_SIZE];
	int16_t idxAvgsHandVsRain;
	bool avgsHandVsRain_Full;					// Is our array full so we can start calculating rolling average?
	int32_t rollAvgIfNoFinger;					// This will be multiplied by ROLLAVG_MULTIPLIER and stored as such so we get some significant decimal values without using floats.

	// Rain Detection variables
	int16_t samplesRainDetect[11];				// Circular buffer to store Rain Samples.  Size MUST match samplesRainDetect_Length below.
	int16_t samplesRainDetect_Length;
	int16_t idxSamplesRainDetect;
	int16_t samplesRainRange_NumSamples;	// Countdown to do calculations.  This must hit 0 before we can start calculating range.  Startup delay.

	// Hand Detection variables
	int16_t samplesHandDetect[3];
	int16_t samplesHandDetect_Length;
	int16_t idxSamplesHandDetect;

	int16_t avgSamplesHandDetect[5];
	int16_t avgSamplesHandDetect_Length;
	int16_t idxAvgSamplesHandDetect;

	int16_t thresholdRainDetect;
	int32_t samplesSinceRainDetect;

	int16_t threshold_HandVsRainDetect_Dry;
	int16_t threshold_HandVsRainDetect_Wet;
	int32_t samplesSinceHandVsRainDetect;

	int16_t hystIsHandDetected;					// Number of measurements to keep hand detect on since last detect, to "debounce" it.
	int16_t cntIsHandDetected;

	bool detectState_Rain;						// Do we detect rain (true) or not (false)?
	bool detectState_Hand;						// Do we detect a hand (true) or not (false)?
	bool detectState_ChromeTouch;				// Do we detect a chrome touch (true) or not (false)?

	int32_t cntDetectState_Hand;				// Number of times we detect a hand.

	int16_t cntHandDetectedDuringRain;			// Number of times hand has been detected during rain since the last time it was first detected.
	int16_t numHandDetectedDuringRainNeeded;	// Number of times a hand must be detected during rain before we count it as an actual hand detection.
} Plugin_DoorHandleTouchFinder_Ctx_t;

#endif //__PLUGIN__DOOR_HANDLE_TOUCH_FINDER__PRIVATE_H__
