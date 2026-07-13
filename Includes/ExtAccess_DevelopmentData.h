/** @file
 *  A handler of an Extended Access address space for access to large buffers of data, like images.
 *  
 *  The development data address space begins with an address of 0x3000_0000 and
 *  is split into different areas in the form of: 0x3ABB_CCCC, where
 *  - A: Index to differentiate between different images, if multiple exist
 *  - BB: Type of data represented, (see @ref ExtAccess_DevelopmentDataType_t)
 *  - CCCC: A 64KB area of addressable space, capable of addressing large images
 *
 *  @section host_access Accessing Image Data from Host
 *
 *  To access one of these images from the host, you need to first tell it what you want to get.
 *  The firmware will then try to capture the next frame of data you request. When it is ready,
 *  the host can read it out. When the Host has read all the data, or is otherwise done with it,
 *  the host tells the firmware it is done. If another frame is desired, the host can say it is
 *  done with the current frame and it wants to request another in the same transaction.
 *  -# Host requests a frame of data (eg a PreComp image)
 *      - The write address can be formed using the @ref EXT_ACCESS_DEV_DATA_TYPE_TO_ADDR macro. In
 *        this case, EXT_ACCESS_DEV_DATA_TYPE_TO_ADDR(ExtAccess_DevelopmentData_PreComp, 0) would
 *        produce the address 0x3003_0000.
 *      - Host performs an extended write to 0x3003_0000 using the @ref ExtAccess_DevData_SetHeader_t
 *        structure where the @ref ExtAccess_DevData_SetHeader_t.requestData byte is set to 0x01.
 *      - The I2C traffic would be: <I2C address | write>, 00, 09, 00, 00, 03, 30, 02, 00, 01, 00, 3F
 *  -# Host waits for data to be available
 *  -# Host gets length of data. This only needs to be done once, or never if the length is known.
 *      - The first two bytes of the read address contain the length. In this case, 0x3003_0000 - 0x3003_0001.
 *      - Host performs an extended read of 2 bytes from 0x3003_0000
 *      - The I2C traffic would be: <I2C address | write>, 01, 09, 00, 00, 03, 30, 02, 00, <I2C address | read>,
 *        05, 00, length(Least Significant Byte), length(Most Significant Byte), checksum byte.
 *  -# Host reads image data out, in whole or in segments.
 *      - Host performs an extended read of all or several reads of smaller length, starting from address
 *        0x3003_0002. If read, for example, in segments of 64 bytes, you would perform reads starting
 *        at addresses 0x3003_0002, 0x3003_0042, 0x3003_0082, etc. until everthing had been read.
 *  -# Host tells the device it is done with the image. It can also request another.
 *      - Host performs an extended write to 0x3003_0000 using the @ref ExtAccess_DevData_SetHeader_t
 *        structure where the @ref ExtAccess_DevData_SetHeader_t.doneWithData byte is set to 0x01.
 *      - If the host wishes to request another image at the same time, they simply set the
 *        @ref ExtAccess_DevData_SetHeader_t.requestData byte to 0x01, leaving the
 *        @ref ExtAccess_DevData_SetHeader_t.doneWithData byte set to 0x01.
 *      - The I2C traffic for just clearing use would be: <I2C address | write>, 00, 09, 00, 00, 03, 30, 02, 00, 00, 01, 3F
 *      - The I2C traffic for clearing and requesting another would be: <I2C address | write>, 00, 09, 00, 00, 03, 30, 02, 00, 01, 01, 40
 *
 *
 *  @section device_use Using on Device
 *
 *  To use this Extended Access handler on a device, you must do the following:
 *  -# Properly setup and use @ref Plugin_FrameGrabber.
 *  -# Create the @ref ExtAccess_DevelopmentData_Context global variable in your project.
 *      - It must be populated with a pointer to an array of @ref Plugin_FrameGrabberContext_t handles.
 *        The index corresponds to the index field of the development data address. See above.
 *      - The size of that array must also be recorded in @ref ExtAccess_DevData_Context_t.frameGrabberIndexCount.
 *  -# Ensure @ref CRQ_HidFunctions_t.Init is called with the @ref Sensor_t structure containing
 *     the active comp image pointer.
 *  -# Place @ref ExtAccess_DevelopmentData in the @ref ExtAccessTopLevelHandlers array used by
 *     @ref HidHandler_ExtendedAccess.
 *      - Make sure it is at the correct index, corresponding to the value of @ref ExtAccess_Development.
 *
 */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EXT_ACCESS_DEVELOPMENT_DATA_H__
/** @cond GUARD_MACRO */
#define __EXT_ACCESS_DEVELOPMENT_DATA_H__ /**< Guard macro */
/** @endcond */

