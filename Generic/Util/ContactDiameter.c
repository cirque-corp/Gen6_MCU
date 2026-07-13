
#if (XYF_CALC_EXT_CONTACT_DIAMETERS == 1)

#include "ContactDiameter.h"
#include "IntegerDivide.h"

#if (CONTACTS_USE_DIMENSIONS == 1)
#include "GraduatedAverage.h"
static const GraduatedAverage_t GraduatedScale = {
    .levels = {
        // "grade" is compared to FTrack count
        [0] = {.grade = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_0_FINDEX_MAX,.algorithm = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_0_ALGORITHM }, // Passthru until after PalmSettle to not change palm curtain size check
        [1] = {.grade = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_1_FINDEX_MAX,.algorithm = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_1_ALGORITHM },
        [2] = {.grade = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_2_FINDEX_MAX,.algorithm = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_2_ALGORITHM },
        [3] = {.grade = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_3_FINDEX_MAX,.algorithm = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_3_ALGORITHM },
        [4] = {.grade = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_4_FINDEX_MAX,.algorithm = XYF_CONTACT_SIZE_AVG_GRADE_LEVEL_4_ALGORITHM },
    }
};
#endif

#define RAW_VALUE_AT(x, y) (xyfData->ImageData[((y) * xyfData->NUM_X_I) + (x)])
#define SCALED_VALUE_AT(x, y) ((RAW_VALUE_AT(x, y)) * MULTIPLIER)

#define MAX_CELLS_PER_DIRECTION (1 + 2 * SURROUNDING_CELLS_TO_CHECK) // Center plus surrounding cells
#define MAX_SHIFT_AMOUNT MAX( MULTIPLIER_SHIFT, RESULT_SHIFT )
#define MAX_ACCUM_VALUE ((INT16_MAX * MAX_CELLS_PER_DIRECTION) << MAX_SHIFT_AMOUNT)

#if (MAX_ACCUM_VALUE < INT32_MAX)
    typedef int32_t holdingInt_t;
    #define INT_DIVIDE(dividend, divisor) Int32Divide((dividend), (divisor))
#else
    typedef int64_t holdingInt_t;
    #define INT_DIVIDE(dividend, divisor) Int64Divide((dividend), (divisor))
#endif

