/** @file
 *  Implementation of @ref MeasEngineInterface for the Olympus AFE.
 *
 *  The context structure needed for this API is initialized using the function
 *  @ref MeasEngine_Olympus_Init.
 *
 *  For more details, see detailed description on MeasEngine.h.
 */

#ifndef _MEAS_MACHINE__OLYMPUS_H_
#define _MEAS_MACHINE__OLYMPUS_H_

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "MeasEngine.h"



/** Waveform generator and Decimation filter data.
    This data goes into the Register File memory space for the AFE and
    sets up the use of that data. */
typedef struct Olympus_WFandDecimationData_t
{
	uint32_t Register_DEC_FILT_CFG;         /**< Contents of DEC_FILT_CFG register */
	uint32_t Register_FILT_ACC_START;       /**< Contents of FILT_ACC_START register */
    uint32_t Register_ADC_MEAS_CONFIG;      /**< Contents of ADC_MEAS_CONFIG register */
    uint32_t Register_WF_Config;            /**< Contents of WF_Config register */
    uint32_t Register_WF_Start;             /**< Contents of WF_Start register */
    uint16_t filterAndWaveformElements;		/**< Number of entries in filter and Waveform data array */
	const uint32_t *filterAndWaveformData;	/**< Pointer to the first entry of an array with filterAndWaveformElements entries in length */

} Olympus_WFandDecimationData_t;

/** Olympus MeasEngine Descriptor data. Contains the needed indexes for one measurement's data. */
typedef struct MeasEngineDescriptor_Olympus_t
{
    uint32_t P_IDX : 6;     /**< Index into the Pattern Configuration Vector. */
    uint32_t DR : 1;        /**< If set, Data Ready (DR) will assert when measurement completes. */
    uint32_t R2 : 1;        /**< Use Result Base Address 2. If set, use RSLT2_BASE_ADDR for storing results. Otherwise use RSLT_BASE_ADDR. */
    uint32_t E_IDX : 3;     /**< Index into Electrode Vector. */
    uint32_t P : 1;         /**< Pause. If set, the measurement engine will pause before performing this measurement. Use the continue register to resume. */
    uint32_t OS_IDX : 6;    /**< Index into the Offset Configuration Vector. */
    uint32_t Freq_Sync : 1; /**< LFSR frequency synchronization. */
    uint32_t XH : 1;        /**< If set, the E_SEL0 bit values in the Pattern Vector will be AND'ed with the E_SEL1 bit values in the Electrode Vector and sent out as the E_SEL1 bits to electrodes that have E_SEL3 = 0. */
    uint32_t M_IDX : 3;     /**< Index into the Miscellaneous Vector. */
    uint32_t RE : 1;        /**< Repeat Enable. If set, the measurement will be repeated the number of times listed in Repeat_Num in the miscellaneous data */
    uint32_t R_IDX: 6;      /**< Index into the result array to place measurement results. */
    uint32_t STOP : 1;      /**< If set, the measurement engine will stop. */
    uint32_t LAST : 1;      /**< Indicates that this is the last descriptor in the set. If STOP is 0, the descriptor base address will be reloaded and start again. */

} MeasEngineDescriptor_Olympus_t;

