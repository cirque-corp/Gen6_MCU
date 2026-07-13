/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __HID_H__
/** @cond GUARD_MACRO */
#define __HID_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include "cmsis_os.h"
#include "ContactAndGestureData.h"
#include "Sensor.h"
#include "CirqueApi.h"

/** HID Standard request types */
typedef enum {
    HID_Req_Invalid = 0x0,
    HID_Req_Reset = 0x1,
    HID_Req_GetReport = 0x2,
    HID_Req_SetReport = 0x3,
    HID_Req_GetIdle = 0x4,
    HID_Req_SetIdle = 0x5,
    HID_Req_GetProtocol = 0x6,
    HID_Req_SetProtocol = 0x7,
    HID_Req_SetPower = 0x8,         /**< @note This is part of the I2c HID spec, not standard HID */
    HID_Req_VendorDefined = 0xE,
    HID_Req_MAX
} Hid_RequestType_t;

/** HID Standard report types */
typedef enum {
    HID_Rep_Invalid = 0x00,
    HID_Rep_Input = 0x01,
    HID_Rep_Output = 0x02,
    HID_Rep_Feature = 0x03,
    HID_Rep_MAX
} Hid_ReportType_t;

#include "HidReportIds.h"

/** Cirque Input report mode types */
typedef enum {
    Hid_InputReportMode_Relative = (1 << 0),
    Hid_InputReportMode_Absolute = (1 << 1),
    Hid_InputReportMode_Advanced_Relative = (1 << 2),
    Hid_InputReportMode_Advanced_Absolute = (1 << 3),
    Hid_InputReportMode_All = 0xFF,
} Hid_InputReportMode_t;

/** HID power states */
typedef enum {
    HID_power_state_on = 0,
    HID_power_state_sleep = 1,
} Hid_PowerState_t;

/** Cirque Vendor-Specific HID commands*/
typedef enum {
    HID_Cirque_TPDisable_status = 0xCD,
} HID_Cirque_Commands_t;

/** HID context handle */
typedef void * CRQ_HID_t;

/** HID hardware context handle */
typedef void * CRQ_HidHw_t;

/** Structure capable of holding up to 3 sets of pointers and length.
 *  This allows functions to send back a large buffer of pre-allocated
 *  data along with an optional header and footer without the need to
 *  copy everything to a temporary "send" buffer. */
typedef struct {
    uint16_t validCount;    /**< The max number of array items that are valid */
    uint16_t lengths[3];    /**< Array of lengths for the corresponding array of pointers */
    uint8_t * data[3];      /**< Array of pointers to data */
} CRQ_HidData_t;

/** The handler function will be called for all HID request events.
 *  @param requestType The Request type
 *  @param reportType The Report type
 *  @param reportId The user-defined report ID
 *  @param hidData A pointer to a structure that contains input and output data.
 *      If data come through the transaction, it will be in index 0 of data and
 *      lengths. If data is being requested, set the data pointer and lengths
 *      values accordingly, starting from index 0.
 */
typedef
osStatus (*Hid_RequestHandler_t)(
    CRQ_HID_t           handle,
    Hid_RequestType_t   requestType,
    Hid_ReportType_t    reportType,
    uint8_t             reportId,
    CRQ_HidData_t       *hidData
    );

/** This handler function will be called to handle reports of different types
 *  as received from the Host. (eg Input, Output, and Feature reports)
 * 
 *  This must properly handle all Hid_RequestType_t values. If one type is not
 *  applicable, return an error without altering data or size.
 *
 *  @param handle A handle to the host communication interface
 *  @param sensor A pointer to the sensor object associated with this HID instance
 *  @param requestType The Request type
 *  @param hidData A pointer to a structure that contains input and output data.
 *      If data come through the transaction, it will be in index 0 of data and
 *      lengths. If data is being requested, set the data pointer and lengths
 *      values accordingly, starting from index 0.
 */
typedef
osStatus (*Hid_ReportHandler_t)(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    );

/** This holds a function pointer to the handler as well as the ReportID
 *  associated with it.
 */
typedef struct
{
    uint8_t             id;         /**< ReportID */
    Hid_ReportHandler_t Handler;    /**< Report handler function */
} HidHandler_IdHandlerPair_t;

/** This contains the handler arrays to be traversed when an incoming HID
 *  report needs to be processed. Since the arrays can be set at link time,
 *  The size of each array and a pointer to the first element are recorded.
 */
typedef struct
{
    const uint8_t                           outputHandlerCount;     /**< The number of elements in the output handler array */
    const uint8_t                           featureHandlerCount;    /**< The number of elements in the feature handler array */
    const HidHandler_IdHandlerPair_t *const *OutputReportHandlers;  /**< A pointer to an array of output handlers */
    const HidHandler_IdHandlerPair_t *const *FeatureReportHandlers; /**< A pointer to an array of feature handlers */
} Hid_ReportHandlers_t;


