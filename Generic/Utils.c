#include <stddef.h>
#include "Utils.h"
//#include "CirqueApi.h"	// The Arduino project didn't need this to compile. If this is really needed, talk to Patrick. Delete if not needed.
#include "CRQ_RandomApi.h"


uint32_t Endian_FromBig( const uint32_t value )
{
    if ( Endian_IsBig( ) == true )
    {
        return value;
    }

    return Endian_Swap( value );
}

uint32_t Endian_ToBig( const uint32_t value )
{
    if ( Endian_IsBig( ) == true )
    {
        return value;
    }

    return Endian_Swap( value );
}

uint32_t Endian_FromLittle( const uint32_t value )
{
    if ( Endian_IsBig( ) == false )
    {
        return value;
    }

    return Endian_Swap( value );
}

uint32_t Endian_ToLittle( const uint32_t value )
{
    if ( Endian_IsBig( ) == false )
    {
        return value;
    }

    return Endian_Swap( value );
}

uint32_t Endian_Swap( const uint32_t hostValue )
{
    uint32_t networkValue = 0;
    networkValue |= ( hostValue & 0xFF000000 ) >> 24;
    networkValue |= ( hostValue & 0x00FF0000 ) >> 8;
    networkValue |= ( hostValue & 0x0000FF00 ) << 8;
    networkValue |= ( hostValue & 0x000000FF ) << 24;

    return networkValue;
}

const uint8_t * LE_get_u32(const uint8_t * ptr, uint32_t * u32)
{
    *u32 = (uint32_t)(ptr[3] << 24) | (ptr[2] << 16) | (ptr[1] << 8) | (ptr[0]);
    return ptr + sizeof(uint32_t);
}

const uint8_t * LE_get_u16(const uint8_t * ptr, uint16_t * u16)
{
    *u16 = (uint16_t)((ptr[1] << 8) | (ptr[0]));
    return ptr + sizeof(uint16_t);
}

const uint8_t * LE_get_u8(const uint8_t * ptr, uint8_t * u8)
{
    *u8 = *ptr;
    return ptr + sizeof(uint8_t);
}

uint8_t * LE_set_u32(uint8_t * ptr, uint32_t u32)
{
    *ptr++ = (uint8_t)((u32 >>  0) & 0xFF);
    *ptr++ = (uint8_t)((u32 >>  8) & 0xFF);
    *ptr++ = (uint8_t)((u32 >> 16) & 0xFF);
    *ptr++ = (uint8_t)((u32 >> 24) & 0xFF);
    return ptr;
}

uint8_t * LE_set_u16(uint8_t * ptr, uint16_t u16)
{
    *ptr++ = (uint8_t)((u16 >> 0) & 0xFF);
    *ptr++ = (uint8_t)((u16 >> 8) & 0xFF);
    return ptr;
}

uint8_t * LE_set_u8(uint8_t * ptr, uint8_t u8)
{
    *ptr++ = (u8 >> 0) & 0xFF;
    return ptr;
}



const uint8_t * BE_get_u32(const uint8_t * ptr, uint32_t * u32)
{
    *u32 = (uint32_t)(ptr[0] << 24) | (ptr[1] << 16) | (ptr[2] << 8) | (ptr[3]);
    return ptr + sizeof(uint32_t);
}

const uint8_t * BE_get_u16(const uint8_t * ptr, uint16_t * u16)
{
    *u16 = (uint16_t)((ptr[0] << 8) | (ptr[1]));
    return ptr + sizeof(uint16_t);
}

const uint8_t * BE_get_u8(const uint8_t * ptr, uint8_t * u8)
{
    *u8 = *ptr;
    return ptr + sizeof(uint8_t);
}

uint8_t * BE_set_u32(uint8_t * ptr, uint32_t u32)
{
    *ptr++ = (uint8_t)((u32 >> 24) & 0xFF);
    *ptr++ = (uint8_t)((u32 >> 16) & 0xFF);
    *ptr++ = (uint8_t)((u32 >>  8) & 0xFF);
    *ptr++ = (uint8_t)((u32 >>  0) & 0xFF);
    return ptr;
}

uint8_t * BE_set_u16(uint8_t * ptr, uint16_t u16)
{
    *ptr++ = (uint8_t)((u16 >> 8) & 0xFF);
    *ptr++ = (uint8_t)((u16 >> 0) & 0xFF);
    return ptr;
}

