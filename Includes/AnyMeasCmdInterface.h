#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    AnyMeasCmdInterface.h
 * @brief   This file contains the implementation of the AnyMeasCmdInterface
 * 		    interface
 *
 * @date    2018-11-14
 * @copyright (C) 2018 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#ifndef __ANYMEASINTERFACE_H__
/** @cond GUARD_MACRO */
#define __ANYMEASINTERFACE_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

#include "CmdInterface.h"

/**
 * Values that represent AnyMeas array types
 */
typedef enum AnyMeas_ArrayTypes
{
	ANYMEAS_ARRAY_RUSHMORE_ANYMEAS_INFO = 0,	/**< The Rushmore AnyMeas Info Array enum value. */
	ANYMEAS_ARRAY_RUSHMORE_ELECTRODE_CFG = 1,   /**< The Rushmore Electrode Config Array enum value. */
	ANYMEAS_ARRAY_RUSHMORE_ADC_CFG = 2,			/**< The Rushmore ADC Config Array enum value. */
	ANYMEAS_ARRAY_RUSHMORE_RESULTS = 3,			/**< The Rushmore Meas Result Array enum value. */

	ANYMEAS_ARRAY_FLARE_ANYMEAS_INFO = 10,		/**< DEPRECATED: The Flare AnyMeas Info Array enum value. */
	ANYMEAS_ARRAY_FLARE_ELECTRODE_CFG = 11,		/**< DEPRECATED: The Flare Electrode Config Array enum value. */
	ANYMEAS_ARRAY_FLARE_ADC_CFG = 12,			/**< DEPRECATED: The Flare ADC Config Array enum value. */
	ANYMEAS_ARRAY_FLARE_ADC_OFFSET = 13,		/**< DEPRECATED: The Flare ADC Offset Array enum value. */
	ANYMEAS_ARRAY_FLARE_RESULTS = 14,			/**< DEPRECATED: The Flare Meas Result Array enum value. */

	ANYMEAS_ARRAY_COMET_ANYMEAS_INFO = 20,		/**< The Comet AnyMeas Info Array enum value. */
	ANYMEAS_ARRAY_COMET_ELECTRODE_CFG = 21,		/**< The Comet Electrode Config Array enum value. */
	ANYMEAS_ARRAY_COMET_ADC_CFG = 22,			/**< The Comet ADC Config Array enum value. */
	ANYMEAS_ARRAY_COMET_RESULTS = 23,			/**< The Comet Meas Result Array enum value. */

	ANYMEAS_ARRAY_OLYMPUS_ANYMEAS_INFO = 30,	/**< The Olympus AnyMeas Info Array enum value. */
	ANYMEAS_ARRAY_OLYMPUS_PATTERN = 31,			/**< The Olympus Pattern Array enum value. */
	ANYMEAS_ARRAY_OLYMPUS_ELECTRODE = 32,		/**< The Olympus Electrode Array enum value. */
	ANYMEAS_ARRAY_OLYMPUS_OFFSET = 33,			/**< The Olympus Offset Array enum value. */
	ANYMEAS_ARRAY_OLYMPUS_MISC = 34,			/**< The Olympus Miscellaneous Array enum value. */
    ANYMEAS_ARRAY_OLYMPUS_RESULTS = 35,			/**< The Olympus Meas Result Array enum value. */
    ANYMEAS_ARRAY_OLYMPUS_FILTER_WF_CFG = 36,   /**< The Olympus Filter and Waveform configuration enum value. */
    ANYMEAS_ARRAY_OLYMPUS_FILTER_DATA = 37,     /**< The Olympus Filter Data enum value. */
    ANYMEAS_ARRAY_OLYMPUS_WF_DATA = 38,         /**< The Olympus Waveform Data enum value. */

	ANYMEAS_ARRAY_UNUSED = 255,					/**< The Unused Array enum value. */

} AnyMeas_ArrayTypes;

/**
 * Values that represent AnyMeas commands
 */
