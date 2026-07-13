/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PLUGIN_COMP_AND_CORRECTION_H__
/** @cond GUARD_MACRO */
#define __PLUGIN_COMP_AND_CORRECTION_H__ /**< Guard macro */
/** @endcond */

#include "Plugin.h"
#include "Config_Plugin_CompAndCorrection.h"
#include "NFCDetect.h"

#if (COMP_AND_CORRECTION__ONE_COMP_PER_FREQ == 1) && !defined(FREQ_COUNT)
	#include "SpiderMeas_AutoGenConfig.h"
	#if (OLYMPUS_TASK_NOISE == 1)
		#define FREQ_COUNT (sizeof(MainPattern_EFSettings) / sizeof(MainPattern_EFSettings[0]))
	#else
		#define FREQ_COUNT 1
	#endif
#endif // !defined(FREQ_COUNT)

/** Holds data needed to operate the various compensation algorithms */
typedef struct CompData_t
{
    Config_Plugin_Comp_RO_t const   *roConfig;  /**< A pointer to the Read-only config */
    Config_Plugin_Comp_RW_t         *rwConfig;  /**< A pointer to the Read-write config */
    
#if (COMP_AND_CORRECTION__ONE_COMP_PER_FREQ == 1)
    int16_t     *compMatrices[FREQ_COUNT * 2];  /**< An array of pointers to the current and pending comp matrices */
#else
    int16_t     *compMatrices[1];               /**< A pointer to the current comp matrix */
#endif
    osPoolId    memoryPool;                     /**< DataPool that compMatrix buffer belongs to */

    NFCDetectData   *pNFCDetectData;            /**< Pointer to the NFCDetect data*/

    uint8_t     xCount;                         /**< The X dimension of the frame buffers being used */
    uint8_t     yCount;                         /**< The Y dimension of the frame buffers being used */

    uint16_t    backgroundCompCounter;          /**< Background Comp */

    uint8_t     frequencyProfileCount;          /**< Total number of ADC configs being used */



    uint8_t     requestedProfileComp;           /**< A bit-mask indicating which frequency profiles are still needed for a full comp */
#if (COMP_AND_CORRECTION__ONE_COMP_PER_FREQ == 0)
    uint8_t     nonNoisyFrequencies;            /**< A bit-mask recording whether or not a frequency was noisy the last time a comp image was processed */
    uint8_t     baseCompProfileIndex;           /**< The frequency index to be used to finish creating a new comp */
    uint8_t     profileIndexUsedInComp;         /**< The frequency index that was used when comp was recorded */
#endif

    uint8_t     signalSignAccumCounter;         /**< Signal Sign Comp */
    int16_t     signalSignAccum;				/**< Signal Sign Accumulator */

    uint16_t    badCongruenceCounter;           /**< A count of how many congruence numbers in a row have been beyond the limit. */
#if (COMP_AND_CORRECTION__ONE_COMP_PER_FREQ == 1)
    int32_t     compCongruence[FREQ_COUNT];     /**< Congruence values for current comp matrices */
#else
    int32_t     compCongruence[1];              /**< Congruence value for current comp matrix */
#endif // (COMP_AND_CORRECTION__ONE_COMP_PER_FREQ == 1)
    int32_t 	sampleCongruence;				/**< Congruence value for current sample matrix */
    
    int16_t     cumulativeOffsetCorrection;     /**< Current offset correction value */
    uint16_t    offsetCorrectionUpdateCounter;  /**< Current offset correction counter. When this reaches the config value offsetCorrectionUpdateInterval, correction will be updated. */
    uint16_t    numOffsetElements;				/**< Number of offset elements available for use in correction */

#if (COMP_AND_CORRECTION__ONE_COMP_PER_FREQ == 0)
    int16_t*    electrodeFrequencyOffsets;		/**< Offsets for different frequencies. Average comp values at the
                                                different electrode frequencies (Contains 2x the # of frequencies.
                                                The 2nd half are temporary values while 1st half are active values.) */
#endif
	#if (BORAXDLL_BUILD == 1)
	int16_t*	pFactoryCompMatrix;				/**< A pointer to the current factory calibration matrix */
	#endif //BORAXDLL_BUILD

    #ifdef CAL_2P0_TESTING
    int32_t     badCongruenceSensorPresence;    /**< The bad congruence sensor presence */
    int32_t     negCaptureCorrectionDiff;       /**< The negative capture correction difference */
    int32_t     negCaptureCorrectorTimeoutCount;    /**< Number of negative capture corrector timeouts */
    uint16_t    negCaptureCorrectorCount;       /**< Number of negative capture correctors */
    #endif // CAL_2P0_TESTING

} CompData_t;

