/**
 ******************************************************************************
 * @file    CustomMeas_Olympus.h
 * @brief   This file contains the declaration of the CustomMeas measurement task
 * 			for Olympus
 *
 * @date    2019-10-01
 * @copyright (C) 2019 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup CustomMeasMeasurementTaskOlympus CustomMeas Measurement Task Olympus
 * @brief CustomMeas Measurement Task Olympus
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif
 
#ifndef __CUSTOMMEAS_OLYMPUS_H__
/** @cond GUARD_MACRO */
#define __CUSTOMMEAS_OLYMPUS_H__ /**< Guard macro */
/** @endcond */

#include "MeasEngine_Olympus.h"
#include "CustomMeas_BckgndComp.h"
#include "CustomMeas.h"

/** @brief A macro that defines number of possible measurements. */
#define CUSTOMMEAS_NUM_MEAS	(20)

/** @brief A macro that defines number of info slots. */
#define CUSTOMMEAS_NUM_INFO_SLOTS  (CUSTOMMEAS_NUM_MEAS)

/** @brief A macro that defines number of group info slots. */
#define CUSTOMMEAS_NUM_GROUP_INFO_SLOTS (5)

/** @brief A macro that defines number of result slots. */
#define CUSTOMMEAS_NUM_RESULT_SLOTS  (CUSTOMMEAS_NUM_MEAS)

/** @brief A macro that defines number results per meas. */
#define CUSTOMMEAS_NUM_RESULTS_PER_MEAS   (16)

/** @brief A macro that defines number bytes per result. */
#define CUSTOMMEAS_NUM_BYTES_PER_RESULT	(2)

/** @brief The number of data bytes that can be sent or received in a single Serial report */
#define CUSTOMMEAS_DATA_BYTES_PER_REPORT (CUSTOMMEAS_NUM_MEAS * CUSTOMMEAS_NUM_RESULTS_PER_MEAS * CUSTOMMEAS_NUM_BYTES_PER_RESULT)

/** @brief The number of bytes in a single report, num valid bytes */
#define CUSTOMMEAS_REPORT_LENGTH (CUSTOMMEAS_DATA_BYTES_PER_REPORT + 2)

/** @brief The number of bytes in input report, including 2 bytes of max length and ReportID */
#define CUSTOMMEAS_I2C_INPUT_REPORT_LENGTH  (CUSTOMMEAS_REPORT_LENGTH + 3)

/** @brief The size in bytes of the electrode states array */
#define CUSTOMMEAS_ELECTRODE_STATES_ARRAY_SIZE (24)

/** @brief The size in bytes of the channel offsets array */
#define CUSTOMMEAS_CHANNEL_OFFSETS_ARRAY_SIZE (8)

/** @brief The size of the noise channels array*/
#define CUSTOMMEAS_MAX_NOISE_CHANNELS (20)

/** @brief The group id used for noise measurements*/
#define CUSTOMMEAS_NOISE_MEAS_GROUP_ID (4)

/** @brief The number of �s offset subtracted from the frame time target in low power mode 0 */
#define LOW_POWER_0_US_OFFSET	(1900)


/** @brief Report descriptor for CustomMeas input report.
 */
#define HID_REPORTS_CUSTOMMEAS        \
    0x06, 0x00, 0xff,                   /*  USAGE_PAGE (Vendor Defined Page 1) */ \
    0x09, 0x01,                         /*  USAGE (IO Device 0x01)             */ \
    0xa1, 0x01,                         /*  COLLECTION (Application)           */ \
	0x85, HID_Rep_ID_Serial,            /*      REPORT_ID                      */ \
	0x15, 0x00,                         /*      LOGICAL_MINIMUM(0)             */ \
	0x26, 0xff, 0x00,                   /*      LOGICAL_MAXIMUM(255)           */ \
    0x75, 0x08,                         /*      REPORT_SIZE (8)                */ \
	0x96,                               /*      REPORT_COUNT ()                */ \
	(CUSTOMMEAS_REPORT_LENGTH & 0xFF),	/*                                     */ \
	((CUSTOMMEAS_REPORT_LENGTH >> 8) & 0xFF),/*                                */ \
    0x09, 0x01,                         /*  	USAGE (IO Device 0x01)         */ \
    0x81, 0x02,							/*      INPUT (Data,Var,Abs)           */ \
    0x09, 0x01,                         /*  	USAGE (IO Device 0x01)         */ \
    0x91, 0x02,                   		/*      OUTPUT (Data,Var,Abs)          */ \
    0xc0                                /*  END_COLLECTION                     */

