/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __UTILS_H__
/** @cond GUARD_MACRO */
#define __UTILS_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/** A linked list item.
 *  This is designed to be used within another structure. Those
 *  structures can then be added to lists using the linked list
 *  functions below.
 *
 *  In order to get the parent structure from the link in the list,
 *  you can use the GET_STRUCT_PTR_FROM_LINK() macro
 *  @note The helper macro assumes that @ref LinkedList_t member
 *  in the struct is named 'link'
 */
typedef struct _LinkedList_t {
    struct _LinkedList_t    *forward;   /**< Link to next item in list */
    struct _LinkedList_t    *backward;  /**< Link to previous item in list */
} LinkedList_t;

/**********************************************/
/*               Helper Macros                */
/**********************************************/
#if (IS_BIG_ENDIAN == 1)
/** Stores a 16-bit value in little endian order */
#define STORE_LITTLE_ENDIAN_16(x) ((uint16_t)((((uint16_t)(x) << 8) & 0xFF00) | (((uint16_t)(x) >> 8) & 0x00FF)))
/** Stores a 32-bit value in little endian order */
#define STORE_LITTLE_ENDIAN_32(x) ((uint32_t)((((uint32_t)(x) << 24) & 0xFF000000) | (((uint32_t)(x) << 8) & 0x00FF0000) | (((uint32_t)(x) >> 8) & 0x0000FF00) | (((uint32_t)(x) >> 24) & 0x000000FF)))
#else
/** Stores a 16-bit value in little endian order */
#define STORE_LITTLE_ENDIAN_16(x) (uint16_t)(x)
/** Stores a 32-bit value in little endian order */
#define STORE_LITTLE_ENDIAN_32(x) (uint32_t)(x)
#endif
/** Retrieves a 16-bit value stored in little endian order */
#define GET_FROM_LITTLE_ENDIAN_16(x) STORE_LITTLE_ENDIAN_16(x)
/** Retrieves a 32-bit value stored in little endian order */
#define GET_FROM_LITTLE_ENDIAN_32(x) STORE_LITTLE_ENDIAN_32(x)

/** Macro to provide a compile-time error expression is false */
#define COMPILE_TIME_ASSERT(expression, name) extern char CompileTimeAssert##name [1 - 2*!!!(expression)]
/** Compile time check of a structure's size */
#define CHECK_STRUCT_SIZE(type, ExpectedSize) COMPILE_TIME_ASSERT(sizeof(type) == ExpectedSize, type)
/** Compile time check of a structure's alignment */
#define CHECK_STRUCT_ALIGNMENT(type, ExpectedAlign) COMPILE_TIME_ASSERT((sizeof(type) % (ExpectedAlign)) == 0, type)

/** A helper macro to retrieve a pointer to a struct from a @ref LinkedList_t @note the member must be named link*/
#define GET_STRUCT_PTR_FROM_LINK(structType, linkptr) ((structType *)( ((uint32_t)linkptr) - ((uint32_t)&(((structType *)0)->link)) ))

/** Increment an unsigned byte value without rolling over */
#define UINT8_INCREMENT(x) if(x<0xFF) ++(x)

/** Increment the lower nibble (least-significant 4 bits) of a uint8_t allowing rolling over */
#define UINT8_INCREMENT_LOWER_NIBBLE(x) x = ((x) & 0xF0) | (((x) + 1) & 0x0F)

/** Increment the upper nibble (most-significant 4 bits) of a uint8_t allowing rolling over */
#define UINT8_INCREMENT_UPPER_NIBBLE(x) x = (((x) + 0x10) & 0xF0) | ((x) & 0x0F)


#ifndef MIN
/** A macro to return the minimum value. Helpful for compile-time constants */
#undef MIN
#endif
static inline int32_t Min32(int32_t x, int32_t y) { return (x < y) ? x : y; }
static inline int16_t Min16(int16_t x, int16_t y) { return (x < y) ? x : y; }
static inline uint32_t MinU32(uint32_t x, uint32_t y) { return (x < y) ? x : y; }
static inline uint16_t MinU16(uint16_t x, uint16_t y) { return (x < y) ? x : y; }

