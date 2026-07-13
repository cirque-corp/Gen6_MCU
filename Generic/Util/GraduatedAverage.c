#include "GraduatedAverage.h"
#include "Utils.h"


uint16_t GraduatedAverage(const GraduatedAverage_t *scale, uint8_t gradeLevel, uint16_t prevAvg, uint16_t newVal)
{
    AvgAlgorithm_t algorithm = DetermineAlgorithm(scale, gradeLevel);

    return GraduatedAverage_UsingAlgorithm(algorithm, prevAvg, newVal);
}

uint16_t GraduatedAverage_UsingAlgorithm(AvgAlgorithm_t algorithm, uint16_t prevAvg, uint16_t newVal)
{
    uint16_t result = newVal;

    switch (algorithm)
    {
    case Passthru:
    case AvgAlgMaxCount:
        break;
    case One_to_Two:
        result = MovingAverage1_2(newVal, prevAvg);
        break;
    case One_to_Four:
        result = MovingAverage1_4(newVal, prevAvg);
        break;
    case One_to_Eight:
        result = MovingAverage1_8(newVal, prevAvg);
        break;
    case One_to_Sixteen:
        result = MovingAverage1_16(newVal, prevAvg);
        break;
    }

    return result;
}

AvgAlgorithm_t DetermineAlgorithm(const GraduatedAverage_t *scale, uint8_t gradeLevel)
{
    uint8_t maxLevels = sizeof(scale->levels) / sizeof(scale->levels[0]);
    AvgAlgorithm_t result = scale->levels[maxLevels - 1].algorithm;

    for (uint8_t i = 0; i < maxLevels; ++i)
    {
        if (gradeLevel <= scale->levels[i].grade)
        {
            result = scale->levels[i].algorithm;
            break;
        }
    }

    return result;
}
