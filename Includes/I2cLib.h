/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __I2C_LIB_H__
/** @cond GUARD_MACRO */
#define __I2C_LIB_H__ /**< Guard macro */
/** @endcond */

#include "cmsis_os.h"
#include "CirqueApi.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#if !defined(I2C_RX_BUFFER_SIZE)
#define I2C_RX_BUFFER_SIZE          (550)   /**< Size of maximum Cirque I2C HID transfer */
#endif

/** I2c context handle */
typedef void * I2cHandle;

/** Callback function when a master write operation is being done
 *  @param handle Instance of the HostComm HW instance using I2C
 *  @param data Pointer to the incomming master write data
 *  @param length Number of valid bytes in data buffer
 */
typedef
osStatus(*I2c_MasterWriteCallback_t) (
    void        *handle,
    uint8_t     *data,
    uint16_t    length
    );

/** Callback function when a master read operation is started
 *  @param handle Instance of the HostComm HW instance using I2C
 *  @param data Output, pointer to the outgoing master read data
 *  @param length Input: the number of bytes requested, Output: actual number of bytes in data buffer
 *  @param isThereMore An output parameter to indicate to the HW layer to call this function again
 *         after length bytes of data has been sent to the I2C master
 */
typedef
osStatus(*I2c_MasterReadCallback_t) (
    void        *handle,
    const uint8_t **data,
    uint16_t    *length,
    bool        *isThereMore
    );

/** Callback function when a master read operation completes
 *  @param handle Instance of the HostComm HW instance using I2C
 *  @param bytesSuccessfullyTransmitted The number of bytes ACK'd by the master
 */
typedef
osStatus(*I2c_MasterReadDoneCallback_t) (
    void        *handle,
    uint16_t    bytesSuccessfullyTransmitted
    );

/** Initialization data needed by the I2c_Init function */
typedef struct {
    uint8_t                         i2cHwInstance;      /**< 0-based number of I2C HW block to initialize */
    uint16_t                        i2cAddress;         /**< I2C address the HW should respond to (10-bit or 7-bit format) */
    void                            *callbackParam;     /**< Handle to be used when calling callback functions */
    I2c_MasterWriteCallback_t       WriteCallback;      /**< Function pointer to write callback */
    I2c_MasterReadCallback_t        ReadCallback;       /**< Function pointer to read callback */
    I2c_MasterReadDoneCallback_t    ReadDoneCallback;   /**< Function pointer to read complete callback */
    size_t                          bufferSize;         /**< The max size of transaction expected to this address. If @ref I2c_InitData_t.receiveBuffer is set, this indicates the buffer's length. */
    uint8_t                         *receiveBuffer;     /**< Compile-time allocated Receive Buffer. If this is populated, its size is indicated by @ref I2c_InitData_t.bufferSize */
} I2c_InitData_t;



/** Initialize the I2C hardware
 *  @param initData Data needed for initialization
 */
I2cHandle I2c_Init( I2c_InitData_t *initData );


/** Delete an instance of I2C HW
 *  @param hI2c Handle to an initialized instance
 */
osStatus I2c_Delete( I2cHandle hI2c );

/** Get a buffer to be used for I2c communications
 *  @param hI2c Handle to an initialized instance
 *  @param buffer Output, pointer to buffer
 *  @param size Output, size of buffer
 */
osStatus I2c_GetBuffer(
    I2cHandle   hI2c,
    uint8_t     **buffer,
    uint16_t    *size
    );

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
/** Get the diagnostic count of the times the i2c has been reset in the missed NACK workaround */
uint16_t I2c_GetResetCount();
#endif

#endif //__I2C_LIB_H__


#ifdef __cplusplus
}
#endif