#ifndef MAX
/** A macro to return the maximum value. Helpful for compile-time constants */
#undef MAX
#endif
static inline int32_t Max32(int32_t x, int32_t y) { return (x > y) ? x : y; }
static inline int16_t Max16(int16_t x, int16_t y) { return (x > y) ? x : y; }
static inline uint32_t MaxU32(uint32_t x, uint32_t y) { return (x > y) ? x : y; }
static inline uint16_t MaxU16(uint16_t x, uint16_t y) { return (x > y) ? x : y; }

/** A macro that will return the number of bytes of offset a field is within its struct */
#define OFFSET_OF(field, structType) ( (uint32_t)(&(((structType *)0)->field)) )


/**********************************************/
/*               Functions                    */
/**********************************************/
/** Absolute value of a signed integer.
  @return An unsigned value. Needs to be unsigned in order to handle the case of ABS( INT_MIN ) correctly. */
static inline uint32_t Abs32(int32_t x) { return (uint32_t)((x < 0) ? -x : x); }

/** Absolute input but clip to uint16_t
 *  @param x Signed value to perform abs() and clip to 16 uint value
 *  @return Unsigned 16-bit value */
static inline uint16_t AbsWithBoundsClippingU16(int32_t x)
{
    uint32_t unsignedX;

    if(x < 0)
    {
        unsignedX = (uint32_t)-x;
    }
    else
    {
        unsignedX = (uint32_t)x;
    }

    if(unsignedX > UINT16_MAX)
    {
        return UINT16_MAX;
    }
    else
    {
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wconversion"
#endif
        return (uint16_t)unsignedX;
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
    }
}

/** Absolute input but clip to int16_t
 *  @param x Signed value to perform abs() and clip to 16 int value
 *  @return Signed 16-bit value */
static inline int16_t AbsWithBoundsClippingI16(int32_t x)
{
    uint16_t u16 = AbsWithBoundsClippingU16(x);

    if(u16 > INT16_MAX)
    {
        return INT16_MAX;
    }
    else
    {
        return (int16_t)u16;
    }
}

/** Determines if a system is big endian or not. */
static inline bool Endian_IsBig( void )
{
    static const union EndianTest_t {
        uint16_t word;
        uint8_t byte[2];
    } test = { 0x0001 };
        
    return (bool)(test.byte[1] == 0x01);
}
/** Converts a big endian 32-bit value to native endianess
 *  @param value Value to convert
 */  
uint32_t Endian_FromBig( const uint32_t value );
/** Converts a native endian 32-bit value to big endianess
 *  @param value Value to convert
 */
uint32_t Endian_ToBig(const uint32_t value);
/** Converts a little endian 32-bit value to native endianess
 *  @param value Value to convert
 */
uint32_t Endian_FromLittle(const uint32_t value);
/** Converts a native endian 32-bit value to little endianess
 *  @param value Value to convert
 */
uint32_t Endian_ToLittle(const uint32_t value);
/** Converts a 32-bit value to the other endianess
 *  @param hostValue Value to convert
 */
uint32_t Endian_Swap(const uint32_t hostValue);

/** Truncates value to fit within an int8_t
 *  @param val Value to truncate
 *  @return Truncated value
 */
static inline int8_t TruncateToInt8(int32_t val)
{
    if (val > INT8_MAX)
    {
        val = INT8_MAX;
    }
    else if (val < INT8_MIN)
    {
        val = INT8_MIN;
    }
    return (int8_t)val;
}
/** Truncates value to fit within an int16_t
 *  @param val Value to truncate
 *  @return Truncated value
 */
static inline int16_t TruncateToInt16(int32_t val)
{
    if (val > INT16_MAX)
    {
        val = INT16_MAX;
    }
    else if (val < INT16_MIN)
    {
        val = INT16_MIN;
    }
    return (int16_t)val;
}
/** Truncates value to fit within an int32_t
 *  @param val Value to truncate
 *  @return Truncated value
 */
static inline int32_t TruncateToInt32(int64_t val)
{
    if (val > INT32_MAX)
    {
        val = INT32_MAX;
    }
    else if (val < INT32_MIN)
    {
        val = INT32_MIN;
    }
    return (int32_t)val;
}
/** Truncates value to fit within a uint8_t
 *  @param val Value to truncate
 *  @return Truncated value
 */
