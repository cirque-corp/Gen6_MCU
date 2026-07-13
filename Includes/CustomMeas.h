/**
 ******************************************************************************
 * @file    CustomMeas.h
 * @brief   This file contains the declaration of the CustomMeas measurement task
 *
 * @date    2019-10-01
 * @copyright (C) 2019 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup CustomMeasMeasurementTaskGeneric CustomMeas Measurement Task (Generic)
 * @brief CustomMeas Measurement Task (Generic)
 * @{
 */
 
#ifndef __CUSTOMMEAS_H__
/** @cond GUARD_MACRO */
#define __CUSTOMMEAS_H__    /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

/** A macro that defines custommeas persist key header */
#define CUSTOMMEAS_PERSIST_KEY_HEADER (0xACDC)

/** A macro that defines custommeas persist Command */
#define CUSTOMMEAS_PERSIST_CMD (0x01)
/** A macro that defines custommeas persist reset Command */
#define CUSTOMMEAS_PERSIST_RESET_CMD (0xA8)

/** A macro that defines custommeas restore Command */
#define CUSTOMMEAS_RESTORE_CMD (0x01)

/** A macro that defines custommeas persist restore success */
#define CUSTOMMEAS_PERSIST_RESTORE_SUCCESS (0x00)
/** A macro that defines custommeas persist restore fail */
#define CUSTOMMEAS_PERSIST_RESTORE_FAIL (0xFE)

#pragma pack(1)
/**
 * CustomMeasPersistKey_t
 *
 * @brief Custom meas persist key
 */
typedef struct
{
    uint16_t header;    /**< The header */
    uint16_t version;   /**< The version */

} CustomMeasPersistKey_t;

/**
 * CustomMeasConfig_t
 *
 * @brief Custom meas configuration.
 */
typedef struct
{
	uint8_t Enable;				/**< The enable */
    uint16_t msFrameTime;   	/**< The milliseconds frame time */
    uint8_t Persist;			/**< The persist */
    uint8_t Restore;			/**< The restore */
    uint8_t POR_Enable;			/**< The por enable */
    uint8_t LowPowerMode;		/**< The low power mode */

} CustomMeasConfig_t;
#pragma pack()

/** @brief Values that represent Custom meas states. */
typedef enum
{
    CustomMeasState_Idle,  /**< An enum constant representing Custom meas state idle option */
    CustomMeasState_Active, /**< An enum constant representing Custom meas state active option */
	CustomMeasState_FrameComplete, /**< An enum constant representing Custom meas state frame complete option */

} CustomMeasStates;

/**
 * CustomMeasInfo_t
 *
 * @brief Custom meas info forward declaration.
 */
typedef struct CustomMeasInfo_t CustomMeasInfo_t;

/**
 * CustomMeasTaskInfo_t
 *
 * @brief Custom meas task info forward declaration.
 */
typedef struct CustomMeasTaskInfo_t CustomMeasTaskInfo_t;

/**
 * @fn void CustomMeas_Init( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );
 *
 * @brief CustomMeas initialization.
 *
 * @param [in,out] pCustomMeasTaskInfo Pointer to the CustomMeas task info.
 */
void CustomMeas_Init( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn void CustomMeas_Restore( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );
 *
 * @brief CustomMeas Restore configuration from persistent storage.
 *
 * @param [in,out] pCustomMeasTaskInfo Pointer to the CustomMeas task info.
 */
void CustomMeas_Restore( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn void CustomMeas_TaskProcess( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );
 *
 * @brief CustomMeas task processing
 *
 * @param [in,out] pCustomMeasTaskInfo Pointer to the CustomMeas task info.
 */
void CustomMeas_TaskProcess( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn void CustomMeas_StartFrame( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );
 *
 * @brief CustomMeas tracking start frame.
 *
 * @param [in,out] pCustomMeasTaskInfo Pointer to the CustomMeas task info.
 *
 * @return true if it succeeds, false if it fails.
 */
bool CustomMeas_StartFrame( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn bool CustomMeas_IsFrameComplete( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );
 *
 * @brief CustomMeas tracking is frame complete.
 *
 * @param [in,out] pCustomMeasTaskInfo Pointer to the CustomMeas task info.
 *
 * @return true if it succeeds, false if it fails.
 */
bool CustomMeas_IsFrameComplete( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn bool CustomMeas_IsIdle( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );
 *
 * @brief check if CustomMeas is idle.
 *
 * @param [in,out] pCustomMeasTaskInfo Pointer to the CustomMeas task info.
 *
 * @return true if it succeeds, false if it fails.
 */
bool CustomMeas_IsIdle( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn void CustomMeas_ProcessFrame( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );
 *
 * @brief CustomMeas process frame.
 *
 * @param [in,out] pCustomMeasTaskInfo Pointer to the CustomMeas task info. 
 *  
 */ 
void CustomMeas_ProcessFrame( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

#endif // __CUSTOMMEAS_H__

#ifdef __cplusplus
}
#endif

/**
 * @}
 */