uint8_t * BE_set_u8(uint8_t * ptr, uint8_t u8)
{
    *ptr++ = (u8 >> 0) & 0xFF;
    return ptr;
}


void InsertLinkAtEnd(LinkedList_t *linkHead, LinkedList_t *newLink)
{
    // Get to the last element
    for (; linkHead->forward != NULL; linkHead = linkHead->forward);

    InsertLinkAfter(linkHead, newLink);
}

void InsertLinkAfter(LinkedList_t *existingLink, LinkedList_t *newLink)
{
    if ((newLink->forward = existingLink->forward) != NULL)
    {
        newLink->forward->backward = newLink;
    }

    newLink->backward = existingLink;
    existingLink->forward = newLink;
}

void InsertLinkBefore(LinkedList_t *existingLink, LinkedList_t *newLink)
{
    if ((newLink->backward = existingLink->backward) != NULL)
    {
        newLink->backward->forward = newLink;
    }

    newLink->forward = existingLink;
    existingLink->backward = newLink;
}

LinkedList_t * RemoveLink(LinkedList_t * linkToRemove)
{
    if (linkToRemove->forward != NULL)
    {
        linkToRemove->forward->backward = linkToRemove->backward;
    }

    if (linkToRemove->backward != NULL)
    {
        linkToRemove->backward->forward = linkToRemove->forward;
    }

    linkToRemove->forward = NULL;
    linkToRemove->backward = NULL;

    return linkToRemove;
}

uint16_t MovingAverage1_2(uint16_t val, uint16_t movingAverage)
{
    const uint32_t Averaging = 2;
    //const uint32_t InputWeight = Averaging - 1;
    const uint32_t RoundingFactor = Averaging / 2;

    // Average = ( NewValue + (N-1) * PreviousAverage + (N/2) ) / N
    // Instead of multiplying by N-1, we can bitshift by log_2(N) and subtract (eg  [ X << log_2(N) ] - X == (N-1)*X
    // This avoids a possibly expensive multiply instruction.
    return (uint16_t)((val + (Averaging * movingAverage) - movingAverage + RoundingFactor) / Averaging);
}

uint16_t MovingAverage1_4(uint16_t val, uint16_t movingAverage)
{
    const uint32_t Averaging = 4;
    //const uint32_t InputWeight = Averaging - 1;
    const uint32_t RoundingFactor = Averaging / 2;

    return (uint16_t)((val + (Averaging * movingAverage) - movingAverage + RoundingFactor) / Averaging);
}

uint16_t MovingAverage1_8(uint16_t val, uint16_t movingAverage)
{
    const uint32_t Averaging = 8;
    //const uint32_t InputWeight = Averaging - 1;
    const uint32_t RoundingFactor = Averaging / 2;

    return (uint16_t)((val + (Averaging * movingAverage) - movingAverage + RoundingFactor) / Averaging);
}

uint16_t MovingAverage1_16(uint16_t val, uint16_t movingAverage)
{
    const uint32_t Averaging = 16;
    //const uint32_t InputWeight = Averaging - 1;
    const uint32_t RoundingFactor = Averaging / 2;

    return (uint16_t)((val + (Averaging * movingAverage) - movingAverage + RoundingFactor) / Averaging);
}

uint16_t MovingAverage1_32(uint16_t val, uint16_t movingAverage)
{
    const uint32_t Averaging = 32;
    //const uint32_t InputWeight = Averaging - 1;
    const uint32_t RoundingFactor = Averaging / 2;

    return (uint16_t)((val + (Averaging * movingAverage) - movingAverage + RoundingFactor) / Averaging);
}

uint32_t reverseBits(
    uint32_t    bitsToReverse,
    uint8_t     validBits
    )
{
    // Reverse the whole 32-bit value, then shift it
    // down using validBits to keep it right-justified.
    // Reversal method found on "Bit Twiddling Hacks" (http://graphics.stanford.edu/~seander/bithacks.html)
    // swap odd and even bits 
    bitsToReverse = ((bitsToReverse >> 1) & 0x55555555) | ((bitsToReverse & 0x55555555) << 1);
    // swap consecutive pairs 
    bitsToReverse = ((bitsToReverse >> 2) & 0x33333333) | ((bitsToReverse & 0x33333333) << 2);
    // swap nibbles ... 
    bitsToReverse = ((bitsToReverse >> 4) & 0x0F0F0F0F) | ((bitsToReverse & 0x0F0F0F0F) << 4);
    // swap bytes 
    bitsToReverse = ((bitsToReverse >> 8) & 0x00FF00FF) | ((bitsToReverse & 0x00FF00FF) << 8);
    // swap 2-byte long pairs 
    bitsToReverse = (bitsToReverse >> 16) | (bitsToReverse << 16);

    // According to the C programming language, a bit shift of equal to or greater
    // than the number of available bits is an undefined operation, so we need to
    // handle it explicitly here.
    if (validBits == 32)
        return bitsToReverse;
    else
        return (bitsToReverse >> (32 - validBits)) & (~((~0U) << validBits));
}