static inline uint8_t TruncateToUint8(uint32_t val)
{
    if (val > UINT8_MAX)
    {
        val = UINT8_MAX;
    }
    return (uint8_t)val;
}
/** Truncates value to fit within an uint16_t
 *  @param val Value to truncate
 *  @return Truncated value
 */
static inline uint16_t TruncateToUint16(uint32_t val)
{
    if (val > UINT16_MAX)
    {
        val = UINT16_MAX;
    }
    return (uint16_t)val;
}
/** Truncates value to fit within an uint64_t
 *  @param val Value to truncate
 *  @return Truncated value
 */
static inline uint32_t TruncateToUint32(uint64_t val)
{
    if (val > UINT32_MAX)
    {
        val = UINT32_MAX;
    }
    return (uint32_t)val;
}

/** Converts a little endian 32-bit value to native endianess
 *  @param ptr A pointer to a byte-stream containing little-endian ordered data.
 *  @param u32 A pointer to a uint32_t location to receive the extracted value.
 *  @return A pointer to the next location in the byte-stream
 */
const uint8_t * LE_get_u32(const uint8_t * ptr, uint32_t * u32);

/** Converts a little endian 16-bit value to native endianess
 *  @param ptr A pointer to a byte-stream containing little-endian ordered data.
 *  @param u16 A pointer to a uint16_t location to receive the extracted value.
 *  @return A pointer to the next location in the byte-stream
 */
const uint8_t * LE_get_u16(const uint8_t * ptr, uint16_t * u16);

/** Converts a little endian 8-bit value to native endianess
 *  @param ptr A pointer to a byte-stream containing little-endian ordered data.
 *  @param u8 A pointer to a uint8_t location to receive the extracted value.
 *  @return A pointer to the next location in the byte-stream
 */
const uint8_t * LE_get_u8(const uint8_t * ptr, uint8_t * u8);

/** Converts a native endian 32-bit value to a little endian byte-stream
 *  @param ptr A pointer to a byte-stream to place little-endian ordered data.
 *  @param u32 The value to place into the byte-stream.
 *  @return A pointer to the next location in the byte-stream
 */
uint8_t * LE_set_u32(uint8_t * ptr, uint32_t u32);

/** Converts a native endian 16-bit value to a little endian byte-stream
 *  @param ptr A pointer to a byte-stream to place little-endian ordered data.
 *  @param u16 The value to place into the byte-stream.
 *  @return A pointer to the next location in the byte-stream
 */
uint8_t * LE_set_u16(uint8_t * ptr, uint16_t u16);

/** Converts a native endian 8-bit value to a little endian byte-stream
 *  @param ptr A pointer to a byte-stream to place little-endian ordered data.
 *  @param u8 The value to place into the byte-stream.
 *  @return A pointer to the next location in the byte-stream
 */
uint8_t * LE_set_u8(uint8_t * ptr, uint8_t u8);


/** Converts a big endian 32-bit value to native endianess
 *  @param ptr A pointer to a byte-stream containing big-endian ordered data.
 *  @param u32 A pointer to a uint32_t location to receive the extracted value.
 *  @return A pointer to the next location in the byte-stream
 */
const uint8_t * BE_get_u32(const uint8_t * ptr, uint32_t * u32);

/** Converts a big endian 16-bit value to native endianess
 *  @param ptr A pointer to a byte-stream containing big-endian ordered data.
 *  @param u16 A pointer to a uint16_t location to receive the extracted value.
 *  @return A pointer to the next location in the byte-stream
 */
const uint8_t * BE_get_u16(const uint8_t * ptr, uint16_t * u16);

/** Converts a big endian 8-bit value to native endianess
 *  @param ptr A pointer to a byte-stream containing big-endian ordered data.
 *  @param u8 A pointer to a uint8_t location to receive the extracted value.
 *  @return A pointer to the next location in the byte-stream
 */
const uint8_t * BE_get_u8(const uint8_t * ptr, uint8_t * u8);

/** Converts a native endian 32-bit value to a big endian byte-stream
 *  @param ptr A pointer to a byte-stream to place big-endian ordered data.
 *  @param u32 The value to place into the byte-stream.
 *  @return A pointer to the next location in the byte-stream
 */