/** Pattern Vector descriptor */
typedef struct Olympus_PatternVector_t
{
    uint32_t E_SEL0_31_0;       /**< Electrode select 0, for pins 31:0.

                                | Type  |               Mode                    |E_SEL<3:2> |E_SEL<1>|E_SEL<0>|
                                |-------|---------------------------------------|-----------|------- |------- |
                                |       |  Driven to GND                        |    00     |  0     |   0    |
                                |  TX   |  Floating/Button Enabled              |    00     |  0     |   1    |
                                |       |  TX inverted to E_Toggle              |    00     |  1     |   0    |
                                |       |  TX in phase with E_Toggle            |    00     |  1     |   1    |
                                |       |                                       |           |        |        |
                                |       |  Driven to GND (for XH function w/ DS |           |        |        |
                                |       |    ramp as TX for mutual cap)         |    01     |  0     |   0    |
                                |  DS   |  Driven Shield                        |    01     |  0     |   1    |
                                |       |  DS Rail Regulate inverted to SCHG    |    01     |  1     |   0    |
                                |       |  DS Rail Regulate in phase with SCHG  |    01     |  1     |   1    |
                                |       |                                       |           |        |        |
                                | RX to |  RX to Primary ADC                    |    1X     |  0     |   X    |
                                |Primary|  RX Rail Regulate inverted to SCHG    |    1X     |  1     |   0    |
                                |  ADC  |  RX Rail Regulate in phase with SCHG  |    1X     |  1     |   1    |
                                */

    uint32_t AWC : 4;           /**< Controls aperture window length. If zero, aperture is kept open. */
    uint32_t AWM : 2;           /**< Extends aperture window length count. 0= x1, 1= x2, 2= x4, 3= x8 */
    uint32_t EEM : 2;           /**< Multiplies EEC. 0= x1, 1= x2, 2= x4, 3= x8 */
    uint32_t EEC : 3;           /**< Extends the number of clock cycles spend in the Toggle_Extend cycle of the waveform generator. Actual clock cycles is EEC * EEM. If FrameTogExt_EN (in Misc vector) is set, a different mechanism is used. */
    uint32_t G_OS_P : 1;        /**< Global Offset Polarity. 0=Positive, 1=Negative */
    uint32_t G_OS_TD : 4;       /**< Sets the duration of the offset current in the AFE. No offset, 1-15 37.5MHz clocks in 1 clock increments. Polarity determined by G_OS_P. The count is doubled if G_OS_TX_2X is set. */
    uint32_t E_SEL0_47_32 : 16; /**< Electrode select 0, for pins 47:32. See @ref Olympus_PatternVector_t.E_SEL0_31_0 for details. */

} Olympus_PatternVector_t;

