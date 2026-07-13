#ifndef __NOISE_PROCESSING_OLYMPUS_H__
#define __NOISE_PROCESSING_OLYMPUS_H__

#include "MeasEngine_Olympus.h"
#include "Config_Plugin_NoiseAvoidance.h"

/** Olympus-specific extension to the standard Noise Avoidance @ref Config_Olympus_NoiseAvoidance_NonPersist_t */
typedef struct Config_Olympus_NoiseAvoidance_NonPersist_t
{
    Config_Plugin_NoiseAvoidance_NonPersist_t   base;   /**< Base noise data that is common to different AFE implementations of noise */
    MeasEngineSet_Olympus_t             *noiseMeasSet;      /**< A measurement set that will measure all noise profiles */
    uint32_t                            reserved0;          /**< Reserved */
    uint16_t                            reserved1;          /**< Reserved */
} Config_Olympus_NoiseAvoidance_NonPersist_t;

/** Initializes the members of the noise measurement set
 *  @param configRO A pointer to a fully initialized config structure
 *  @param noiseMeasSet Pointer to a measSet to run for noise measurements
 */
void NoiseOlympus_Init( const Config_Plugin_NoiseAvoidance_RO_t *configRO, const MeasEngineSet_Olympus_t *noiseMeasSet );

/** Starts a noise measurement
 *  @param configRO A pointer to a fully initialized config structure
 *  @param measEngine Pointer to a Olympus Meas Engine structure to use in measuring noise
 *  @param measBuffer Pointer to a memory buffer to temporarily hold noise measurement data
 *  @return MeasEngine's return status.
 */
MeasEngineStatus_t NoiseOlympus_StartMeas( const Config_Plugin_NoiseAvoidance_RO_t *configRO, MeasEngine_Olympus_t *measEngine, Noise_TemporaryData_t *measBuffer );

/** Processes noise data to determine best electrode frequency to use.
 *  This must be called after every MeasSet completion. It will also
 *  prepare state variables for the start of the next MeasSet.
 *  @param configRO A pointer to a fully initialized config structure
 *  @return The cleanest electrode configuration index, or 0 if disabled
 */
uint8_t NoiseOlympus_Process( const Config_Plugin_NoiseAvoidance_RO_t *configRO );

#endif //__NOISE_PROCESSING_OLYMPUS_H__