uint8_t * BE_set_u32(uint8_t * ptr, uint32_t u32);

/** Converts a native endian 16-bit value to a big endian byte-stream
 *  @param ptr A pointer to a byte-stream to place big-endian ordered data.
 *  @param u16 The value to place into the byte-stream.
 *  @return A pointer to the next location in the byte-stream
 */
uint8_t * BE_set_u16(uint8_t * ptr, uint16_t u16);

/** Converts a native endian 8-bit value to a big endian byte-stream
 *  @param ptr A pointer to a byte-stream to place big-endian ordered data.
 *  @param u8 The value to place into the byte-stream.
 *  @return A pointer to the next location in the byte-stream
 */
uint8_t * BE_set_u8(uint8_t * ptr, uint8_t u8);


/** Insert a link into a linked list
 *  @param linkHead A pointer to the start of the linked list
 *  @param newLink A pointer to the link you want at the end of the list
 */
void InsertLinkAtEnd(LinkedList_t *linkHead, LinkedList_t *newLink);

/** Insert a link into a linked list after a particular item
 *  @param existingLink A pointer to the link you want to put a new link after
 *  @param newLink A pointer to the link you want after the existingLink
 */
void InsertLinkAfter(LinkedList_t *existingLink, LinkedList_t *newLink);

/** Insert a link into a linked list before a particular item
 *  @param existingLink A pointer to the link you want to put a new link before
 *  @param newLink A pointer to the link you want before the existingLink
 */
void InsertLinkBefore(LinkedList_t *existingLink, LinkedList_t *newLink);

/** Remove a link from a list
 *  @param linkToRemove A pointer to the link you want to remove
 *  @return A pointer to the link that was removed
 */
LinkedList_t * RemoveLink(LinkedList_t * linkToRemove);

/** Keeps a 1/2 moving average of uint16_t values
 *  @param val Value to add to the moving average
 *  @param movingAverage The current average
 *  @return The resulting average value
 */
uint16_t MovingAverage1_2(uint16_t val, uint16_t movingAverage);

/** Keeps a 1/4 moving average of uint16_t values
 *  @param val Value to add to the moving average
 *  @param movingAverage The current average
 *  @return The resulting average value
 */
uint16_t MovingAverage1_4(uint16_t val, uint16_t movingAverage);

/** Keeps a 1/8 moving average of uint16_t values
 *  @param val Value to add to the moving average
 *  @param movingAverage The current average
 *  @return The resulting average value
 */
uint16_t MovingAverage1_8(uint16_t val, uint16_t movingAverage);

/** Keeps a 1/16 moving average of uint16_t values
 *  @param val Value to add to the moving average
 *  @param movingAverage The current average
 *  @return The resulting average value
 */
uint16_t MovingAverage1_16(uint16_t val, uint16_t movingAverage);

/** Keeps a 1/32 moving average of uint16_t values
 *  @param val Value to add to the moving average
 *  @param movingAverage The current average
 *  @return The resulting average value
 */
uint16_t MovingAverage1_32(uint16_t val, uint16_t movingAverage);

/** Reverse the given number of bits in a uint32_t value
 *
 *  For example, if (0xFFFF0000, 32) were given, 0x0000FFFF is returned.
 *  Or, if (0x0000FF00, 16) were given, 0x000000FF is returned.
 *
 *  @param bitsToReverse The value whose bits are to be reversed
 *  @param validBits The number of bits to consider when reversing
*/
uint32_t reverseBits(
    uint32_t    bitsToReverse,
    uint8_t     validBits
    );

/** Provides the number of significant bits in the given value
 *  Given a 32 bit integer, return the number of bits needed to store the number
 *  i.e.  12 --> 4 bits, 99 --> 7 bits
 *
 *  @param value Value to examine.
 *  @return The number of significant bits.
 */
uint8_t BitsNeededToStoreValue(uint32_t value);

/** Find index of first set bit, starting from least significant bit 0
 *  @param value The value that should return the index of the least significant set bit
 *  @return The index of the least significant set bit, or -1 if value == 0;
 */
int8_t IndexOfFirstSetBit( uint32_t value );

