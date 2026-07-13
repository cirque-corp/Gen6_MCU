/** @file */ 
 
#ifndef __CIRQUE_PERSISTENT_STORAGE_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_PERSISTENT_STORAGE_API_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include "CirqueApi.h"

/** API Status */
typedef enum
{
    CRQ_PersistOK,
    CRQ_PersistError,
    CRQ_PersistNoMemory,
} CRQ_PersistStatus_t;

/** Request the given header and data to be stored to persistent memory.
 *  @param signature A value created using CIRQUE_SIGNATURE_32() to uniquely identify this data
 *  @param headerData (optional) A byte-stream to be recorded before the main data
 *  @param headerLength (optional) The number of header bytes
 *  @param data A byte-stream of data to be stored
 *  @param length The number of data bytes
 */
typedef
CRQ_PersistStatus_t (*CRQ_StorageSet_t)(
    uint32_t    signature,
    uint8_t     *headerData,
    uint32_t    headerLength,
    uint8_t     *data,
    uint32_t    length
    );

/** Retrieve a pointer to previously stored data to persistent memory.
 *  @param signature A value created using CIRQUE_SIGNATURE_32() to uniquely identify the requested data
 *  @return A non-NULL pointer to the saved bytestream, starting with the headerData, if any. NULL if no data found.
 */
typedef
const uint8_t * (*CRQ_StorageGet_t)(
    uint32_t    signature
    );

/** Persistent Storage API functions */
typedef struct {
    CRQ_StorageSet_t    Set;    /**< Set data in persistent storage */
    CRQ_StorageGet_t    Get;    /**< Get data from persistent storage */
}CRQ_PersistentStorageApi_t;

/** Project-defined API function */
extern const CRQ_PersistentStorageApi_t  * CONST_API Cirque_PersistentStorageApi;

#endif  //__CIRQUE_PERSISTENT_STORAGE_API_H__