/** Electrode Vector descriptor */
typedef struct Olympus_ElectrodeVector_t
{
    uint32_t E_SEL1_31_0;       /**< Electrode select 1, for pins 31:0. See @ref Olympus_PatternVector_t.E_SEL0_31_0 for details. */

    uint32_t E_SEL2_15_0 : 16;  /**< Electrode select 2, for pins 15:0. See @ref Olympus_PatternVector_t.E_SEL0_31_0 for details. */
    uint32_t E_SEL1_47_32 : 16; /**< Electrode select 1, for pins 47:32. See @ref Olympus_PatternVector_t.E_SEL0_31_0 for details. */

    uint32_t E_SEL2_47_16;      /**< Electrode select 2, for pins 47:16. See @ref Olympus_PatternVector_t.E_SEL0_31_0 for details. */

    uint32_t E_SEL3_31_0;       /**< Electrode select 3, for pins 31:0. See @ref Olympus_PatternVector_t.E_SEL0_31_0 for details. */

    uint32_t CC2_GR_DIV : 3;    /**< CC2 Gain Divider. Adjust gain of the AFE signal acquisition input. Gain is (CC2_GR_MULT + 1) / (4 * CC2_GR_DIV) */
    uint32_t CC2_GR_MULT : 3;   /**< CC2 Gain Multiplier. Adjust gain of the AFE signal acquisition input. 0= x1, 1= x2, 2= x3, ... 7= x8 */

    uint32_t CC2_VCOM_SEL : 1;  /**< Selects CC2 Voltage reference. 0= Driven Shield buffer, 1= LV_VCOM */
    uint32_t CH_OS_TX_2X : 1;   /**< If set, doubles the duration of the offset current in the AFE. */
    uint32_t G_OS_TX_2X : 1;    /**< If set, doubles the duration of the offset current in the AFE. */
    uint32_t CSx_SEL_G : 3;     /**< Selects the magnitude of the attenuation capacitor at the AFE input. */
    uint32_t DS_MODE_SEL : 2;   /**< Select driven shield behavior. 0=disabled, 1=CC2_Vref_Mid_Sel, 2=Toggle between CC2_Vref_Low_Sel, 3=Ramp between CC2_Vref_Low_Sel and CC2_Vref_High_Sel */
    uint32_t SDM_RANGE : 1;     /**< Select the SDM's tolerance to large offsets. 0= low offset range, 1= high offset range. */

    uint32_t OS_2X_G : 1;    	/**< Global Offset Current Magnitude is double when this bit is set. */

    uint32_t E_SEL3_47_32 : 16; /**< Electrode select 3, for pins 47:32. See @ref Olympus_PatternVector_t.E_SEL0_31_0 for details. */
    
    uint32_t CH0_MAP : 4;       /**< Ordering when automatically saving Channel 7 results. */
    uint32_t CH1_MAP : 4;       /**< Ordering when automatically saving Channel 6 results. */
    uint32_t CH2_MAP : 4;       /**< Ordering when automatically saving Channel 5 results. */
    uint32_t CH3_MAP : 4;       /**< Ordering when automatically saving Channel 4 results. */
    uint32_t CH4_MAP : 4;       /**< Ordering when automatically saving Channel 3 results. */
    uint32_t CH5_MAP : 4;       /**< Ordering when automatically saving Channel 2 results. */
    uint32_t CH6_MAP : 4;       /**< Ordering when automatically saving Channel 1 results. */
    uint32_t CH7_MAP : 4;       /**< Ordering when automatically saving Channel 0 results. */

    uint32_t CH8_MAP : 4;      /**< Ordering when automatically saving Channel 15 results. */
    uint32_t CH9_MAP : 4;      /**< Ordering when automatically saving Channel 14 results. */
    uint32_t CH10_MAP : 4;      /**< Ordering when automatically saving Channel 13 results. */
    uint32_t CH11_MAP : 4;      /**< Ordering when automatically saving Channel 12 results. */
    uint32_t CH12_MAP : 4;      /**< Ordering when automatically saving Channel 11 results. */
    uint32_t CH13_MAP : 4;      /**< Ordering when automatically saving Channel 10 results. */
    uint32_t CH14_MAP : 4;       /**< Ordering when automatically saving Channel 9 results. */
    uint32_t CH15_MAP : 4;       /**< Ordering when automatically saving Channel 8 results. */

} Olympus_ElectrodeVector_t;

/** Offset Vector descriptor */
typedef struct Olympus_OffsetVector_t
{
    uint32_t CH_OS_TD0 : 3;     /**< Channel 0 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P0 : 1;      /**< Channel 0 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD1 : 3;     /**< Channel 1 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P1 : 1;      /**< Channel 1 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD2 : 3;     /**< Channel 2 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P2 : 1;      /**< Channel 2 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD3 : 3;     /**< Channel 3 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P3 : 1;      /**< Channel 3 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD4 : 3;     /**< Channel 4 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P4 : 1;      /**< Channel 4 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD5 : 3;     /**< Channel 5 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P5 : 1;      /**< Channel 5 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD6 : 3;     /**< Channel 6 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P6 : 1;      /**< Channel 6 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD7 : 3;     /**< Channel 7 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P7 : 1;      /**< Channel 7 offset polarity. 0=positive, 1=negative */

    uint32_t CH_OS_TD8 : 3;     /**< Channel 8 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P8 : 1;      /**< Channel 8 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD9 : 3;     /**< Channel 9 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P9 : 1;      /**< Channel 9 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD10 : 3;    /**< Channel 10 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P10 : 1;     /**< Channel 10 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD11 : 3;    /**< Channel 11 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P11 : 1;     /**< Channel 11 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD12 : 3;    /**< Channel 12 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P12 : 1;     /**< Channel 12 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD13 : 3;    /**< Channel 13 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P13 : 1;     /**< Channel 13 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD14 : 3;    /**< Channel 14 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P14 : 1;     /**< Channel 14 offset polarity. 0=positive, 1=negative */
    uint32_t CH_OS_TD15 : 3;    /**< Channel 15 offset time duration. Sets the duration of the channel current in the AFE. 0-7 37.5MHz clocks in 1 clock increments. Duration doubled if CH_OS_TX_2X is set. */
    uint32_t CH_OS_P15 : 1;     /**< Channel 15 offset polarity. 0=positive, 1=negative */

} Olympus_OffsetVector_t;