/**
 * CustomMeasInfo_t.
 *
 * @brief CustomMeas meas information.
 */
#pragma pack(1)
typedef struct CustomMeasInfo_t
{
	uint8_t ControlInfo;												/**< The control info for the measurement (group id, enabled state, etc) */
    uint8_t ElectrodeStates[CUSTOMMEAS_ELECTRODE_STATES_ARRAY_SIZE];	/**< The electrode states[] */
    uint8_t Gain;														/**< The gain */
    uint8_t GlobalOffset;												/**< The global offset */
    uint8_t ChannelOffsetMultiplier;									/**< The channel offset multiplier */
    uint8_t ChannelOffsets[CUSTOMMEAS_CHANNEL_OFFSETS_ARRAY_SIZE];		/**< The channel offsets[ 8] */
    uint8_t ToggleFrequency;											/**< The toggle frequency */
    uint8_t ApertureLength;												/**< Length of the aperture */
    uint8_t Waveform;													/**< The waveform */
    uint16_t ADCChannelMask;											/**< The ADC channel mask */

} CustomMeasInfo_t;


/** @brief A macro that defines the calibration config type mask. */
#define GROUP_CALCONFIG_TYPE_MASK		(0x3F)
/** @brief A macro that defines the calibration config type snapshot. */
#define GROUP_CALCONFIG_TYPE_SNAPSHOT	(0x00)
/** @brief A macro that defines the calibration config type background. */
#define GROUP_CALCONFIG_TYPE_BACKGROUND	(0x01)
/** @brief A macro that defines the calibration config force calibration bit. */
#define GROUP_CALCONFIG_FORCECAL		(0x40)
/** @brief A macro that defines the group calibration enable bit. */
#define GROUP_CALCONFIG_ENABLECAL		(0x80)


/** @brief A macro that defines the group id mask. */
#define CONTROLINFO_GROUPID_MASK		(0x7F)
/** @brief A macro that defines the meas enable bit. */
#define CONTROLINFO_MEAS_ENABLED		(0x80)

/** @brief A macro that defines the global offset index mask. */
#define GLOBAL_OFFSET_INDEX_MASK		(0x7F)
/** @brief A macro that defines the global offset polarity. */
#define GLOBAL_OFFSET_POLARITY			(0x80)


/**
 * CustomMeasGroupInfo_t
 *
 * @brief An Custom meas group information.
 */
typedef struct CustomMeasGroupInfo_t
{
	uint8_t Mode;		/**< The mode */
	uint8_t CalConfig;	/**< The calibration config */
	compParameters_t BckGndCalParams;	/**< The background comp parameters */

} CustomMeasGroupInfo_t;

/**
 * NoiseModes
 *
 * @brief enum of the noise modes
 */
typedef enum NoiseModes
{
	NOISEMODE_ORIGINAL_FREQ_INDEX = 0,
	NOISEMODE_ALTERNATE_FREQ_INDEX = 1,

} NoiseModes;

/**
 * NoiseStates
 *
 * @brief enum of the noise states
 */
typedef enum NoiseStates
{
	NOISESTATE_CLEAN_CLEAN = 0,
	NOISESTATE_CLEAN_NOISY = 1,
	NOISESTATE_NOISY_CLEAN = 2,
	NOISESTATE_NOISY_NOISY = 3,

} NoiseStates;

/**
 * CustomMeasNoiseConfig_t
 *
 * @brief Custom meas noise config.
 */
typedef struct CustomMeasNoiseConfig_t
{
	int8_t AltFreqIndex;				/**< The alternate noise index */
	uint16_t NoiseThreshold;			/**< The noise threshold */
	uint16_t MaxAltAdjustmentPerFrame;	/**< The max alt adjustment per frame*/
	uint8_t AltAdjustmentFilterWeight;	/**< The alt adjustment filter weight */
	uint8_t CleanCleanCountThreshold;	/**< the clean/clean count threshold */

} CustomMeasNoiseConfig_t;

/**
 * CustomMeasNoiseData_t
 *
 * @brief Custom meas noise data.
 */
typedef struct CustomMeasNoiseData_t
{
	uint8_t CleanCleanCount;			/**< The count of consecutive clean/clean frames */
    NoiseStates NoiseState;				/**< The noise state */
    NoiseStates LastNoiseState;			/**< The last noise state */

} CustomMeasNoiseData_t;