int32_t CalculateImageCongruence(
    const int16_t *pTargetMeasSet,
    const int16_t *pBaselineMeasSet,
    uint16_t numOfSenses,
    uint16_t numOfDrives,
    bool calculateBothAxes
    )
{
    uint32_t Yi, Xi;
    int32_t congruence = 0;
    const int16_t *pBaseline, *pTarget;

    /*
    This is an improved congruence calculation that takes into account congruence in
    both axes.

    This can be improved upon in the future by testing the wrapping case (remove the
    "- 1" in the inner loop and handling that case specially to wrap to the beginning
    of the row or column.
    */

    /*
    Due to loop optimizations, the behavior of this function has been obscured somewhat.
    Here is what is going on; assume you have 2 matrices target and baseline.
    Target: A,B,C,D,    Baseline:   a,b,c,d,
            E,F,G,H,                e,f,g,h,
            I,J,K,L,                i,j,k,l,
            M,N,O,P                 m,n,o,p

    The first for-loop set is calculating the congruence between a cell and the one to its
    right. It also is iterating through the rows. For example,
      congruence += abs( abs(A-a) - abs(B-b) )
      congruence += abs( abs(B-b) - abs(C-c) )
      ...
      congruence += abs( abs(E-e) - abs(F-f) )

    The second for-loop set is calculating the congruence between a cell and the one below
    it. Also, it is iterating through columns
      congruence += abs( abs(A-a) - abs(E-e) )
      congruence += abs( abs(E-e) - abs(I-i) )
      ...
      congruence += abs( abs(B-b) - abs(F-f) )


    Since the function needs to handle being given a NULL pointer for the baseline set, we
    repeat the algorithm assuming a value of 0 for any target values.
    */

    // If baseline set is valid
    if (pBaselineMeasSet  != NULL)
    {
        pBaseline = pBaselineMeasSet;
        pTarget = pTargetMeasSet;

        for ( Yi = 0; Yi < numOfSenses; Yi++, ++pBaseline, ++pTarget )
        {
            int32_t d0 = ( int32_t ) *( pTarget ) -( int32_t ) *( pBaseline );

            for (Xi = 0; Xi < (numOfDrives - 1U); Xi++, ++pBaseline, ++pTarget)
            {
                int32_t d1 = ( int32_t ) *( pTarget + 1 ) - ( int32_t ) *( pBaseline + 1 );
                
                congruence += abs( d1 - d0 );

                d0 = d1;
            }
        }

        if (calculateBothAxes)
        {
            for (Xi = 0; Xi < numOfDrives; Xi++)
            {
                pBaseline = pBaselineMeasSet + Xi;
                pTarget = pTargetMeasSet + Xi;

                int32_t d0 = ( int32_t ) *( pTarget ) -( int32_t ) *( pBaseline );

                for (Yi = 0; Yi < (numOfSenses - 1U); Yi++, pBaseline += numOfDrives, pTarget += numOfDrives)
                {
                    int32_t d1 = ( int32_t ) *( pTarget + numOfDrives ) - ( int32_t ) *( pBaseline + numOfDrives );

                    congruence += abs( d1 - d0 );

                    d0 = d1;
                }
            }
        }
    }
    else    // If baseline set is not valid. Assume baseline value is 0
    {
        pTarget = pTargetMeasSet;

        for ( Yi = 0; Yi < numOfSenses; Yi++, ++pTarget )
        {
            for (Xi = 0; Xi < (numOfDrives - 1U); Xi++, ++pTarget)
            {
                int32_t diff = ( int32_t ) *( pTarget ) -( int32_t ) *( pTarget + 1 );
                congruence += abs( diff );
            }
        }

        if (calculateBothAxes)
        {
            for (Xi = 0; Xi < numOfDrives; Xi++)
            {
                pTarget = pTargetMeasSet + Xi;

                for (Yi = 0; Yi < (numOfSenses - 1U); Yi++, pTarget += numOfDrives)
                {
                    int32_t diff = ( int32_t ) *( pTarget ) -( int32_t ) *( pTarget + numOfDrives );
                    congruence += abs( diff );
                }
            }
        }
    }

    return congruence;
}