/** Offset 2 Vector descriptor
 *  Four pairs of global/channel current magnitude settings. Each pair can be thought of as additional bits
 *  in the @ref Olympus_PatternVector_t structure. The OS_IDX member of @ref MeasEngineDescriptor_Olympus_t
 *  is also used to index into these settings and apply them to the measurement.
 *
 *  Technically, each pair of G_OS_CM and CH_OS_CM values is one setting, but they need to be grouped to fit
 *  in a 32-bit word. So, if you only have 4 OS_IDX, than you only need one of these structures in your
 *  Offset 2 vector array. If you have 5 OS_IDX, then you need 2, but the remaining pairs of G_OS_CM and
 *  CH_OS_CM settings are unused.
 */
typedef struct Olympus_Offset2Vector_t
{
    uint32_t CH_OS_CM_IDX0 : 4; /**< Channel Offset Current Magnitude. Sets the current for the channel offset application. This variable is common to all channels. If 0, the current reference will be disabled for that measurement. */
    uint32_t G_OS_CM_IDX0 : 4;  /**< Global Offset Current Magnitude. Sets the current for the global offset application. If 0, the current reference will be disabled for that measurement. */

    uint32_t CH_OS_CM_IDX1 : 4; /**< Channel Offset Current Magnitude. Sets the current for the channel offset application. This variable is common to all channels. If 0, the current reference will be disabled for that measurement. */
    uint32_t G_OS_CM_IDX1 : 4;  /**< Global Offset Current Magnitude. Sets the current for the global offset application. If 0, the current reference will be disabled for that measurement. */

    uint32_t CH_OS_CM_IDX2 : 4; /**< Channel Offset Current Magnitude. Sets the current for the channel offset application. This variable is common to all channels. If 0, the current reference will be disabled for that measurement. */
    uint32_t G_OS_CM_IDX2 : 4;  /**< Global Offset Current Magnitude. Sets the current for the global offset application. If 0, the current reference will be disabled for that measurement. */

	uint32_t CH_OS_CM_IDX3 : 4; /**< Channel Offset Current Magnitude. Sets the current for the channel offset application. This variable is common to all channels. If 0, the current reference will be disabled for that measurement. */
    uint32_t G_OS_CM_IDX3 : 4;  /**< Global Offset Current Magnitude. Sets the current for the global offset application. If 0, the current reference will be disabled for that measurement. */

} Olympus_Offset2Vector_t;

