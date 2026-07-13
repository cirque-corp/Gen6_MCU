#ifdef __cplusplus
extern "C" {
#endif

#ifndef __OBJECTDETECT_H__
/** @cond GUARD_MACRO */
#define __OBJECTDETECT_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#ifndef OBJECTDETECT_NUM_ELEMENTS_X
/** A macro that defines objectdetect Number elements X coordinate */
#define OBJECTDETECT_NUM_ELEMENTS_X	(1)
#endif

#ifndef OBJECTDETECT_NUM_ELEMENTS_Y
/** A macro that defines objectdetect Number elements Y coordinate */
#define OBJECTDETECT_NUM_ELEMENTS_Y	(0)
#endif

#if ((OBJECT_DETECT_FEATURE == 1) && (OBJECTDETECT_NUM_ELEMENTS_X == 0) && (OBJECTDETECT_NUM_ELEMENTS_Y == 0))
	#error ERROR - OBJECTDETECT_NUM_ELEMENTS_X and OBJECTDETECT_NUM_ELEMENTS_Y both zero.
#endif

/** A ObjectDetect ro data t. */
#pragma pack(1)
typedef struct ObjectDetectROData_t
{
    uint8_t numElementsX;   /**< Number of elements x coordinates */
    uint8_t numElementsY;   /**< Number of elements y coordinates */
    uint8_t	reserved[2]; 	/**< Reserved for byte alignment */

} ObjectDetectROData_t;

/** A ObjectDetect rw data t. */
typedef struct ObjectDetectRWData_t
{
    uint16_t signalThresholdX;  /**< The object signal threshold x coordinate */
    uint16_t signalThresholdY;  /**< The object signal threshold y coordinate */
    uint16_t calAdjustScalerX;  /**< The calibration adjust scaler x coordinate */
    uint16_t calAdjustScalerY;  /**< The calibration adjust scaler y coordinate */

} ObjectDetectRWData_t;
#pragma pack()

/** A ObjectDetect non persist data t. */
typedef struct ObjectDetectNonPersistData_t
{
#if (OBJECTDETECT_NUM_ELEMENTS_X > 0)
    int16_t calX[OBJECTDETECT_NUM_ELEMENTS_X];  /**< The calibration x[objectdetect number elements x] */
    int16_t lastPostCalX[OBJECTDETECT_NUM_ELEMENTS_X];  /**< The last post calibration x[objectdetect number elements x] */
#endif
#if (OBJECTDETECT_NUM_ELEMENTS_Y > 0)
    int16_t calY[OBJECTDETECT_NUM_ELEMENTS_Y];  /**< The calibration y[objectdetect number elements y] */
    int16_t lastPostCalY[OBJECTDETECT_NUM_ELEMENTS_Y];  /**< The last post calibration y[objectdetect number elements y] */
#endif
} ObjectDetectNonPersistData_t;


/** A ObjectDetect data stucture. */
typedef struct ObjectDetectData_t
{
    const ObjectDetectROData_t* pRO; /**< (Immutable) information describing the ro */
    ObjectDetectRWData_t* pRW;   /**< Information describing the rw */
    ObjectDetectNonPersistData_t* pNP;   /**< Information describing the non persist */

} ObjectDetectData_t;

/**
 * Object detect initialize.
 *
 * @param [in,out] pData If non-null, information describing the object detect.
 */
void ObjectDetect_Init(ObjectDetectData_t* pData);

/**
 * Object detect reset.
 *
 * @param [in,out] pData  If non-null, information describing the object detect.
 * @param [in,out] pMeasDataX If non-null, the object detect x measurement data.
 * @param [in,out] pMeasDataY If non-null, the object detect y measurement data.
 */
void ObjectDetect_Reset(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY);

/**
 * Object detect global offset adjust.
 *
 * @param [in,out] pData  If non-null, information describing the object detect.
 * @param [in,out] pMeasDataX If non-null, the object detect x measurement data.
 * @param [in,out] pMeasDataY If non-null, the object detect y measurement data.
 */
void ObjectDetect_GlobalOffsetAdjust(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY);

/**
 * Object detect update calibration.
 *
 * @param [in,out] pData  If non-null, information describing the object detect.
 * @param [in,out] pMeasDataX If non-null, the object detect x measurement data.
 * @param [in,out] pMeasDataY If non-null, the object detect y measurement data.
 * @param          signalMapX        The signal map x coordinate.
 * @param          signalMapY        The signal map y coordinate.
 */
void ObjectDetect_UpdateCalibration(ObjectDetectData_t* pData,
    int16_t* pMeasDataX, int16_t* pMeasDataY,
    uint32_t signalMapX, uint16_t signalMapY);

/**
 * Object detect apply calibration.
 *
 * @param [in,out] pData  If non-null, information describing the object detect.
 * @param [in,out] pMeasDataX If non-null, the object detect x measurement data.
 * @param [in,out] pMeasDataY If non-null, the object detect y measurement data.
 */
void ObjectDetect_ApplyCalibration(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY);

/**
 * Object detect is object detected.
 *
 * @param [in,out] pData  If non-null, information describing the object detect.
 * @param [in,out] pMeasDataX If non-null, the object detect x measurement data.
 * @param [in,out] pMeasDataY If non-null, the object detect y measurement data.
 *
 * @returns True if it succeeds, false if it fails.
 */
#if (REAL_HW == 1)
__attribute__((always_inline))
#endif
inline bool ObjectDetect_IsObjectDetected(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY)
{
#if (OBJECTDETECT_NUM_ELEMENTS_X > 0 && OBJECTDETECT_NUM_ELEMENTS_Y > 0)
	return	(*pMeasDataX > pData->pRW->signalThresholdX) &&	(*pMeasDataY > pData->pRW->signalThresholdY);

#elif (OBJECTDETECT_NUM_ELEMENTS_X > 0 )
	(void)pMeasDataY;
	return (*pMeasDataX > pData->pRW->signalThresholdX);

#elif (OBJECTDETECT_NUM_ELEMENTS_Y > 0 )
	(void)pMeasDataX;
	return (*pMeasDataY > pData->pRW->signalThresholdY);

#else
	return false;
#endif
}

/**
 * Object detect pre process raw results.
 * This function is to be implemented per project (typically in ProjectConfig.c) to allow
 * any required in-place reorganization/modification of the raw object detect measurement results. 
 * The other object detect functions expect pointers to in-order X and Y results.
 * Ex: Raw x0,x1,x2,x4,x8,x9,x3,y0,y1,y2,x5,x6,x7 reorganized to x0,x1,x2,x3,x4,x5,x6,x7,x8,x9, y0,y1,y2...
 * The inbound data pointer may not point to the start of the object detect results. (Typically it points
 * to the start of frame results). As such, the per-project implementation should know where the inbound 
 * pointer points and where the object detect results are relative to the inbound pointer.
 *
 * @param [in,out] pData        If non-null, in -> the raw results, out -> the reorganized results
 * @param [in,out] pRawMeasData If non-null, information describing the raw meas.
 */
void ObjectDetect_PreProcessRawResults(ObjectDetectData_t* pData, int16_t* pRawMeasData);

#endif //__OBJECTDETECT_H__

#ifdef __cplusplus
}
#endif

