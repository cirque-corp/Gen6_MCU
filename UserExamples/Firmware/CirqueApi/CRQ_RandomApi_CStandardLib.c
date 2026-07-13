#include "CRQ_RandomApi_CStandardLib.h"

#include <stdlib.h>


uint32_t RandomGetBits_CStandardLib(
    uint8_t     bits
    )
{
    uint32_t    mask = ~((~0U) << bits);

    // RAND_MAX is guaranteed to be at least 0x7FFF
    // If we need more bits, run rand() a couple more
    // times to fill in the remaining needed bits
    if (RAND_MAX < mask)
    {
        uint32_t randNum0 = (uint32_t)rand();
        uint32_t randNum1 = (uint32_t)rand();
        uint32_t randNum2 = (uint32_t)rand();
        return (uint32_t)((randNum0 | ((randNum1 & 0x7FFF) << 15) | ((randNum2 & 0x3) << 30)) & mask);
    }

    uint32_t randNum = (uint32_t)rand();
    return randNum & mask;
}

// This static variable should compile out, but links this example
// with the Cirque API type within the documentation.
static volatile CRQ_RandomGetBits_t pRandomGetBits = RandomGetBits_CStandardLib;
