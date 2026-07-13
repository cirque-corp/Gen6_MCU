#ifndef __INTEGER_DIVIDE_H__
#define __INTEGER_DIVIDE_H__

#include <stdint.h>

/** Performs an integer divide, accounting for rounding
 *  @param dividend Value to be divided
 *  @param divisor Value to divide by
 *  @return Rounded result
 */
uint64_t Uint64Divide(uint64_t dividend, uint64_t divisor);

/** Performs an integer divide, accounting for rounding
 *  @param dividend Value to be divided
 *  @param divisor Value to divide by
 *  @return Rounded result
 */
int64_t Int64Divide(int64_t dividend, int64_t divisor);

/** Performs an integer divide, accounting for rounding
 *  @param dividend Value to be divided
 *  @param divisor Value to divide by
 *  @return Rounded result
 */
uint32_t Uint32Divide(uint32_t dividend, uint32_t divisor);

/** Performs an integer divide, accounting for rounding
 *  @param dividend Value to be divided
 *  @param divisor Value to divide by
 *  @return Rounded result
 */
int32_t Int32Divide(int32_t dividend, int32_t divisor);

/** Performs an integer divide, accounting for rounding
 *  @param dividend Value to be divided
 *  @param divisor Value to divide by
 *  @return Rounded result
 */
uint16_t Uint16Divide(uint16_t dividend, uint16_t divisor);

/** Performs an integer divide, accounting for rounding
 *  @param dividend Value to be divided
 *  @param divisor Value to divide by
 *  @return Rounded result
 */
int16_t Int16Divide(int16_t dividend, int16_t divisor);

/** Performs an integer divide, accounting for rounding
 *  @param dividend Value to be divided
 *  @param divisor Value to divide by
 *  @return Rounded result
 */
uint8_t Uint8Divide(uint8_t dividend, uint8_t divisor);

/** Performs an integer divide, accounting for rounding
 *  @param dividend Value to be divided
 *  @param divisor Value to divide by
 *  @return Rounded result
 */
int8_t Int8Divide(int8_t dividend, int8_t divisor);

#endif //__INTEGER_DIVIDE_H__