/** This will format the given Contact data into a specific report byte-stream
 *
 *  @param hFormatterContext Parameter expected by the formatter function pointer
 *  @param hidHwContext Context to be passed into @ref Cirque_HidHw functions
 *  @param contactData All data required by the function to populate the report
 *  @param outputBuffer A pre-allocated buffer large enough to hold the report
 *  @param bufferLength: On Input: The size of outputBuffer, on Output: the size of the report
 */
typedef
osStatus(*Hid_ReportFormatter_t) (
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
    );

/** This structure is exposed by an input report formatter and is used by
 *  the HID layer code to format and send input reports to the host.
 */
typedef struct {
    uint8_t                 id;                 /**< The report ID this handler is used for */
    Hid_InputReportMode_t   inputReportMode;    /**< The input report mode this handler should be used for */
    Hid_ReportFormatter_t   Formatter;          /**< The function pointer to the formatter */
} Hid_InputFormatter_t;

/** This holds a pointer to the Input Report formatter as well as the context pointer
*  associated with it.
*/
typedef struct Hid_Input_ContextFormatterPair_t
{
    void                        *context;   /**< A pointer to be passed into the Input report's formatter function */
    const Hid_InputFormatter_t  *handler;   /**< Input report handler structure */
} Hid_Input_ContextFormatterPair_t;

/** This structure contains the information necessary to initialize the
 *  HID instance, both generic and HW layers.
 */
typedef struct {
    uint16_t                    vendorId;               /**< The vendorId to be reported by HID */
    uint16_t                    productId;              /**< The productId to be reported by HID */
    uint16_t                    revisionId;             /**< The Revision to be reported by HID. Must be encoded in BCD format */
    char                        *manufacturer;          /**< a Null-terminated string */
    char                        *product;               /**< a Null-terminated string */
    char                        *serialNumber;          /**< a Null-terminated string */
    uint16_t                    maxInputReportLength;   /**< Largest expected Input report length */
    uint16_t                    maxOutputReportLength;  /**< Largest expected Output report length. Can be 0 */
    uint16_t                    maxResponseLength;      /**< Determines how much memory the HID HW layer allocates for a response buffer */
    uint8_t                     reportCount;            /**< Number of reports in Input Report Formatters */
    uint16_t                    reportDescriptorLength; /**< Number of bytes in report descriptor */
    const uint8_t               *reportDescriptor;      /**< Pointer to the report descriptor data */
    Hid_Input_ContextFormatterPair_t *inputReportFormatters;    /**< An array of input report formatters and context pointers. Contains reportCount number of elements */
    Hid_ReportHandlers_t const  *reportHandlers;        /**< A pointer to a report handlers structure */
    bool                        suppressResetResponse;  /**< Don't send any response for a HID reset action */
    uint8_t                     hwId;                   /**< An ID number to be passed to the hardware layer informing it on what HW to use */
} Hid_InitData_t;

/** This structure contains the information necessary to initialize the HW HID instance */
typedef struct {
    CRQ_HID_t                   hHID;                   /**< Handle to host communication instance */
    Hid_RequestHandler_t        HidRequestHandler;      /**< Function pointer to handle generic reports */
    const Hid_InitData_t        *HidInitInfo;           /**< The init data passed into the HID instance */
} Hid_HwInit_t;

/** Retrieve the HID Hw context structure from the HID context structure
 *  @param hHID An initialized HID context structure
 *  @return If non-NULL a valid HID HW context structure
 */
CRQ_HidHw_t GetHidHwContext( CRQ_HID_t hHID );





/** Initialize the HID host communication instance
 *  @param ctx An output structure to contain the instance handle. NULL if error
 */
typedef CRQ_HID_t(*CRQ_HIDInit_t)(
    Sensor_t *sensor,
    const Hid_InitData_t *ctx
    );

/** Delete a HID instance
 *  @param hHID Handle to a valid HID host communication instance
 */
typedef void(*CRQ_HIDDelete_t)(
    CRQ_HID_t   hHID
    );

/** Format and send contact data to the host
*  @param handle Handle to a valid HID host communication instance
*  @param contactData Data containing the information to send to the host
*/
typedef Cirque_Status_t(*CRQ_HIDFormatAndSend_t)(
    CRQ_HID_t   handle,
    Contacts_t  *contactData
    );

/** Get a buffer of memory to use in sending data to the host
*  @param handle Handle to a valid HID host communication instance
*  @param buffer Output, a pointer to the buffer to use.
*  @param bufferSize Output, a pointer to a variable to show the length of the buffer
*/
typedef Cirque_Status_t (*CRQ_HIDGetBuffer_t)(
    CRQ_HID_t   handle,
    uint8_t     **buffer,
    uint16_t    *bufferSize
    );

