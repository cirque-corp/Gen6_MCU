/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_PLUGIN_NOISE_AVOIDANCE_H__
/** @cond GUARD_MACRO */
#define __CONFIG_PLUGIN_NOISE_AVOIDANCE_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

#define NOISE_MEAS_PER_FREQUENCY 2  /**< Number of measurements made per frequency, per frame */
#define NOISE_MAX_FREQ_COUNT 4      /**< Max number of ADC configs supported */


/** Schema value */
#define CONFIG_PLUGIN_NOISE_AVOIDANCE_SCHEMA_VALUE    (3)

/** Configuration header init helper */
#define CONFIG_PLUGIN_NOISE_AVOIDANCE_INIT_HEADER(instance, rwData, nonPersistData) \
    .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_NoiseAvoidance, instance, sizeof(Config_Plugin_NoiseAvoidance_RO_t), CONFIG_PLUGIN_NOISE_AVOIDANCE_SCHEMA_VALUE, rwData, nonPersistData)}
    
    
/** Read-only data init helper */
#define CONFIG_PLUGIN_NOISE_AVOIDANCE_INIT_RO(AdcConfigCount, AdcCount) \
    .adcConfigCount = AdcConfigCount, \
    .adcCount = AdcCount 
    
/** Configuration data init helper */
#define CONFIG_PLUGIN_NOISE_AVOIDANCE_INIT_RW(Enable, VolatilityRatio, AveragingShift, AveragingNumerator, SwitchDifference) \
    .enabled = (Enable) ? true : false, \
    .volatilityRatioQ8 = (uint16_t)( VolatilityRatio * (1 << 8) ), \
    .averagingShift = AveragingShift, \
    .averagingNumerator = AveragingNumerator, \
    .switchDifference = SwitchDifference

/** Configuration data default settings */
#define CONFIG_PLUGIN_NOISE_AVOIDANCE_RW_DEFAULT \
    CONFIG_PLUGIN_NOISE_AVOIDANCE_INIT_RW(true, 0.75, 4, 1, 75)

/** Structure for temporarily holding noise measurement data */
typedef struct Noise_TemporaryData_t
{
    int16_t     results[1];                                 /**< Raw noise results. This will typically be of size ADC count * NOISE_MAX_FREQ_COUNT * NOISE_MEAS_PER_FREQUENCY.
                                                                 If a normal frame buffer is allocated and cast to this type, there should be enough room for all raw results. */
} Noise_TemporaryData_t;

#pragma pack(1)
/** structure for core noise evaluation data sent to host side tools */
typedef struct Noise_EvalDataCore_t
{
	uint16_t currentNoiseChannel;   /**< The current noise channel */
	int16_t currentSwitchDifference; /**< The current switch difference */
	uint16_t volatility[NOISE_MAX_FREQ_COUNT];  /**< The volatility[ noise maximum frequency count] */
	uint16_t noiseLevel[NOISE_MAX_FREQ_COUNT];  /**< The noise level[ noise maximum frequency count] */
	uint16_t avgVolatility[NOISE_MAX_FREQ_COUNT];   /**< The average volatility[ noise maximum frequency count] */
	uint16_t avgNoiseLevel[NOISE_MAX_FREQ_COUNT];   /**< The average noise level[ noise maximum frequency count] */
	uint16_t weightedNoise[NOISE_MAX_FREQ_COUNT];   /**< The weighted noise[ noise maximum frequency count] */
} Noise_EvalDataCore_t;

/** structure for full noise evaluation data sent to host side tools */
typedef struct Noise_EvalData_t
{
	Noise_EvalDataCore_t coreData;	/**< The NEvalData_t core data */
	uint16_t sums[NOISE_MAX_FREQ_COUNT * NOISE_MEAS_PER_FREQUENCY]; /**< The sums[ noise maximum frequency count*noise meas per frequency] */
	uint16_t currentLowestNoise;	/**< The current lowest noise */
	uint16_t currentLowestNoiseIndex;   /**< The current lowest noise index */
	uint16_t lastLowestNoise;   /**< The last lowest noise */
	uint16_t lastLowestNoiseIndex;  /**< The last lowest noise index */
	uint16_t packetID;  /**< Identifier for the packet */
	uint16_t reserved[1]; /**< Reserved */
} Noise_EvalData_t;

/** Structure for holding volatile/non-persistent RW values.
  * For different AFEs, this structure may be used as a base with
  * other data following it.
  */
typedef struct {
	Noise_EvalData_t noiseEvalData;						/**< The noise evaluation and processing data */
    Noise_TemporaryData_t   *measBuffer;                /**< Memory pointer to temporary measurement data */

} Config_Plugin_NoiseAvoidance_NonPersist_t;

/** Const data pertaining to a set of Noise Avoidance settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

    uint8_t     adcConfigCount;     /**< Number of EFs / ADC configs to track noise levels of. Must not be larger than @ref NOISE_MAX_FREQ_COUNT */
    uint8_t     adcCount;           /**< The number of active ADCs */
    uint8_t     reserved[2];        /**< 32-bit alignment */
} Config_Plugin_NoiseAvoidance_RO_t;

/** RW data pertaining to a set of Noise Avoidance settings */
typedef struct {
    uint8_t     enabled;            /**< Noise avoidance enable flag */
    uint16_t    volatilityRatioQ8;  /**< A Q8-formatted, 16-bit ratio to weight the volatility measurement, then add it to the average noise to make a switching decision */
    uint8_t     averagingShift;     /**< Used as the averaging denominator, in the form of 2^n.
                                         Must be a value between 1 and 7, inclusively.*/
    uint8_t     averagingNumerator; /**< Numerator of the noise averaging, representing the amount of new signal that is averaged in.
                                         Must be a value between 1 and 255, inclusively.*/
    uint16_t    switchDifference;   /**< The difference between the combined measurement values of current EF and least noisy EF must be in order to switch. */

    uint8_t		reserved;			/**< padding for alignment */
} Config_Plugin_NoiseAvoidance_RW_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_Plugin_NoiseAvoidance_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_Plugin_NoiseAvoidance_RW_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_Plugin_NoiseAvoidance_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */

#endif //__CONFIG_PLUGIN_NOISE_AVOIDANCE_H__


#ifdef __cplusplus
}
#endif
