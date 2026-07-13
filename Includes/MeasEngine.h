/** @file
 *  An interface describing how to perform measurements on an AFE.
 *
 *  The measurement set (measSet) will be AFE-specific and is intended to be a structure
 *  containing all needed data and functions to make and process a set of measurements.
 *
 *  The void pointer values in the function calls are intended to be
 *  implementation-specific and will probably need to be initialized in an
 *  implementation-specific way.
 *
 *  The structure @ref MeasEngineInterface is intended for compile-time checking
 *  and not necessarily for embedded FW use. If this interface changes, it should
 *  cause errors and/or warnings for all components that implement this interface.
 */

#ifndef _MEAS_ENGINE_H_
#define _MEAS_ENGINE_H_

/** Status types for Meas Engines */
typedef enum MeasEngineStatus_t
{
    MeasEngineStatus_Inactive,          /**< Measurement Engine is inactive */
    MeasEngineStatus_Measuring,         /**< Measurement Engine is measuring */
    MeasEngineStatus_Done,              /**< Measurement Engine is done measuring. @note Deprecated */
    MeasEngineStatus_Stopping,          /**< Measurement Engine is processing a stop command */
    MeasEngineStatus_Error,             /**< Measurement Engine is in an error state */
} MeasEngineStatus_t;

/** Interface function to start a set of measurements
 *  @param context A pointer to an initialized context structure, specific to a meas engine type
 *  @param measSet A pointer to a measurement set structure that contains measurements to run, specific to a meas engine type
 *  @return @ref MeasEngineStatus_Measuring if measurement successfully started
 */
typedef MeasEngineStatus_t (*StartMeasSet_Interface)(
    void *context,
    const void *measSet
    );

/** Stop a measurement in progress
 *  If this returns @ref MeasEngineStatus_Stopping, make subsequent calls to @ref GetMeasStatus_Interface
 *  until the status of @ref MeasEngineStatus_Inactive is returned.
 *  @param context A pointer to an initialized context structure, specific to a meas engine type
 *  @return @ref MeasEngineStatus_Inactive if measurement successfully stopped.
 *      @ref MeasEngineStatus_Stopping if the MeasEngine is in the process of stopping.
 */
typedef MeasEngineStatus_t (*StopMeasSet_Interface)(
    void *context
    );

/** Interface function to get current status of the Meas Engine
 *  @param context A pointer to an initialized context structure, specific to a meas engine type
 *  @return @ref MeasEngineStatus_t current status of the Meas Engine
 */
typedef MeasEngineStatus_t (*GetMeasStatus_Interface)(
    void *context
    );


/** A structure defining what is involved in a Meas Engine interface
 *
 *  @note This is primarily used to ensure an implementation of this
 *  interface is complete. If it is used in project code, the ease
 *  of debugability may be lost when going through the function pointer.
 */
typedef struct MeasEngineInterface
{
    StartMeasSet_Interface  StartMeasSet;   /**< Function pointer to start a measurement set */
    StopMeasSet_Interface   StopMeasSet;    /**< Function pointer to stop a measurement set */
    GetMeasStatus_Interface GetMeasStatus;  /**< Function pointer to get measurement status */
} MeasEngineInterface;

#endif //_MEAS_ENGINE_H_