/** Miscellaneous Vector descriptor */
typedef struct Olympus_MiscVector_t
{
    uint32_t BUFSEL_G : 2;              /**< Electrode drive strength select */
    uint32_t Reserved4 : 2;             /**< Reserved */
    uint32_t STRONG_HOLD_EN : 1;        /**< If set, electrodes use full drive strength to hold positions. Electrode transitions will use the BUFSEL drive strength. */
    uint32_t QuantEnB4Phi : 1;          /**< Toggles before quantization (measurement) begins. Used to pre-settle the averaging capacitor before a measurement begins. 0= 1 toggle, 1= 4 toggles */
    uint32_t Reserved3 : 2;             /**< Reserved */
    uint32_t PhiB4Dec : 2;              /**< Number of PHI_1 toggles before accumulating in decimation filter. Delay = 4 * value */
    uint32_t Reserved2 : 4;             /**< Reserved */
    uint32_t QuantUSR : 2;              /**< Sets the under sampling ratio for the modulator. A larger number has a lower effective measurement OSR. 0= 1, 1= 2, 2= 4, 3= 8 */
    uint32_t MaxPhiPerQuantEn : 2;      /**< Sets the max number of quantizations (PHI1_HIGH + PHI1_LOW sequence) per QUANT_EN. 0= As many as will fit, 1= 1, 2= 2, 3= 4 */
    uint32_t MaxTogsPerMeas : 2;        /**< Sets the max number of QUANT_EN high events per measurement.
                                        0= Continues until waveform generator comes to its conclusion or the decimation filter completes its OSR,
                                        1= Continues until waveform generator comes to its conclusion or 4 rising edges of QUANT_EN, whichever is first.
                                        2= Continues until waveform generator comes to its conclusion or 8 rising edges of QUANT_EN, whichever is first.
                                        3= Continues until waveform generator comes to its conclusion or 32 rising edges of QUANT_EN, whichever is first.
                                        @note There are typically 2 TX toggles per QUANT_EN high event. This means that 4/8/32 rising edges will create
                                        measurements with 8/16/64 toggle events. */
    uint32_t FrameTogExt_EN : 1;        /**< If set, the configuration state machine will use the values in the registers FEEC[2:0] and FEEM[1:0] when calculating the toggle extend count. It will be updated whenever the descriptor TogExtCnt[0](EEC[0]) = 1. If not set, the configuration state machine will use the values in the descriptor (EEC and EEM) to calculate the toggle extend count and it will be updated each measurement. */
    uint32_t Reserved : 3;              /**< Reserved */
    uint32_t Repeat_Num : 6;            /**< Sets the number of times to repeat this pattern. */
    uint32_t WFStart : 2;               /**< Start of loop selection. 0= Use waveform stored at address 0 in the waveform generator, 1= use waveform stored at MeasWFSA1, etc.*/

} Olympus_MiscVector_t;

/** Olympus results structure */
typedef struct Olympus_MeasurementResult_t
{
    int16_t result[16]; /**< Array of all ADC results, whether they were active or not */
} Olympus_MeasurementResult_t;

/** Frame Electrode Extension values */
typedef struct Olympus_FrameElectrodeExtension_t
{
    uint8_t     FEEM : 2;       /**< Frame Toggle extend count multiplier. 0=x1, 1=x2, 2=x4, 3=x8 */
    uint8_t     FEEC : 3;       /**< Frame Toggle extend count. */
    uint8_t     reserved : 3;   /**< Reserved for alignment. */
} Olympus_FrameElectrodeExtension_t;

/** Frame Electrode Extension values as a byte */
typedef union Olympus_FrameElectrodeExtensionUnion_t
{
    Olympus_FrameElectrodeExtension_t settings; /**< Electrode extension settings */
    uint8_t u8;                                 /**< Electrode extension settings as a uint8_t value */
} Olympus_FrameElectrodeExtensionUnion_t;

#pragma pack(1)
/** The LFSR Seed data */
typedef struct Olympus_LFSRSeed_t
{
	uint32_t SeedValue : 28;	/**< The LFSR Seed value */
	uint32_t Reserved : 1;		/**< reserved */
	uint32_t LFSRClear : 1;	    /**< The LFSR clear bit */
	uint32_t LFSREnable : 2;	/**< The LFSR Enable bits */
} Olympus_LFSRSeed_t;

/** The LFSR Mask data */
typedef struct Olympus_LFSRMask_t
{
	uint16_t Mask : 9;			/**< The mask */
	uint16_t Reserved : 7;		/**< reserved */
} Olympus_LFSRMask_t;

/** The LFSR data */
typedef struct Olympus_LFSRData_t
{
	union
	{
		Olympus_LFSRSeed_t SeedBits; /**< The Seed bits */
		uint32_t Seed;	/**< The Seed value */
	};

	union
	{
		Olympus_LFSRMask_t MaskBits; /**< The Mask bits */
		uint16_t Mask;	/**< The Mask value */
	};
} Olympus_LFSRData_t;
#pragma pack()

