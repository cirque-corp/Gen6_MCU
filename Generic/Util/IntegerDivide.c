#include <stdbool.h>
#include "IntegerDivide.h"

uint64_t Uint64Divide(uint64_t dividend, uint64_t divisor)
{
    uint64_t quotient = dividend / divisor;
    uint64_t remainder = dividend - (quotient * divisor);

    uint64_t halfDivisor_rounded = (divisor / 2) + (divisor & 0x1);

    if (remainder >= halfDivisor_rounded)
    {
        quotient += 1;
    }

    return quotient;
}

int64_t Int64Divide(int64_t dividend, int64_t divisor)
{
    //  In order to round negative numbers, record what inputs are negative,
    //  convert everything to positive numbers, do the math, then apply
    //  the negative sign to the quotient if needed.
    //  0.5 rounds to 1. -0.5 rounds to -1

    bool isDividendNeg = dividend & INT64_MIN ? true : false;
    if (isDividendNeg)
    {
        dividend = -dividend;
    }
    bool isDivisorNeg = divisor & INT64_MIN ? true : false;
    if (isDivisorNeg)
    {
        divisor = -divisor;
    }

    uint64_t unsignedQuotient = Uint64Divide((uint64_t)dividend, (uint64_t)divisor);

    int64_t quotient = (unsignedQuotient > INT64_MAX) ? INT64_MAX : (int64_t)unsignedQuotient;


    if (isDividendNeg ^ isDivisorNeg)
    {
        quotient = -quotient;
    }
    return quotient;
}

uint32_t Uint32Divide(uint32_t dividend, uint32_t divisor)
{
    uint32_t quotient = dividend / divisor;
    uint32_t remainder = dividend - (quotient * divisor);

    uint32_t halfDivisor_rounded = (divisor / 2) + (divisor & 0x1);

    if (remainder >= halfDivisor_rounded)
    {
        quotient += 1;
    }

    return quotient;
}

int32_t Int32Divide(int32_t dividend, int32_t divisor)
{
    //  In order to round negative numbers, record what inputs are negative,
    //  convert everything to positive numbers, do the math, then apply
    //  the negative sign to the quotient if needed.
    //  0.5 rounds to 1. -0.5 rounds to -1

    bool isDividendNeg = dividend & INT32_MIN ? true : false;
    if (isDividendNeg)
    {
        dividend = -dividend;
    }
    bool isDivisorNeg = divisor & INT32_MIN ? true : false;
    if (isDivisorNeg)
    {
        divisor = -divisor;
    }

    uint32_t unsignedQuotient = Uint32Divide((uint32_t)dividend, (uint32_t)divisor);

    int32_t quotient = (unsignedQuotient > INT32_MAX) ? INT32_MAX : (int32_t)unsignedQuotient;


    if (isDividendNeg ^ isDivisorNeg)
    {
        quotient = -quotient;
    }
    return quotient;
}

uint16_t Uint16Divide(uint16_t dividend, uint16_t divisor)
{
    uint16_t quotient = dividend / divisor;
    uint16_t remainder = (uint16_t)(dividend - (quotient * divisor));

    uint16_t halfDivisor_rounded = (divisor / 2) + (divisor & 0x1);

    if (remainder >= halfDivisor_rounded)
    {
        quotient += 1;
    }

    return quotient;
}

int16_t Int16Divide(int16_t dividend, int16_t divisor)
{

    //  In order to round negative numbers, record what inputs are negative,
    //  convert everything to positive numbers, do the math, then apply
    //  the negative sign to the quotient if needed.
    //  0.5 rounds to 1. -0.5 rounds to -1

    bool isDividendNeg = dividend & INT16_MIN ? true : false;
    if (isDividendNeg)
    {
        dividend = -dividend;
    }
    bool isDivisorNeg = divisor & INT16_MIN ? true : false;
    if (isDivisorNeg)
    {
        divisor = -divisor;
    }

    uint16_t unsignedQuotient = Uint16Divide((uint16_t)dividend, (uint16_t)divisor);

    int16_t quotient = (unsignedQuotient > INT16_MAX) ? INT16_MAX : (int16_t)unsignedQuotient;


    if (isDividendNeg ^ isDivisorNeg)
    {
        quotient = -quotient;
    }
    return quotient;
}

uint8_t Uint8Divide(uint8_t dividend, uint8_t divisor)
{
    uint8_t quotient = dividend / divisor;
    uint8_t remainder = (uint8_t)(dividend - (quotient * divisor));

    uint8_t halfDivisor_rounded = (divisor / 2) + (divisor & 0x1);

    if (remainder >= halfDivisor_rounded)
    {
        quotient += 1;
    }

    return quotient;
}

int8_t Int8Divide(int8_t dividend, int8_t divisor)
{

    //  In order to round negative numbers, record what inputs are negative,
    //  convert everything to positive numbers, do the math, then apply
    //  the negative sign to the quotient if needed.
    //  0.5 rounds to 1. -0.5 rounds to -1

    bool isDividendNeg = dividend & INT8_MIN ? true : false;
    if (isDividendNeg)
    {
        dividend = -dividend;
    }
    bool isDivisorNeg = divisor & INT8_MIN ? true : false;
    if (isDivisorNeg)
    {
        divisor = -divisor;
    }

    uint8_t unsignedQuotient = Uint8Divide((uint8_t)dividend, (uint8_t)divisor);

    int8_t quotient = (unsignedQuotient > INT8_MAX) ? INT8_MAX : (int8_t)unsignedQuotient;


    if (isDividendNeg ^ isDivisorNeg)
    {
        quotient = -quotient;
    }
    return quotient;
}