/** A transient suppression information t. */
typedef struct TransientSuppressionInfo_t TransientSuppressionInfo_t; 

/** Callback for end of frame */
typedef void (*CustomMeas_FrameCallback_t)(CustomMeasTaskInfo_t* pCustomMeasTaskInfo);

#pragma pack()

/**
 * CustomMeasTaskInfo_t
 *
 * @brief An Custom meas task information.
 */
typedef struct CustomMeasTaskInfo_t
{
    CustomMeasStates CustomMeasState;							/**< State of Custom meas */
    uint32_t PatternIndex;										/**< Zero-based index of the pattern */
    uint32_t ResultIndex;										/**< Zero-based index of the results */
    uint8_t PatternNoiseMode;									/**< Noise mode of the pipelined meas pattern index */
    uint8_t ResultNoiseMode;									/**< Noise mode of the in progress meas result index */
    uint8_t NumResultsPerMeas;									/**< Number of results per meas */

    CustomMeasConfig_t* pCustomMeasConfig;						/**< Pointer to CustomMeasConfig_t */

    CustomMeasInfo_t* pCustomMeasInfoArray; 					/**< Array of Custom meas informations */
    uint16_t CustomMeasInfoArraySize;							/**< Size of Custom meas information array, read-only */

    Olympus_MeasurementResult_t* pResultsArray;					/**< Array of results */
    Olympus_MeasurementResult_t* pAltFreqResultsArray;			/**< Array of results at alternate frequency */
    Olympus_MeasurementResult_t* pAltFreqOffsetArray;			/**< Array of offsets at alternate frequency */

	TransientSuppressionInfo_t* pTransientSuppressionInfoArray;	/**< Pointer to transient suppression info */
	uint16_t* pTransientSuppressionChannelData;					/**< Pointer to transient suppression channel data */
	uint16_t* pTransientSuppressionChannelAltData;				/**< Pointer to transient suppression alt channel data */
    
    MeasEngine_Olympus_t* pMeasEngine;							/**< The meas engine */
    MeasEngineSet_Olympus_t* pMeasEngineSet;					/**< the meas engine set */
    MeasEngineDescriptor_Olympus_t* pMeasEngineDescriptor; 		/**< Information describing the meas engine */
    Olympus_WFandDecimationData_t* pWFandFilterData;			/**< Information describing the wf and filter data */

    bool filterAndWaveformNeedsSetup;							/**< True if FilterAndWaveform needs setup */
    bool frameTimeStampActive;									/**< True to frame time stamp active */
    uint32_t frameTimeStamp;									/**< The frame time stamp */

    void* hHID;													/**< The HID */

    CustomMeasGroupInfo_t* pGroupInfoArray;						/**< pointer to the group info array */
    Olympus_MeasurementResult_t* pCalibrationArray;				/**< Array of calibration */

    // background comp
    compState_t* pBckGndCompStateArray;							/**< pointer to the background calibration states array */

    // noise
    CustomMeasNoiseConfig_t* pNoiseConfigArray;					/**< pointer to the noise config array */
    CustomMeasNoiseData_t* pNoiseDataArray;						/**< pointer to the noise data array */
    uint32_t* pChannelNoiseArray;								/**< pointer to the channel noise array */

    CustomMeas_FrameCallback_t pEndOfFrameCallback;				/**< Callback for end of frame */

} CustomMeasTaskInfo_t;

//---------------------------------------------------------------
// CustomMeasInfo types

/**
 * @enum ElectrodeStates
 *
 * @brief Values that represent electrode states.
 */
typedef enum
{
	ELECTRODESTATE_GND = 0, /**< The electrode state GND */
	ELECTRODESTATE_HIZ = 1, /**< The electrode state HIZ */
	ELECTRODESTATE_DN  = 2, /**< The electrode state DN  */
	ELECTRODESTATE_DP  = 3, /**< The electrode state DP  */
	ELECTRODESTATE_DS  = 4, /**< The electrode state DS  */
	ELECTRODESTATE_DSM = 5, /**< The electrode state DSM */
	ELECTRODESTATE_DSP = 6, /**< The electrode state DSP */
	ELECTRODESTATE_RX  = 7, /**< The electrode state RX  */
	ELECTRODESTATE_RXM = 8, /**< The electrode state RXM */
	ELECTRODESTATE_RXP = 9, /**< The electrode state RXP */

} ElectrodeStates;