/** A callback type for the caller to use to save off measurement data.
 * This will be called in an interrupt context and so it must be brief.
 *
 * This allows the user of the measurement engine to save the
 * results in a project-specific way.
 *
 * @param callbackContext Content of @ref MeasEngineSet_Olympus_t.callbackContext 
 * @param descriptor This value cannot be relied upon because sufficient data cannot be read from the ASIC to know its current working index.
 * @param resultData A pointer to all result values
 * @param repeatDescriptor An optional-use boolean to tell MeasEngine to repeat this descriptor.
 */
typedef void(*MeasEngineCallback_Olympus_t)(
    void * callbackContext,
    MeasEngineDescriptor_Olympus_t descriptor,
    Olympus_MeasurementResult_t *resultData,
    bool *repeatDescriptor
    );

/** Data describing a complete set of measurements needed by MeasEngine */
typedef struct MeasEngineSet_Olympus_t
{
    const MeasEngineDescriptor_Olympus_t *descriptorBaseAddr;   /**< Pointer to the base of descriptor data */
    const Olympus_PatternVector_t *patternBaseAddr;             /**< Pointer to the base of pattern data */
    const Olympus_ElectrodeVector_t *electrodeBaseAddr;         /**< Pointer to the base of electrode configurations */
    const Olympus_OffsetVector_t *offsetBaseAddr;               /**< Pointer to the base of offset calibration settings structure */
    const Olympus_Offset2Vector_t *offset2BaseAddr;             /**< Pointer to the base of offset 2 settings structure */
    const Olympus_MiscVector_t *miscBaseAddr;                   /**< Pointer to the base of miscellaneous settings structure */

    // Result Storage
    bool autoStoreResults;                              /**< If set true, Olympus will automatically save results using */
    bool transposeResultsForDemux;                      /**< If set true, Olympus will save results in the order required by the
                                                          dot-product engine. Otherwise, results will be saved sequentially. */
    uint8_t maxEnabledADCCount;                         /**< The maximum number of enabled ADCs. Used to store results if 
                                                          @ref MeasEngineSet_Olympus_t.transposeResultsForDemux is false */
    uint8_t orthoMatrixSize;                            /**< The size of the orthogonal matrix pattern. Must be 32, 28, 24, 20, 16, 12, 8, or 4.
                                                          Used to store results if @ref MeasEngineSet_Olympus_t.transposeResultsForDemux is true */
    int16_t *resultBaseAddr;                            /**< Pointer to the base of result storage. Must be large enough to handle all results. */

    MeasEngineCallback_Olympus_t measCallback;          /**< Called after every measurement where DR is set in the descriptor */
    void * callbackContext;                             /**< Value to be used when calling measCallback */

    const Olympus_FrameElectrodeExtensionUnion_t *electrodeFreqArray;     /**< A pointer to an array of electrode extend settings. Leave as NULL if unused. */
    uint8_t electrodeFreqArrayCount;                    /**< Number of elements in @ref MeasEngineSet_Olympus_t.electrodeFreqArray */
    uint8_t targetEF;                                   /**< Index into @ref MeasEngineSet_Olympus_t.electrodeFreqArray for which
                                                          settings to use for this set of measurements.
                                                          Must be less than @ref MeasEngineSet_Olympus_t.electrodeFreqArrayCount */
} MeasEngineSet_Olympus_t;


/** Context structure for Olympus's MeasEngine */
typedef struct MeasEngine_Olympus_t
{
    MeasEngineStatus_t              status;             /**< Current status of the measurement engine */
    size_t                          descriptorIndex;    /**< Index of current descriptor. This is manually managed by MeasEngine_Olympus based on number of interrupt calls. */

    // Active measurement-related values
    MeasEngineCallback_Olympus_t    measCallback;       /**< The callback function for the active measurement set */
    void *                          callbackContext;    /**< The context for the callback of the active measurement set */
} MeasEngine_Olympus_t;