#include "HidHandler_ExtendedAccess.h"
#include "Plugin_FrameGrabber.h"
    

/** An 8-bit enum to be used to set the data type
 *  of an extended address to the Development Data address.
 */
typedef enum {
    ExtAccess_DevelopmentData_RSVD = 0,       /**< Reserved for future use */
    ExtAccess_DevelopmentData_Comp = 1,       /**< Read the data for the compensation image*/

    ExtAccess_DevelopmentData_LiveImageFirst = 2,   /**< Start index of Live image values */
    ExtAccess_DevelopmentData_PreDemux = 2,   /**< Read the live image data at the pre-demux stage */
    ExtAccess_DevelopmentData_PreComp = 3,    /**< Read the live image data at the pre-compensation stage */
    ExtAccess_DevelopmentData_PostComp = 4,   /**< Read the live image data at the post-compensation stage */
    ExtAccess_DevelopmentData_LiveImageLast = ExtAccess_DevelopmentData_PostComp,   /**< Stop index of live image values */

    ExtAccess_DevelopmentData_FactoryComp = 5,/**< Read the active FactoryComp image */
    ExtAccess_DevelopmentData_BuiltInFactoryComp = 6,/**< Read the BuiltIn FactoryComp image, if any. */

    ExtAccess_DevelopmentData_Max,            /**< Maximum value */
    ExtAccess_DevelopmentData_Reserved = 0xFF /**< Reserved value */
} ExtAccess_DevelopmentDataType_t;

/** Left-shift amount for Development Data Type */
#define EXT_ACCESS_DEV_DATA_TYPE_ADDR_SHIFT (16)
/** Left-shift amount for Development Data Index Value */
#define EXT_ACCESS_DEV_INDEX_ADDR_SHIFT (24)
/** Helper macro to turn index and @ref ExtAccess_DevelopmentDataType_t into a base address */
#define EXT_ACCESS_DEV_DATA_TYPE_TO_ADDR(type, index) (((type << EXT_ACCESS_DEV_DATA_TYPE_ADDR_SHIFT) & 0x00FF0000u) | ((index << EXT_ACCESS_DEV_INDEX_ADDR_SHIFT) & 0x0F000000) | EXT_ACCESS_TOP_LEVEL_TO_ADDR(ExtAccess_Development))

/** Helper macro to extract index from base address */
#define EXT_ACCESS_DEV_GET_INDEX_FROM_ADDR(addr) (((addr) >> EXT_ACCESS_DEV_INDEX_ADDR_SHIFT) & 0xF)
/** Helper macro to extract data type from base address */
#define EXT_ACCESS_DEV_GET_TYPE_FROM_ADDR(addr) (((addr) >> EXT_ACCESS_DEV_DATA_TYPE_ADDR_SHIFT) & 0xFF)
/** Helper macro to extract offset from base address */
#define EXT_ACCESS_DEV_GET_OFFSET_FROM_ADDR(addr) ((uint16_t)((addr) & 0xFFFF))

/** Helper macro to convert between live image types and @ref Plugin_FrameGrabberCommands_t types */
#define EXT_ACCESS_DEV_LIVE_TYPE_TO_FRAME_GRABBER_TYPE(type) (1 << (type - ExtAccess_DevelopmentData_LiveImageFirst))

/** Header structure to be used during a SetReport */
typedef struct {
    uint8_t requestData;    /**< Boolean stating to request data */
    uint8_t doneWithData;   /**< Boolean stating that any currently held buffer may be released */
} ExtAccess_DevData_SetHeader_t;

/** Global data needed to access various frame types within a project */
typedef struct {
    uint8_t                         frameGrabberIndexCount; /**< Number of entries in frameGrabberArray */
    Plugin_FrameGrabberContext_t    *frameGrabberArray;     /**< Array of Frame Grabber handles. Index corresponds to Development Data's index */
} ExtAccess_DevData_Context_t;
    

/** This handler function will be called to handle top level Extended Address calls
 *  as received from the Host. (eg Input, Output, and Feature reports)
 * 
 *  This must properly handle all Hid_RequestType_t values. If one type is not
 *  applicable, return an error without altering data or size.
 *
 *  @param sensor A pointer to the sensor object associated with this HID instance
 *  @param requestType The Request type
 *  @param data Data of the transaction
 *  @param size A pointer to the size of data
 *  @param responseData A buffer to put response data into and the length of the
 *      response buffer.
 */
osStatus ExtAccess_DevelopmentData(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    );

/** Project-provided data structure specifying needed global data */
extern ExtAccess_DevData_Context_t * const ExtAccess_DevelopmentData_Context;

#endif // __EXT_ACCESS_DEVELOPMENT_DATA_H__

#ifdef __cplusplus
}
#endif