/**
 * MutualSelfCapModeElements
 *
 * @brief  mutual/self cap mode elements.
 */
typedef struct MutualSelfCapModeElements
{
	uint32_t cc2_vcom_sel : 1;		/**< The Cc 2 vcom selected */
	uint32_t ds_mode_sel : 2;		/**< The ds mode selected */
	uint32_t cc2_vref_high_sel : 4; /**< The Cc 2 vref high selected */
	uint32_t cc2_vref_mid_sel : 4;  /**< The Cc 2 vref middle selected */
	uint32_t cc2_vref_low_sel : 4;  /**< The Cc 2 vref low selected */
	uint32_t cc2_vref_ramp_cnt : 2; /**< Number of Cc 2 vref ramps */
	uint32_t reserved0 : 15;		/**< The reserved 0 */

} MutualSelfCapModeElements;

/**
 * @struct GainConfig_t
 *
 * @brief A gain configuration.
 */
typedef struct
{
	uint16_t cc2_gr_mult : 3;	/**< The CC2 Gain Multiplier */
	uint16_t cc2_gr_div : 3;	/**< The CC2 Gain Divider */
	uint16_t csx_sel_g : 3;		/**< The magnitude of the attenuation capacitor at the AFE input */
	uint16_t sdm_range : 1;		/**< The SDM's tolerance to large offsets */
	uint16_t unused : 6;		/**< The unused */

} GainConfig_t;

/**
 * @struct GlobalOffsetConfig_t
 *
 * @brief A global offset configuration.
 */
typedef struct
{
	uint16_t g_os_cm : 4;  		/**< Global Offset Current Magnitude. */
	uint16_t g_os_td_2x : 1;    /**< If set, doubles the duration of the offset current in the AFE. */
	uint16_t os_2x_g : 1;    	/**< Global Offset Current Magnitude is doubler */
	//uint16_t g_os_p : 1;        /**< Global Offset Polarity. 0=Positive, 1=Negative */
	uint16_t g_os_td : 4;       /**< Sets the duration of the offset current in the AFE. */
	uint16_t unused : 6;		/**< The unused */

} GlobalOffsetConfig_t;

/**
 * @struct ChannelOffsetMultConfig_t
 *
 * @brief A channel offset multiply configuration.
 */
typedef struct
{
	uint8_t ch_os_td_2x : 1;	/**< The channel offset time duration 2x */
	uint8_t ch_os_cm_2x : 1;	/**< The channel offset current magnitude 2x */
	uint8_t ch_os_cm : 4;		/**< The channel offset current magnitude */
	uint8_t unused : 2;			/**< The unused */

} ChannelOffsetMultConfig_t;

/**
 * @struct ToggleFreqConfig_t
 *
 * @brief A toggle frequency configuration.
 */
typedef struct
{
	uint8_t eec : 3;		/**< The eec */
	uint8_t eem : 2;		/**< The eem */
	uint8_t unused : 3;		/**< The unused */

} ToggleFreqConfig_t;

/**
 * @struct ApertureLengthConfig_t
 *
 * @brief An aperture length configuration.
 */
typedef struct
{
	uint8_t awm : 2;		/**< The awm */
	uint8_t awc : 4;		/**< The awc */
	uint8_t unused : 2;		/**< The unused */

} ApertureLengthConfig_t;


/**
 * @fn void CustomMeas_ElectrodeStatesToESELs(MeasEngineSet_Olympus_t* pMeasEngineSet, uint8_t* pElectrodeStates, TransientSuppressionInfo_t* pTransientSuppressionInfo)
 *
 * @brief Custom meas electrode states to esels
 *
 * @param [in,out] pMeasEngineSet   If non-null, set the meas engine belongs to.
 * @param [in,out] pElectrodeStates If non-null, list of states of the electrodes.
 * @param [in,out] pTransientSuppressionInfo If non-null, the transient suppression info.
 */
void CustomMeas_ElectrodeStatesToESELs(MeasEngineSet_Olympus_t* pMeasEngineSet, uint8_t* pElectrodeStates, TransientSuppressionInfo_t* pTransientSuppressionInfo);

#endif // __CUSTOMMEAS_OLYMPUS_H__

#ifdef __cplusplus
}
#endif

/**
 * @}
 */