/** Initialize the Olympus MeasMachine context structure
 *  @param context A pointer to uninitialized memory used for the MeasEngine's context
 *  @param regFileData A pointer to data used to initialize waveform and filter state machines.
 *  @return True if success, otherwise false.
 */
bool MeasEngine_Olympus_Init( MeasEngine_Olympus_t *context, const Olympus_WFandDecimationData_t *regFileData );

/** Initialize the Olympus Filter and Waveform controls and data
 *  Requires ADC clock switch to and from IPS clock
 *  @param regFileData A pointer to data used to initialize waveform and filter state machines.
 */
void MeasEngine_Olympus_SetupFilterAndWaveform( const Olympus_WFandDecimationData_t *regFileData );

/** Initialize the Olympus Filter and Waveform controls only (not the waveform or filter element data)
 *  Does not require ADC clock switch to and from IPS clock
 *  @param regFileData A pointer to data used to initialize waveform and filter state machines.
 */
void MeasEngine_Olympus_SetupFilterAndWaveformConfig( const Olympus_WFandDecimationData_t *regFileData );

/** Initialize the Olympus Filter and Waveform element data only (not the controls).
 *  Requires ADC clock switch to and from IPS clock
 *  @param regFileData A pointer to data used to initialize waveform and filter state machines.
 */
void MeasEngine_Olympus_SetupFilterAndWaveformData( const Olympus_WFandDecimationData_t *regFileData );

/** Initialize the Olympus LFSR registers
 *  @param lfsrData A pointer to data used to initialize the LFSR registers.
 */
void MeasEngine_Olympus_SetupLFSR( const Olympus_LFSRData_t *lfsrData );

/** Change Frame Electrode Extension settings for next measurement
 *  @param frameSettings Settings to be put into FEEC and FEEM in the Waveform Config register
 */
void MeasEngine_Olympus_UpdateFrameElectrodeExtension( Olympus_FrameElectrodeExtensionUnion_t frameSettings );

/** Start a set of measurements
 *  @param context A pointer to an initialized context structure
 *  @param measSet A pointer to a measurement set structure that contains measurements to run.
 *  @return @ref MeasEngineStatus_Measuring if measurement successfully started.
 */
MeasEngineStatus_t StartMeasSet_Olympus(
    MeasEngine_Olympus_t *context,
    const MeasEngineSet_Olympus_t *measSet
    );

/** Stop a measurement in progress
 *  If this returns @ref MeasEngineStatus_Stopping, make subsequent calls to @ref GetMeasStatus_Olympus
 *  until the status of @ref MeasEngineStatus_Inactive is returned.
 *  @param context A pointer to an initialized context structure, specific to a meas engine type
 *  @return @ref MeasEngineStatus_Inactive if measurement successfully stopped.
 *      @ref MeasEngineStatus_Stopping if the MeasEngine is in the process of stopping.
 */
MeasEngineStatus_t StopMeasSet_Olympus(
    MeasEngine_Olympus_t *context
    );

/** Get current status of the Meas Engine
 *  @param context A pointer to an initialized context structure
 *  @return @ref MeasEngineStatus_t current status of the Meas Engine.
 */
MeasEngineStatus_t GetMeasStatus_Olympus(
    MeasEngine_Olympus_t *context
    );


/** An interface providing the Olympus implementation of MeasEngine
 *  @note This is primarily used to check that the implemenation
 *  is correct. If used in code, debugability may be impacted due
 *  to the use of function pointers
 */
extern MeasEngineInterface MeasEngineInterface_Olympus;


/** Olympus ISR handler for MeasMachine */
void MeasEngine_Olympus_ISR(void);

/**
 * Put Olympus electrodes into the idle grounded state used after measurements.
 * This can be reused by power-management/shutdown flows that need the same
 * known-safe electrode state.
 */
void MeasEngine_Olympus_SetupElectrodesForIdle(void);

#endif //_MEAS_MACHINE__OLYMPUS_H_