static void CalcContactDiameter(LegacyXYF_t * xyfData, size_t contact)
{
    int16_t minX, maxX, minY, maxY;
    minX = (xyfData->FIndexX[contact] - SURROUNDING_CELLS_TO_CHECK) < 0 ?
        0 : xyfData->FIndexX[contact] - SURROUNDING_CELLS_TO_CHECK;
    maxX = (xyfData->FIndexX[contact] + SURROUNDING_CELLS_TO_CHECK) >= xyfData->NUM_X_I ?
        (int16_t)(xyfData->NUM_X_I - 1) : xyfData->FIndexX[contact] + SURROUNDING_CELLS_TO_CHECK;
    minY = (xyfData->FIndexY[contact] - SURROUNDING_CELLS_TO_CHECK) < 0 ?
        0 : xyfData->FIndexY[contact] - SURROUNDING_CELLS_TO_CHECK;
    maxY = (xyfData->FIndexY[contact] + SURROUNDING_CELLS_TO_CHECK) >= xyfData->NUM_Y_I ?
        (int16_t)(xyfData->NUM_Y_I - 1) : xyfData->FIndexY[contact] + SURROUNDING_CELLS_TO_CHECK;

    int16_t centerX = xyfData->FIndexX[contact];
    int16_t centerY = xyfData->FIndexY[contact];
    int16_t centerVal = RAW_VALUE_AT(centerX, centerY);
    int32_t edgeCompareVal = centerVal * LOW_EDGE_MULTIPLIER;

#if (CONTACTS_USE_DIMENSIONS == 1)
    AvgAlgorithm_t AvgAlgorithm = DetermineAlgorithm(&GraduatedScale, (uint8_t)xyfData->FTrack[contact]);
#endif

    //------

    holdingInt_t pixelCountX = centerVal << MULTIPLIER_SHIFT;
    holdingInt_t subPixelCountX = 0;

    for (int16_t x = centerX - 1; x >= minX; --x)
    {
        // Skip cell if it isn't in this contact's grid array
        if ((((Grid_t**)xyfData->Grid)[XYF_F0 + contact][x] & ((Grid_t)1 << centerY)) == 0) break;

        int32_t scaledValue = SCALED_VALUE_AT(x, centerY);

        if (scaledValue < edgeCompareVal)
        {
            subPixelCountX += scaledValue + (LB_FIT_COEF_1 * MULTIPLIER);
            break;
        }

        pixelCountX += scaledValue;
    }

    for (int16_t x = centerX + 1; x <= maxX; ++x)
    {
        // Skip cell if it isn't in this contact's grid array
        if ((((Grid_t**)xyfData->Grid)[XYF_F0 + contact][x] & ((Grid_t)1 << centerY)) == 0) break;

        int32_t scaledValue = SCALED_VALUE_AT(x, centerY);

        if (scaledValue < edgeCompareVal)
        {
            subPixelCountX += scaledValue + (LB_FIT_COEF_1 * MULTIPLIER);
            break;
        }

        pixelCountX += scaledValue;
    }

#if (RESULT_SHIFT > MULTIPLIER_SHIFT)
    // Shift result to at least that of the result
    pixelCountX <<= (RESULT_SHIFT - MULTIPLIER_SHIFT);
    subPixelCountX <<= (RESULT_SHIFT - MULTIPLIER_SHIFT);
#endif

    pixelCountX = INT_DIVIDE(pixelCountX, centerVal);
    pixelCountX += INT_DIVIDE(subPixelCountX, (centerVal + LB_FIT_COEF_2));

#if (MULTIPLIER_SHIFT > RESULT_SHIFT)
    // Reduce value down to result's shift amount
    pixelCountX += 1 << (MULTIPLIER_SHIFT - RESULT_SHIFT - 1); // For correct rounding
    pixelCountX >>= (MULTIPLIER_SHIFT - RESULT_SHIFT);
#endif

    //------

    holdingInt_t pixelCountY = centerVal << MULTIPLIER_SHIFT;
    holdingInt_t subPixelCountY = 0;

    for (int16_t y = centerY - 1; y >= minY; --y)
    {
        // Skip cell if it isn't in this contact's grid array
        if ((((Grid_t**)xyfData->Grid)[XYF_F0 + contact][centerX] & ((Grid_t)1 << y)) == 0) break;

        int32_t scaledValue = SCALED_VALUE_AT(centerX, y);

        if (scaledValue < edgeCompareVal)
        {
            subPixelCountY += scaledValue + (LB_FIT_COEF_1 * MULTIPLIER);
            break;
        }

        pixelCountY += scaledValue;
    }

    for (int16_t y = centerY + 1; y <= maxY; ++y)
    {
        // Skip cell if it isn't in this contact's grid array
        if ((((Grid_t**)xyfData->Grid)[XYF_F0 + contact][centerX] & ((Grid_t)1 << y)) == 0) break;

        int32_t scaledValue = SCALED_VALUE_AT(centerX, y);

        if (scaledValue < edgeCompareVal)
        {
            subPixelCountY += scaledValue + (LB_FIT_COEF_1 * MULTIPLIER);
            break;
        }

        pixelCountY += scaledValue;
    }

#if (RESULT_SHIFT > MULTIPLIER_SHIFT)
    // Shift result to at least that of the result
    pixelCountY <<= (RESULT_SHIFT - MULTIPLIER_SHIFT);
    subPixelCountY <<= (RESULT_SHIFT - MULTIPLIER_SHIFT);
#endif

    pixelCountY = INT_DIVIDE(pixelCountY, centerVal);
    pixelCountY += INT_DIVIDE(subPixelCountY, (centerVal + LB_FIT_COEF_2));

#if (MULTIPLIER_SHIFT > RESULT_SHIFT)
    // Reduce value down to result's shift amount
    pixelCountY += 1 << (MULTIPLIER_SHIFT - RESULT_SHIFT - 1); // For correct rounding
    pixelCountY >>= (MULTIPLIER_SHIFT - RESULT_SHIFT);
#endif

    xyfData->ContactCellsX_Q3[contact] = TruncateToUint8(pixelCountX);
    xyfData->ContactCellsY_Q3[contact] = TruncateToUint8(pixelCountY);

#if (CONTACTS_USE_DIMENSIONS == 1)
    int16_t xAvg = GraduatedAverage_UsingAlgorithm(AvgAlgorithm, xyfData->ContactWidth_Q3[contact], (uint16_t)pixelCountX);
    int16_t yAvg = GraduatedAverage_UsingAlgorithm(AvgAlgorithm, xyfData->ContactHeight_Q3[contact], (uint16_t)pixelCountY);
    xyfData->ContactWidth_Q3[contact] = TruncateToUint8(xAvg);
    xyfData->ContactHeight_Q3[contact] = TruncateToUint8(yAvg);
#else
    xyfData->MaxContactLength_Q3[contact] = (pixelCountX > pixelCountY) ? pixelCountX : pixelCountY;
#endif //(CONTACTS_USE_DIMENSIONS == 1)
}

#endif // XYF_CALC_EXT_CONTACT_DIAMETERS == 1