/** Send an input report formatted byte-stream of data to the HID HW layer
 *  @param handle Handle to a valid HID host communication instance
 *  @param size The number of bytes in the data stream
 *  @param data A pointer to the data stream to send
 *  @return Cirque_OK if successful, otherwise error.
 */
typedef Cirque_Status_t (*CRQ_HIDPendInputReport_t) (
    CRQ_HID_t   handle,
    uint16_t    size,
    uint8_t     *data
    );


/** HID API function set */
typedef struct
{
    CRQ_HIDInit_t               Init;           /**< Initialize HID instance and hardware */
#if (NO_HID_DELETE == 0)
    CRQ_HIDDelete_t             Delete;         /**< Delete HID instance */
#endif
    CRQ_HIDFormatAndSend_t      FormatAndSend;  /**< Format provided data and send HID report */
    CRQ_HIDGetBuffer_t          GetBuffer;      /**< Retrieve HW buffer to place HID response in */
    CRQ_HIDPendInputReport_t    PendInputReport;/**< Pend an input report to the HID HW layer */
} CRQ_HidFunctions_t;

/** Library-provided HID function set */
extern const CRQ_HidFunctions_t   Cirque_Hid;




/** Initialize the HW layer of the HID communication interface
 *  @param initData Settings and data needed by the HID communication HW layer
 *  @return A non-NULL handle to an initialized instance, NULL if failed
 */
typedef
CRQ_HidHw_t(*CRQ_HIDHwInit_t) (
    Hid_HwInit_t    *initData
    );

/** Deinitialize the HW layer of the HID communication interface
 *  @param handle A valid HID HW communication handle
 */
typedef
void(*CRQ_HIDHwDeinit_t)(
    CRQ_HidHw_t     handle
    );

/** Reset the HW layer of the HID communication interface
 *  @param handle A valid HID HW communication handle
 */
typedef
void(*CRQ_HIDHwReset_t)(
    CRQ_HidHw_t     handle
    );

/** Send a formatted byte-stream of data to the host
 *  @param handle A valid HID HW communication handle
 *  @param size The number of bytes in the data stream
 *  @param data A pointer to the data stream to send
 */
typedef
Cirque_Status_t(*CRQ_HIDHwPendData_t) (
    CRQ_HidHw_t     handle,
    uint16_t        size,
    uint8_t         *data
    );

/** Get a buffer of memory to use in responses back to the host
 *  @param handle A valid HID HW communication handle
 *  @param buffer A double pointer to receive a buffer pointer
 *  @param bufferSize A pointer to a value to receive the size of the buffer retrieved
 */
typedef
Cirque_Status_t(*CRQ_HIDHwGetBuffer_t) (
    CRQ_HidHw_t     handle,
    uint8_t         **buffer,
    uint16_t        *bufferSize
    );

/** Clear any pending data in the HW layer
 *  @param handle A valid HID HW communication handle
 */
typedef
Cirque_Status_t(*CRQ_HIDHwClear_t) (
    CRQ_HidHw_t     handle
    );

/** Get number of bytes of available space in Pend buffer
 *  @param handle A valid HID HW communication handle
 */
typedef
size_t(*CRQ_HIDHwGetPendSize_t) (
    CRQ_HidHw_t     handle
    );

/** HID hardware layer API function set */
typedef struct
{
    CRQ_HIDHwInit_t         Init;       /**< Initialize HID hardware */
#if (NO_HID_DELETE == 0)
    CRQ_HIDHwDeinit_t       Delete;     /**< Shutdown HID hardware */
#endif
    CRQ_HIDHwReset_t        Reset;      /**< Reset the HID hardware */
    CRQ_HIDHwPendData_t     PendData;   /**< Send formatted report data */
    CRQ_HIDHwGetBuffer_t    GetBuffer;  /**< Retrieve HW buffer to place HID response in */
    CRQ_HIDHwClear_t        Clear;      /**< Clear any pending requests */
    CRQ_HIDHwGetPendSize_t  GetPendSize;/**< Get the number of bytes available in the pend buffer */
} CRQ_HidHwFunctions_t;

/** Project-provided HW layer abstraction for HID.
 *  For HID over I2C, you can use @ref Cirque_HidHw_I2c
 */
extern const CRQ_HidHwFunctions_t * CONST_API Cirque_HidHw;

/** A project-supplied function for HID to call when a power state
 *  transition event occurs.
 *  @param state A value indicating what state the system should transition to
 */
void Cirque_HidPowerTransition( Hid_PowerState_t state );

#endif //__HID_H__


#ifdef __cplusplus
}
#endif
