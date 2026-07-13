#ifdef __cplusplus
extern "C" {
#endif

/**
 ******************************************************************************
 * @file    CmdInterfaceHeaderFooters.h
 * @brief   This file contains the command interface headers and footers
 *
 * @date    2017-10-27
 * @copyright (C) 2017 by Cirque Corporation
 *
 * @attention
 *
 * This Software is copyrighted and owned by Cirque Corporation and is being
 * licensed, not sold.  Licensee acknowledges that the Software contains
 * copyrighted and proprietary material and Licensee may not decompile,
 * reverse engineer or otherwise reduce the object code form of the
 * Software.  Licensee may not modify, sell, rent, lease, loan, distribute,
 * or create derivative works based upon the Software in whole or in part.
 * Licensee may not remove any copyright or other proprietary notices from
 * the Software.  Licensee may not copy or reproduce the Software.  Cirque
 * Corporation does not grant any express or implied right to Licensee
 * under any patents, copyrights, trademarks, trade secret or any other
 * intellectual property or proprietary right.
 *
 ******************************************************************************
 */

#ifndef __CMDINTERFACEHEADERFOOTER_H__
/** @cond GUARD_MACRO */
#define __CMDINTERFACEHEADERFOOTER_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>

//----------------------------------------------------------------------------

/**
 * @def QMA_HEADER_ID
 *
 * @brief A macro that defines qma header Identifier
 */
#define QMA_HEADER_ID   {0x55, 0xC3, 0xA5, 0x62}

/**
 * @def QMA_FOOTER_ID
 *
 * @brief A macro that defines qma footer Identifier
 */
#define QMA_FOOTER_ID   {0x66, 0x3C, 0x5A, 0x26}

//----------------------------------------------------------------------------

/**
 * @def ANYMEAS_HEADER_ID
 *
 * @brief A macro that defines anymeas header Identifier
 */
#define ANYMEAS_HEADER_ID   {0x53, 0xBD, 0x28, 0xBB}

/**
 * @def ANYMEAS_FOOTER_ID
 *
 * @brief A macro that defines anymeas footer Identifier
 */
#define ANYMEAS_FOOTER_ID   {0x6A, 0x9C, 0x76, 0x56}


//----------------------------------------------------------------------------

/**
 * @def DBGI_HEADER_ID
 *
 * @brief A macro that defines debug interface header Identifier
 */
#define DBGI_HEADER_ID   {0xE7, 0xB7, 0xA0, 0xED}

/**
 * @def DBGI_FOOTER_ID
 *
 * @brief A macro that defines debug interface footer Identifier
 */
#define DBGI_FOOTER_ID   {0x81, 0xDC, 0x78, 0xA7}

//----------------------------------------------------------------------------

/**
 * @def USERTESTFRAMEWORK_HEADER_ID
 *
 * @brief A macro that defines the user test framework header Identifier
 */
#define USERTESTFRAMEWORK_HEADER_ID   {0x12, 0x34, 0x56, 0x78}

/**
 * @def USERTESTFRAMEWORK_FOOTER_ID
 *
 * @brief A macro that defines the user test framework footer Identifier
 */
#define USERTESTFRAMEWORK_FOOTER_ID   {0x98, 0x76, 0x54, 0x32}

//----------------------------------------------------------------------------

/**
 * @def EASYTESTER_HEADER_ID
 *
 * @brief A macro that defines the easy tester header Identifier
 */
#define EASYTESTER_HEADER_ID   { 0x4D, 0x4E, 0x4F, 0x40 }

/**
 * @def EASYTESTER_FOOTER_ID
 *
 * @brief A macro that defines the easy tester footer Identifier
 */
#define EASYTESTER_FOOTER_ID   { 0xD2, 0xD3, 0xD4, 0xD5 }

//----------------------------------------------------------------------------

/**
 * @def SYSTEMINTERFACE_HEADER_ID
 *
 * @brief A macro that defines the user test framework header Identifier
 */
#define SYSTEMINTERFACE_HEADER_ID   {0xA5, 0x5F, 0x0C, 0xE5}

/**
 * @def SYSTEMINTERFACE_FOOTER_ID
 *
 * @brief A macro that defines the user test framework footer Identifier
 */
#define SYSTEMINTERFACE_FOOTER_ID   {0x5A, 0xF5, 0xC0, 0x5E}

//----------------------------------------------------------------------------

/**
 * @def PANEL_TEST_HW_HEADER_ID
 *
 * @brief A macro that defines the panel test header Identifier
 */
#define PANEL_TEST_HW_HEADER_ID   {0xCE, 0x48, 0x2F, 0xDD}

/**
 * @def PANEL_TEST_HW_FOOTER_ID
 *
 * @brief A macro that defines the panel test footer Identifier
 */
#define PANEL_TEST_HW_FOOTER_ID   {0x02, 0x09, 0x21, 0x89}

//----------------------------------------------------------------------------

/**
 * @def COMET_HEADER_ID
 *
 * @brief A macro that defines the Comet CmdInterface header identifier
 */
#define COMET_HEADER_ID   {0x9F, 0x78, 0xD3, 0xB8}

/**
 * @def COMET_FOOTER_ID
 *
 * @brief A macro that defines the Comet CmdInterface footer identifier
 */
#define COMET_FOOTER_ID   {0xB5, 0x4D, 0xCD, 0xEC}

//----------------------------------------------------------------------------

/**
 * @def EXTACCESSINTERFACE_HEADER_ID
 *
 * @brief A macro that defines the ext access header Identifier
 */
#define EXTACCESSINTERFACE_HEADER_ID   {0xA7, 0x76, 0xBA, 0xE2}

/**
 * @def EXTACCESSINTERFACE_FOOTER_ID
 *
 * @brief A macro that defines the ext access footer Identifier
 */
#define EXTACCESSINTERFACE_FOOTER_ID   {0x7A, 0x67, 0xAB, 0x2E}

//----------------------------------------------------------------------------

/**
 * @def BOOTLOADER_HEADER_ID
 *
 * @brief A macro that defines bootloader header Identifier
 */
#define BOOTLOADER_HEADER_ID   {0x61, 0x29, 0x5F, 0xA8}

/**
 * @def BOOTLOADER_FOOTER_ID
 *
 * @brief A macro that defines bootloader footer Identifier
 */
#define BOOTLOADER_FOOTER_ID   {0x59, 0xAA, 0x07, 0xB3}

//----------------------------------------------------------------------------

/**
 * @def DEVKIT_HEADER_ID
 *
 * @brief A macro that defines dev-kit header Identifier
 */
#define DEVKIT_HEADER_ID   {0x44, 0x45, 0x56, 0x5F} // 'D', 'E', 'V', '_'

/**
 * @def DEVKIT_FOOTER_ID
 *
 * @brief A macro that defines dev-kit footer Identifier
 */
#define DEVKIT_FOOTER_ID   {0x4B, 0x49, 0x54, 0x21} // 'K', 'I', 'T', '!'

//----------------------------------------------------------------------------

/**
 * @def VIRTUAL_AFE_MANAGER_HEADER_ID
 *
 * @brief A macro that defines virtual-afe-manager header Identifier
 */
#define VIRTUAL_AFE_MANAGER_HEADER_ID   {0xDE, 0xAD, 0xBE, 0xEF}

/**
 * @def VIRTUAL_AFE_MANAGER_FOOTER_ID
 *
 * @brief A macro that defines virtual-afe-manager footer Identifier
 */
#define VIRTUAL_AFE_MANAGER_FOOTER_ID   {0xAB, 0xAD, 0xCA, 0xFE}

//----------------------------------------------------------------------------

//----------------------------------------------------------------------------

/**
 * @def XYFTRACK_EVAL_HEADER_ID
 *
 * @brief A macro that defines XYFTrack eval header Identifier
 */
#define XYFTRACK_EVAL_HEADER_ID   {0x27, 0x38, 0x49, 0x5A}

/**
 * @def XYFTRACK_EVAL_FOOTER_ID
 *
 * @brief A macro that defines XYFTrack eval footer Identifier
 */
#define XYFTRACK_EVAL_FOOTER_ID   {0x72, 0x83, 0x94, 0xA5}

//----------------------------------------------------------------------------

#endif // __CMDINTERFACEHEADERFOOTER_H__


#ifdef __cplusplus
}
#endif
