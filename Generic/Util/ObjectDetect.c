
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "ObjectDetect.h"

#include "DebugGPIO.h"

#if (OBJECT_DETECT_FEATURE == 1)

void ObjectDetect_Init(ObjectDetectData_t* pData)
{
    memset(pData->pNP, 0, sizeof(ObjectDetectNonPersistData_t));
}

void ObjectDetect_Reset(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY)
{
#if (OBJECTDETECT_NUM_ELEMENTS_X == 0)
	(void)pMeasDataX;
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_Y == 0)
	(void)pMeasDataY;
#endif

	// reset object detect references to inbound values
#if (OBJECTDETECT_NUM_ELEMENTS_X > 0 )
	for (size_t x = 0; x < pData->pRO->numElementsX; ++x)
	{
		pData->pNP->calX[x] = pMeasDataX[x];
	}
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_Y > 0 )
    for (size_t y = 0; y < pData->pRO->numElementsY; ++y)
    {
        pData->pNP->calY[y] = pMeasDataY[y];
    }
#endif
}

void ObjectDetect_GlobalOffsetAdjust(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY)
{
#if (OBJECTDETECT_NUM_ELEMENTS_X == 0)
	(void)pMeasDataX;
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_Y == 0)
	(void)pMeasDataY;
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_X > 0 )
    // object detect reference X offset
    for (size_t x = 0; x < pData->pRO->numElementsX; ++x)
    {
        pData->pNP->calX[x] += pMeasDataX[x] - (pData->pNP->calX[x] + pData->pNP->lastPostCalX[x]);
    }
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_Y > 0 )
    // object detect reference Y offsets
    for (size_t y = 0; y < pData->pRO->numElementsY; ++y)
    {
        pData->pNP->calY[y] += pMeasDataY[y] - (pData->pNP->calY[y] + pData->pNP->lastPostCalY[y]);
    }
#endif

}

void ObjectDetect_UpdateCalibration(ObjectDetectData_t* pData,
	int16_t* pMeasDataX, int16_t* pMeasDataY,
	uint32_t signalMapX, uint16_t signalMapY)
{
#if (OBJECTDETECT_NUM_ELEMENTS_X == 0)
	(void)pMeasDataX;
	(void)signalMapX;
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_Y == 0)
	(void)pMeasDataY;
	(void)signalMapY;
#endif

    // update object detect references
#if (OBJECTDETECT_NUM_ELEMENTS_X > 0 )
    for (size_t x = 0; x < pData->pRO->numElementsX; ++x)
    {
        pData->pNP->lastPostCalX[x] = pMeasDataX[x];

        if ((signalMapX & (1 << (pData->pRO->numElementsX - 1 - x))) == 0)
            pData->pNP->calX[x] += pMeasDataX[x] * pData->pRW->calAdjustScalerX / 256;
    }
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_Y > 0 )
    for (size_t y = 0; y < pData->pRO->numElementsY; ++y)
    {
        pData->pNP->lastPostCalY[y] = pMeasDataY[y];

        if ((signalMapY & (1 << y)) == 0)
            pData->pNP->calY[y] += pMeasDataY[y] * pData->pRW->calAdjustScalerY / 256;
    }
#endif
}

void ObjectDetect_ApplyCalibration(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY)
{
#if (OBJECTDETECT_NUM_ELEMENTS_X == 0)
	(void)pMeasDataX;
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_Y == 0)
	(void)pMeasDataY;
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_X > 0 )
    for (size_t x = 0; x < pData->pRO->numElementsX; ++x)
    {
        pMeasDataX[x] -= pData->pNP->calX[x];
    }
#endif

#if (OBJECTDETECT_NUM_ELEMENTS_Y > 0 )
    for (size_t y = 0; y < pData->pRO->numElementsY; ++y)
    {
        pMeasDataY[y] -= pData->pNP->calY[y];
    }
#endif
}

#else // not OBJECT_DETECT_FEATURE
void ObjectDetect_Init(ObjectDetectData_t* pData){
    (void)pData;
}
void ObjectDetect_Reset(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY){
    (void)pData;
    (void)pMeasDataX;
    (void)pMeasDataY;
}
void ObjectDetect_GlobalOffsetAdjust(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY){
    (void)pData;
    (void)pMeasDataX;
    (void)pMeasDataY;
}
void ObjectDetect_UpdateCalibration(ObjectDetectData_t* pData,	int16_t* pMeasDataX, int16_t* pMeasDataY, uint32_t signalMapX, uint16_t signalMapY){
    (void)pData;
    (void)pMeasDataX;
    (void)pMeasDataY;
    (void)signalMapX;
    (void)signalMapY;
}
void ObjectDetect_ApplyCalibration(ObjectDetectData_t* pData, int16_t* pMeasDataX, int16_t* pMeasDataY){
    (void)pData;
    (void)pMeasDataX;
    (void)pMeasDataY;
}
#endif // OBJECT_DETECT_FEATURE

__attribute__((weak)) void ObjectDetect_PreProcessRawResults(ObjectDetectData_t* pData, int16_t* pRawMeasData)
{
    (void)pData;
    (void)pRawMeasData;
}