static const uint8_t MultiplyDeBruijnBitPosition[32] =
{
    0, 9, 1, 10, 13, 21, 2, 29, 11, 14, 16, 18, 22, 25, 3, 30,
    8, 12, 20, 28, 15, 17, 24, 7, 19, 27, 23, 6, 26, 5, 4, 31
};

uint8_t BitsNeededToStoreValue(uint32_t value)
{
    value |= value >> 1; // first round down to one less than a power of 2 
    value |= value >> 2;
    value |= value >> 4;
    value |= value >> 8;
    value |= value >> 16;

    // !!! 32 bit multiply
    // Uses a perfect hash function to lookup the correct value in constant time.
    return MultiplyDeBruijnBitPosition[(uint32_t)(value * 0x07C4ACDDU) >> 27] + 1;
}

/* Pulled from https://graphics.stanford.edu/~seander/bithacks.html#ZerosOnRightMultLookup */
static const int8_t MultiplyDeBruijnBitPosition_FirstSetBit[32] =
{
  0, 1, 28, 2, 29, 14, 24, 3, 30, 22, 20, 15, 25, 17, 4, 8,
  31, 27, 13, 23, 21, 19, 16, 7, 26, 12, 18, 6, 11, 5, 10, 9
};
int8_t IndexOfFirstSetBit( uint32_t value )
{
    if ( value == 0 )
    {
        return -1;
    }
    else
    {
        return MultiplyDeBruijnBitPosition_FirstSetBit[( ( uint32_t ) ( ( value & ( uint32_t )(-((int32_t)value)) ) * 0x077CB531U ) ) >> 27];
    }
}

/// Shuffles values in a byte array
/** Shuffles the items already contained within the given array.
    Use the Fisher-Yates shuffle algorithm

@param *array Pointer to an array of byte values which will be shuffled
@param length The number of items in the array
*/
bool ShuffleArray(uint8_t *array, uint8_t length)
{
    uint8_t i, j, tmp, bit_size;
    uint16_t threshold;

    if ((array == NULL) ||
        (length < 2))
        return false;

    // Get significant bits in length
    bit_size = BitsNeededToStoreValue(length - 1U);

    // threshold is used to shrink BitSize as needed
    threshold = (1 << (bit_size - 1));

    for (i = length - 1; i > 0; i--)
    {
        j = (uint8_t)(Cirque_RandomGetBits(bit_size) % i);
        if (i == threshold)
        {
            // bit_size shrinks as the number range shrinks
            bit_size--;
            threshold >>= 1;
        }

        tmp = array[j];
        array[j] = array[i];
        array[i] = tmp;
    }

    return true;
}

/// Calculates the uint8_t sized checksum of a given buffer
/** Sums the value of every byte in the given buffer and returns the result.

@param *array Pointer to an array of byte values which will be shuffled
@param length The number of items in the array
*/
uint8_t Checksum8(const uint8_t* buffer, uint16_t length)
{
    uint16_t i;
    uint8_t checksum = 0;

    for (i = 0; i < length; i++)
    {
        checksum += *(buffer + i);
    }

    return checksum;
}

/**
 * @brief   This function provides the implementation to the Fletcher16 
 *			checksum. modifications of fletcher32.c/h from
 *			http://en.wikipedia.org/wiki/Fletcher's_checksum#Fletcher-32
 */
uint16_t Fletcher16(uint8_t const* data, uint32_t bytes)
{
    return Fletcher16_Continue(data, bytes, 0xFFFF);
}

uint16_t Fletcher16_Continue(uint8_t const* data, uint32_t bytes, uint16_t previousChecksum)
{
    uint16_t sum1 = previousChecksum & 0xff, sum2 = (previousChecksum >> 8) & 0xff;

    while (bytes)
    {
        uint32_t tlen = bytes > 20 ? 20 : bytes;
        bytes -= tlen;
        do
        {
            sum2 += sum1 += *data++;
        } while (--tlen);
        sum1 = (sum1 & 0xff) + (sum1 >> 8);
        sum2 = (sum2 & 0xff) + (sum2 >> 8);
    }

    // Second reduction step to reduce sums to 8 bits
    sum1 = (sum1 & 0xff) + (sum1 >> 8);
    sum2 = (sum2 & 0xff) + (sum2 >> 8);
    return sum2 << 8 | sum1;
}