/** Shuffles an array of bytes of given length
 *  @param array A pointer to a byte array to be shuffled
 *  @param length The number of bytes in the array
 *  @return true if success, false if given bad input
 */
bool ShuffleArray(uint8_t *array, uint8_t length);

/** Calculates the congruence of two int16_t arrays of the same dimensions.
 *  @param pMeasResultSet The current array
 *  @param pCongruenceCorrectionSet The baseline array. If this is NULL, pMeasResultSet will be compared to an image of zeros
 *  @param numOfSenses The number of sense lines in the image
 *  @param numOfDrives The number of drive lines in the image
 *  @param calculateBothAxes Optionally calculate both X and Y dimensions. If false, just X is checked.
 *  @return The congruence value of these two arrays.
 */
int32_t CalculateImageCongruence(
    const int16_t *pMeasResultSet,
    const int16_t *pCongruenceCorrectionSet,
    uint16_t numOfSenses,
    uint16_t numOfDrives,
    bool calculateBothAxes
    );

/** Calculates an 8-bit checksum of a given buffer
 *  @param buffer A byte array to calculate the checksum of
 *  @param length The number of items in the buffer array
 *  @return The checksum result.
 */
uint8_t Checksum8(const uint8_t* buffer, uint16_t length);

/**
 * @fn uint16_t Fletcher16( uint8_t const* data, uint32_t bytes );
 *
 * @brief Calculate the Fletcher 16 checksum of the provided data.
 *
 * @param data  The pointer to the data to checksum.
 * @param bytes The number of bytes to checksum.
 *
 * @return An uint16_t.
 */
uint16_t Fletcher16(uint8_t const* data, uint32_t bytes);

/** Calculate the Fletcher 16 checksum of the provided data, supplying
 *  the checksum result of a previous segment of data.

 *  @param data  The pointer to the data to checksum.
 *  @param bytes The number of bytes to checksum.
 *  @param previousChecksum The checksum of a previous segment of data, as returned by @ref Fletcher16 or this function.
 *
 *  @return The 16-bit checksum as would be calculated if all data were contiguous
 */
uint16_t Fletcher16_Continue(uint8_t const* data, uint32_t bytes, uint16_t previousChecksum);

/** Converts a given value to a text representation, with null terminations
 *  @param value The value to transform into a string
 *  @param bZeroPad Whether or not to pad the value with leading zeros
 *  @param outputArray A char array of length 12 to place the response into
 *  @return The length of valid characters in the outputArray
 */
uint8_t SignedValueToAsciiString(int32_t value, bool bZeroPad, uint8_t outputArray[12]);

/** Returns the approximate distance between two points given the deltas of their coordinates.
 *  @param dx The difference between the X values of two points
 *  @param dy The difference between the Y values of two points
 *  @return The approximate distance between the two points.
 */
uint32_t BaptistaApproxDistance(int32_t dx, int32_t dy);

/** Returns the approximate distance between two points given the deltas of their coordinates, without using multiply operations.
 *  @param dx The difference between the X values of two points
 *  @param dy The difference between the Y values of two points
 *  @return The approximate distance between the two points.
 */
uint32_t BaptistaApproxDistance_noMultiply(int32_t dx, int32_t dy);

/** Produces a delta value, in increments of deltaThreshold, between val and pLastVal
 *  @param val The new, updated raw value
 *  @param pLastVal A pointer to memory containing a copy the last value processed. This will be updated to val upon return.
 *  @param pDeltaVal A pointer to memory for the result of the operation.
 *  @param deltaThreshold The number of counts val and pLastVal must be different by to increase pDeltaVal by 1
 *  @param invert A boolean to indicate a positive difference between val and pLastVal should result in a negative pDeltaVal, and vice versa.
 */
void UpdateDeltas(
    uint16_t    val,
    uint16_t    *pLastVal,
    int8_t      *pDeltaVal,
    uint8_t     deltaThreshold,
    uint8_t     invert
    );

/** Counts the number of bits in a given number
 *  @param value The input value
 *  @return The number of set bits in the input value
 */
size_t CountBits( uint32_t value );

#endif //__UTILS_H__


#ifdef __cplusplus
}
#endif