typedef enum AnyMeas_Command
{
    ANYMEAS_CMD_READ_INTERFACE_INFO = 0,        /**< An enum constant representing the anymeas command read interface info option */
    ANYMEAS_CMD_WRITE_INTERFACE_INFO = 1,       /**< An enum constant representing the anymeas command write interface info option */
    ANYMEAS_CMD_START_ANYMEAS = 2,		        /**< An enum constant representing the anymeas command start anymeas option */
    ANYMEAS_CMD_STOP_ANYMEAS = 3,		        /**< An enum constant representing the anymeas command stop anymeas option */
    ANYMEAS_CMD_SAVE_ANYMEAS_STATE = 4,         /**< An enum constant representing the anymeas command save anymeas state option */
    ANYMEAS_CMD_RESTORE_ANYMEAS_STATE = 5,      /**< An enum constant representing the anymeas command restore anymeas state option */
    ANYMEAS_CMD_READ_ARRAY = 6,                 /**< An enum constant representing the anymeas command read array option */
    ANYMEAS_CMD_WRITE_ARRAY = 7,                /**< An enum constant representing the anymeas command write array option */
    ANYMEAS_CMD_INVALID = 255					/**< An enum constant representing the anymeas command invalid option */	

} AnyMeas_Command;

/**
 * Values that represent AnyMeas responses
 */
typedef enum AnyMeas_Response
{
    ANYMEAS_RESP_SUCCESS = 0,			/**< An enum constant representing the anymeas resp success option */
    ANYMEAS_RESP_CHECKSUM_ERROR = 1,	/**< An enum constant representing the anymeas resp checksum error option */
    ANYMEAS_RESP_INVALID_OPERAND = 2,   /**< An enum constant representing the anymeas resp invalid operand option */
    ANYMEAS_RESP_NO_STORAGE = 3,        /**< An enum constant representing the anymeas resp no storage option */
    ANYMEAS_RESP_STORAGE_EMPTY = 4,     /**< An enum constant representing the anymeas resp storage empty option */
    ANYMEAS_RESP_STORAGE_ERROR = 5,     /**< An enum constant representing the anymeas resp storage empty option */

} AnyMeas_Response;

/**
 * any meas interface information t.
 */
typedef struct AnyMeasInterfaceInfo_t AnyMeasInterfaceInfo_t;

/**
 * any meas command interface funcs t.
 */
typedef struct AnyMeasCmdInterfaceFuncs_t
{
	/** Pointer to the Read Interface Info function */
	void(*ReadInterfaceInfoFunc)(AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface);
	/** Pointer to the Write Interface Info function */
	void(*WriteInterfaceInfoFunc)(AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface);
	/** Pointer to the Start AnyMeas function */
	void(*StartAnyMeasFunc)(AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface);
	/** Pointer to the Stop AnyMeas function */
	void(*StopAnyMeasFunc)(AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface);
	/** Pointer to the Persist AnyMeas function  */
	void(*PersistAnyMeasFunc)(AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface);
	/** Pointer to the Restore AnyMeas function */
	void(*RestoreAnyMeasFunc)(AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface);
	/** Pointer to the Read AnyMeas Array function */
	void(*ReadAnyMeasArrayFunc)(AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface);
	/** Pointer to the Write AnyMeas Array function */
	void(*WriteAnyMeasArrayFunc)(AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface);

} AnyMeasCmdInterfaceFuncs_t;

/**
 * @fn bool AnyMeasCmdInterface_ProcessCommand( AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface );
 *
 * @brief Any meas interface process command
 *
 * @param [in,out] pAnyMeasInterfaceInfo If non-null, information describing any meas interface.
 * @param [in,out] pCmdInterface		 If non-null, the command interface.
 *
 * @return True if it succeeds, false if it fails.
 */
bool AnyMeasCmdInterface_ProcessCommand( AnyMeasInterfaceInfo_t* pAnyMeasInterfaceInfo, CmdInterface_Info_t* pCmdInterface );

/**
 * @fn void AnyMeasCmdInterface_GenSimpleResponse(CmdInterface_Info_t* pCmdInterface, uint8_t Response);
 *
 * @brief Any meas command interface generate simple response
 *
 * @param [in,out] pCmdInterface If non-null, the command interface.
 * @param 		   Response		 The response.
 */
void AnyMeasCmdInterface_GenSimpleResponse(CmdInterface_Info_t* pCmdInterface, uint8_t Response);


/**
 * @fn void AnyMeasCmdInterface_SendByteBuffer( uint8_t* pBuffer, uint32_t numBytes );
 *
 * @brief A project-defined function used by the Anymeas interface to send response data.
 *
 * @param [   out] pBuffer A buffer of data to be sent out the interface
 * @param          numBytes The number of valid bytes in pBuffer to send
 */
void AnyMeasCmdInterface_SendByteBuffer( uint8_t* pBuffer, uint32_t numBytes );

#endif // __ANYMEASINTERFACE_H__

#ifdef __cplusplus
}
#endif