uint8_t SignedValueToAsciiString(int32_t value, bool bZeroPad, uint8_t outputArray[12])
{
    int32_t Divisor = 1000000000;
    int32_t Quotient = 0;
    uint32_t IntermediateValue = (uint32_t)value;
    bool bHasSignificantDigit = false;
    uint8_t index = 0;

    if (value < 0)
    {
        outputArray[index++] = '-';
        IntermediateValue = (uint32_t)(-value);
    }

    while (Divisor > 1)
    {
        Quotient = (int32_t)(IntermediateValue / (uint32_t)Divisor);

        if (Quotient != 0)
        {
            bHasSignificantDigit = true;
            outputArray[index++] = (uint8_t)('0' + Quotient);
        }
        else
        {
            if (bHasSignificantDigit || bZeroPad)
            {
                outputArray[index++] = '0';
            }
        }

        IntermediateValue -= (uint32_t)(Quotient * Divisor);
        Divisor /= 10;
    }

    outputArray[index++] = (uint8_t)('0' + IntermediateValue);

    outputArray[index++] = '\0';

    return index;
}

// Baptista distance approximation from https://www.flipcode.com/archives/Fast_Approximate_Distance_Functions.shtml

uint32_t BaptistaApproxDistance(int32_t dx, int32_t dy) {
    uint32_t min, max, approx;

    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;

    if (dx < dy) {
        min = (uint32_t)dx;
        max = (uint32_t)dy;
    }
    else {
        min = (uint32_t)dy;
        max = (uint32_t)dx;
    }

    approx = (max * 1007) + (min * 441);
    if (max < (min << 4)) {
        approx -= (max * 40);
    }

    // add 512 for proper rounding
    return ((approx + 512) >> 10);
}

uint32_t BaptistaApproxDistance_noMultiply(int32_t dx, int32_t dy) {
    uint32_t min, max;

    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;

    if (dx < dy) {
        min = (uint32_t)dx;
        max = (uint32_t)dy;
    }
    else {
        min = (uint32_t)dy;
        max = (uint32_t)dx;
    }

#if 1 // More simplified approximation than example with multiply operation
    // coefficients equivalent to ( 123/128 * max ) and ( 51/128 * min )
    return (((max << 8) - (max << 3) - (max << 1) +
        (min << 7) - (min << 5) + (min << 3) - (min << 1)) >> 8);
#else
    uint32_t approx;

    // Achieves the same answer as the approximation with multiply without using a multiply instruction
    approx = ((max << 10) - (max << 4) - max) + ((min << 10) - (min << 9) - (min << 6) - (min << 2) - (min << 1) - 258);
    if (max < (min << 4))
        approx -= (max << 5) + (max << 3);

    return ((approx + 512) >> 10);
#endif
}

void UpdateDeltas(
    uint16_t    val,
    uint16_t    *pLastVal,
    int8_t      *pDeltaVal,
    uint8_t     deltaThreshold,
    uint8_t     invert
    )
{
    int16_t stemp16;


    if (invert != 0) {
        stemp16 = (int16_t)(*pLastVal - val);
    }
    else {
        stemp16 = (int16_t)(val - *pLastVal);
    }

    if ((stemp16 >= (int16_t)deltaThreshold)
        || (stemp16 <= (int16_t)-deltaThreshold)) {

        *pLastVal = val;

        while (stemp16 >= (int16_t)deltaThreshold) {
            if (*pDeltaVal < 127) {
                (*pDeltaVal)++;
            }

            stemp16 -= (int16_t)deltaThreshold;
        }
        while (stemp16 <= -(int16_t)deltaThreshold) {
            if (*pDeltaVal > -127) {
                (*pDeltaVal)--;
            }

            stemp16 += (int16_t)deltaThreshold;
        }

        if (invert != 0) {
            *pLastVal = (uint16_t)((int16_t)(*pLastVal) + stemp16);
        }
        else {
            *pLastVal = (uint16_t)((int16_t)(*pLastVal) - stemp16);
        }
    }
}

static const uint8_t NibbleBitCount_LUT[16] = { 0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4 };
size_t CountBits( uint32_t value )
{
    size_t bitCount = 0;

    for ( ; value != 0; value >>= 8 )
    {
        bitCount += NibbleBitCount_LUT[value & 0xF] + NibbleBitCount_LUT[(value >> 4) & 0xF];
    }

    return bitCount;
}