/** Structure definition for the Comp and Correction plugin */
typedef struct Plugin_Comp_Ctx_t
{
    Sensor_t                        *sensor;    /**< Sensor structure this was initialized with */

    void        *adcConfigs;                    /**< ADC config pointer from first valid frame request structure */
    void        *calibrationSettings;           /**< Calibration settings from first valid needed to make a frame request */
    



    const PatternGenFuncTable_t *patternFunc;   /**< PatternGen function set */
    PatternGenHandle_t          pattern;        /**< The PatternGen instance handle to use with patternFunc calls */
    
    uint8_t     compRequestsInProgress;         /**< The number of comp frames that are currently being processed */

    osMailQId   processQueue;                   /**< The process queue that frames should be submitted to when completed */

    FrameManager_MeasPreCall_t measPreCallFunc; /**< The measPreCallFunc to use when submitting frame requests */

    CompData_t                      compData;   /**< A structure to hold Comp data */
} Plugin_Comp_Ctx_t;



/** Function set for Compensation and Correction plugin */
extern const Plugin_Functions_t Plugin_CompAndCorrection;


/** Initialize a @ref CompData_t structure 
 *  @param compData A pointer to a @ref CompData_t structure to be initialized. It must have enough space allocated
 *                  to contain the needed electrodeFrequencyOffsets array.
 *  @param configRO A pointer to the Comp read-only config structure
 *  @param frequencyCount The number of frequencies to be used
 *  @param xCount The X dimension of the frame image
 *  @param yCount The Y dimension of the frame image
 *  @param memoryPool The memory pool that future frameBuffer pointers can be returned to.
 *  @param pNFCDetectData A pointer to NFC detect data structure to activate during compensation cycles
 */
void Compensation_Init( CompData_t *compData, const Config_Plugin_Comp_RO_t *configRO, uint8_t frequencyCount, uint8_t xCount, uint8_t yCount, osPoolId memoryPool, NFCDetectData *pNFCDetectData );

/** Reset the state of the Compensation algorithm
 *  @param compData An initialized @ref CompData_t structure
 */
void Compensation_Reset( CompData_t *compData );

/** Process a normal measurement through the compensation algorithms
 *  @param compData An initialized @ref CompData_t structure
 *  @param frameBuffer A pointer to the frame of measurements to process
 *  @param currentFreqIndex The index of the frequency used to generate this frame of measurements
 *  @return If NULL then the frameBuffer was freed or used for a comp, otherwise the modified frameBuffer
 */
int16_t * Compensation_ProcessMeas( CompData_t *compData, int16_t *frameBuffer, size_t currentFreqIndex );

/** Process a measurement that was requested from @ref Compensation_IsCompFrameNeeded
 *  @param compData An initialized @ref CompData_t structure
 *  @param frameBuffer A pointer to the frame of measurements to process
 *  @param currentFreqIndex The index of the frequency used to generate this frame of measurements
 *  @param isNoisy If true, the currentFreqIndex was measured to be noisy
 *  @return If NULL then the frameBuffer was freed or used for a comp, otherwise the modified frameBuffer
 */
int16_t * Compensation_ProcessComp( CompData_t *compData, int16_t *frameBuffer, size_t currentFreqIndex, bool isNoisy );

/** Used to advance internal logic when not doing normal, active measurements
 *  @param compData An initialized @ref CompData_t structure
 */
void Compensation_ProcessIdle( CompData_t *compData );

/** Process Compensation's command register, as modified through the config space
 *  @param compData An initialized @ref CompData_t structure
 */
void Compensation_CheckCommandRegister( CompData_t *compData );

/** Reset the background comp counter. This should be done when actively tracking a finger.
 *  @param compData An initialized @ref CompData_t structure
 */
void Compensation_ResetBackgroundComp( CompData_t *compData );

/** Used to discover if the Compensation algorithms need a particular frame frequency measured
 *  @param compData An initialized @ref CompData_t structure
 *  @param neededFreqIndex A pointer to a value to contain the frequency index needed. Only valid if this function returns true.
 *  @return True if a frame is needed and needed frequency is in needeFreqIndex. False if no frame is needed.
 */
bool Compensation_IsCompFrameNeeded( CompData_t *compData, uint8_t *neededFreqIndex );

/** This should simplify use of Compensation by internally calling Compensation_ProcessMeas, Compensation_ProcessComp, and Compensation_CheckCommandRegister
 *  @param compData An initialized @ref CompData_t structure
 *  @param frameBuffer A pointer to the frame of measurements to process
 *  @param currentFreqIndex The index of the frequency used to generate this frame of measurements
 *  @param isNoisy If true, the currentFreqIndex was measured to be noisy
 *  @return If NULL then the frameBuffer was freed or used for a comp, otherwise the modified frameBuffer
 */
int16_t * Compensation_Process( CompData_t *compData, int16_t *frameBuffer, size_t currentFreqIndex, bool isNoisy );

#endif //__PLUGIN_COMP_AND_CORRECTION_H__


#ifdef __cplusplus
}
#endif
