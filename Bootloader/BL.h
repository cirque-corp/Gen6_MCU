/*--------------------------------------------------------------------------*\

    Filename       : BL.h
    Description    : The Argo boot loader

  ------------------
    Date           : 05/02/2013
    Copyright      : (C) 2013 by Cirque Corporation
    Author         : John Lagerquist

    This Software is copyrighted and owned by Cirque Corporation and is being
    licensed, not sold.  Licensee acknowledges that the Software contains
    copyrighted and proprietary material and Licensee may not decompile,
    reverse engineer or otherwise reduce the object code form of the
    Software.  Licensee may not modify, sell, rent, lease, loan, distribute,
    or create derivative works based upon the Software in whole or in part.
    Licensee may not remove any copyright or other proprietary notices from
    the Software.  Licensee may not copy or reproduce the Software.  Cirque
    Corporation does not grant any express or implied right to Licensee
    under any patents, copyrights, trademarks, trade secret or any other
    intellectual property or proprietary right.

\*--------------------------------------------------------------------------*/

#ifndef __BL_H_INCL__
#define __BL_H_INCL__
#include <stdint.h>
#include "NV_err.h"
#include "BL_status.h"

typedef void(*fn_entry_point)(void);

typedef enum
{
    BL_cmd_write               = 0, // only available in bootloader
    BL_cmd_flush               = 1, // only available in bootloader
    BL_cmd_validate            = 2, // only available in bootloader
    BL_cmd_reset               = 3, // available in both bootloader and target image
    BL_cmd_format_image        = 4, // only available in bootloader
    BL_cmd_format_region       = 5, // only available in bootloader
    BL_cmd_invoke_bootloader   = 6, // only available in target image
    BL_cmd_write_memory        = 7, // only available in target image
    BL_cmd_read_memory         = 8, // only available in target image
    //BL_cmd_erase_bootloader    = 0x86 // nuke the bootloader to reset the security settings, jtag require to recover
#if (SECURE_BL_MODE == 1)
	BL_cmd_copy_selector_message = 9, // available in both bootloader and target image
	BL_cmd_send_selector_message = 10,// available in both bootloader and target image
	BL_cmd_done_with_selector_message = 11,// available in both bootloader and target image
    BL_cmd_read_unique_data = 12,// available in both bootloader and target image
    BL_cmd_get_fw_hash = 13,// available in both bootloader and target image
#endif //(SECURE_BL_MODE == 1)
#if (HID_BL_STATUS_INPUT_REPORT == 1)
	BL_cmd_status_reporting = 14,// only available in bootloader
#endif
} BL_cmd;

typedef struct
{
    uint16_t HID_desc_address;   // the hid descriptor address to use
    uint8_t  I2C_address;        // the I2C address to use
    uint8_t  report_id;          // the report id to use
} BL_I2C_config;

typedef struct BL_HID_config
{
    uint16_t VID;				// The Vendor ID the bootloader should use
    uint16_t PID;				// The Product ID the bootloader should use
} BL_HID_config;

// this struct describes a contiguous NV region
typedef struct
{
    uint32_t region_offset;         // offset relative to the start of the image in NV memory
    uint32_t region_size;           // the size of the image
    uint32_t region_chksum;         // the Fletcher32 checksum of the image
} BL_region_header;

// there is one application header per image, the header(s) are located at:
//    BL_img1_offset and BL_img2_offset if applicable
typedef struct
{
    uint32_t dual_image:1;
    uint32_t n_fixed_pages:4;
#if (SECURE_BL_MODE == 1)
	uint32_t is_secure:1;
	uint32_t rsvd:2;
#else
    uint32_t rsvd:3;
#endif //(SECURE_BL_MODE == 1)
    uint32_t n_regions:8;
    uint32_t sequence_cntr:16;
} BL_ctrl;

typedef struct
{
    void (*entry_point)(void);  // the entry point of the application - 4 bytes
    BL_ctrl  ctrl;              // the control data - 4 bytes
    uint32_t extra_data;        // the extra data - 4 bytes
    uint32_t hdr_chksum;        // the header checksum - 4 bytes
} BL_image_header;

typedef enum
{
    BL_mode_single,
    BL_mode_dual
} BL_mode_t;

typedef enum
{
    BL_validate_hdrs,
    BL_validate_imgs
} BL_validation_type;

typedef enum
{
    BL_invalid,
    BL_valid
} BL_validate_result;

/** 
 * Return the I2C configuration parameters stored with the 
 * active image.  If the active image is invalid, return the 
 * default settings. 
 * 
 * @return BL_I2C_config
 */
extern BL_I2C_config BL_get_I2C_config(void);

/** 
 * Process messages from the host.   
 *  
 * @param cmd - the boot loader command 
 * @param buf - the message buffer 
 * @param size - the buffer size 
 */
extern void BL_msg_process(uint8_t cmd, uint8_t const *buf, uint32_t size);

/** 
 * The init function validates the image or images in dual image 
 * mode and returns the entry point corresponding to the most 
 * recent valid image. 
 * 
 * 
 * @return fn_entry_point - function pointer to the entry point
 */
extern fn_entry_point BL_init(void);

/** 
 * Return the last error code
 * 
 * 
 * @return NV_err
 */
extern NV_err BL_get_last_err(void);

#if (SECURE_BL_MODE == 1)
extern void BL_PrepareForReset(void);
#endif
extern void BL_reset(void);
extern void BL_interface_init(void);
extern int BL_enter_bootloader_check( void );
extern BL_validate_result BL_validate_all_regions( uint32_t num_of_regions );


#ifndef BL_PERSIST_RAM
#define BL_PERSIST_RAM
#endif
extern BL_PERSIST_RAM BL_status BL_stat;

#define BL_DEFAULT_VID 0x0488
#define BL_DEFAULT_PID 0xD0C0
#define BL_OLY1P2_DEFAULT_PID 0xD0C1

#define BL_INVALID_HID_DESC_ADDR 0xFFFF
#define BL_INVALID_I2C_ADDR 0xFF

// ASCII sentinel values ('Bl' and 'Im')
// Allow default HID Descriptor and I2C address by using 0xFFFF and 0xFF
// Disable dual image support
// Support custom VID/PID
// Support DR
// Support HID Reset
#define BL_ver_9 0x09

// Remove emergency halt code if button is pressed
#define BL_ver_10 0x10

// Image checksum at every boot
// Flush cmd checks image before writing to flash
#define BL_ver_11 0x11 

// Default transmit byte set to 0xA5 (not 0x00)
// Allow PID to be different from 0xD0C0
// Allow BL_ver to be specified differently for each chip
#define BL_ver_12 0x12

// Oly1p2/1p3: Slow down sign-of-life GPIOs
// Oly1p2/1p3: Increase timeout on I2C work-around
#define BL_ver_13 0x13

// Oly1p2/1p3: Speed up sign-of-life GPIOs
// Oly1p2/1p3: I2C work-around Mk2
#define BL_ver_14 0x14

// Oly1p2/1p3: Work-around I2C Flag register simultaneous write bug
#define BL_ver_15 0x15

// Fix HID_Reset response
#define BL_ver_16 0x16

// Selector status reported through last_err
#define BL_ver_17 0x17

// Properly initialized is_secure bit flag
#define BL_ver_18 0x18


#define BL_ver BL_ver_11 // Keep this version in BCD format (only numerics, no A-F)

extern BL_I2C_config BL_get_default_I2C_config( void );
extern const BL_HID_config * BL_get_default_HID_config( void );


#endif // __BL_H_INCL__

