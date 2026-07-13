/** @file */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EXT_ACCESS_PERIPHERAL_INTERFACES_H__
/** @cond GUARD_MACRO */
#define __EXT_ACCESS_PERIPHERAL_INTERFACES_H__ /**< Guard macro */
/** @endcond */

#include "HidHandler_ExtendedAccess.h"

/**
 * @enum ExtAccess_PeripheralInterface_t
 *
 * @brief Values that represent Extended access peripheral interfaces
 */
typedef enum
{
    ExtAccess_PeripheralInterfaces_GPIO = 0,       /**< Read-write of GPIO memory space */
    ExtAccess_PeripheralInterfaces_I2C = 1,       /**< Read-write of I2c memory space */

	ExtAccess_PeripheralInterfaces_Max,				/**< Maximum value */
    ExtAccess_PeripheralInterfaces_Reserved = 0xF		/**< Reserved value */

} ExtAccess_PeripheralInterface_t;

/**
 * @enum ExtAccess_PeripheralInterfaces_AccessTypes
 *
 * @brief Values that represent extended access peripheral interfaces access types
 */
typedef enum
{
	ExtAccess_PeripheralInterfaces_ReadOnlyAccess = 0,
	ExtAccess_PeripheralInterfaces_WriteOnlyAccess,
	ExtAccess_PeripheralInterfaces_ReadWriteAccess,

} ExtAccess_PeripheralInterfaces_AccessTypes;

/**
 * ExtAccess_PeripheralRegionInfo_t
 *
 * @brief An extended access peripheral region information t.
 */
typedef struct ExtAccess_PeripheralRegionInfo_t
{
	uint8_t* pRegionAddressBase;							/**< The region address base */
	uint32_t regionSize;									/**< Size of the region */
	uint8_t* pDataMask;										/**< Pointer to the data mask */
	ExtAccess_PeripheralInterfaces_AccessTypes accessType; 	/**< The access type */

} ExtAccess_PeripheralRegionInfo_t;

///** Macro to build ExtAccess Peripheral Interface address */
#define EXT_ACCESS_PERIPHERAL_INTERFACE_ADDR(region, registerSet, offset)(((ExtAccess_Peripheral << 28) & 0xF0000000) | ((region << 24) & 0x0F000000) | ((registerSet << 16) & 0x00FF0000) | (offset & 0x0000FFFF))

/**
 * @typedef bool (*PeripheralInterfaceProcessor)(void* pInterfaceProcessorInfo, uint32_t region, ExtAccess_PeripheralRegionInfo_t* pRegionInfo)
 *
 * @brief Defines an alias representing information describing the region
 */
typedef bool (*PeripheralInterfaceProcessor)(void* pInterfaceProcessorInfo,
									   uint32_t region,
									   ExtAccess_PeripheralRegionInfo_t* pRegionInfo);

/**
 * @typedef void (*PeripheralInterfaceSetWritten)(void* pInterfaceProcessorInfo)
 *
 * @brief Defines an alias representing information describing the interface processor
 */
typedef void (*PeripheralInterfaceSetWritten)(void* pInterfaceProcessorInfo);

/**
 * @typedef bool (*PeripheralInterfaceGetWritten)(void* pInterfaceProcessorInfo)
 *
 * @brief Defines an alias representing information describing the interface processor
 */
typedef bool (*PeripheralInterfaceGetWritten)(void* pInterfaceProcessorInfo);

/**
 * ExtAccess_PeripheralInterface_ProcessInfo_t
 *
 * @brief An extent access peripheral interface process information t.
 */
typedef struct ExtAccess_PeripheralInterface_ProcessInfo_t
{
	ExtAccess_PeripheralInterface_t InterfaceType;		/**< Type of the interface */
	PeripheralInterfaceProcessor InterfaceProcessor;		/**< The interface processor */
	void* pInterfaceProcessorInfo;					/**< Information describing the interface processor */
	PeripheralInterfaceSetWritten InterfaceSetWritten;	/**< The interface set written function pointer */
	PeripheralInterfaceGetWritten InterfaceGetWritten;	/**< The interface get written function pointer */

} ExtAccess_PeripheralInterface_ProcessInfo_t;

/**
 * @fn void ExtAccess_PeripheralInterfaces_Init( ExtAccess_PeripheralInterface_ProcessInfo_t** Processors, uint32_t pProcessorsSize);
 *
 * @brief Extended access peripheral interfaces initialize
 *
 * @param [in,out] Processors	   If non-null, the processors.
 * @param 		   pProcessorsSize Size of the processors.
 */
void ExtAccess_PeripheralInterfaces_Init(
		ExtAccess_PeripheralInterface_ProcessInfo_t** Processors,
		uint32_t pProcessorsSize);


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
 *      response buffer. On return the length of valid data.
 */
osStatus ExtAccess_PeripheralInterfaces(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    );

#endif // __EXT_ACCESS_PERIPHERAL_INTERFACES_H__

#ifdef __cplusplus
}
#endif
