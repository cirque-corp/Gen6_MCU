#include <stdint.h>
#include <stddef.h>
#include "BL.h"
#include "Platform.h"
#include "Utils.h"
#include "HID.h"
#include "ProjectConfig.h"


//extern unsigned long far ROM_START, ROM_SIZE;
//extern unsigned long far PERSISTENT_STORAGE_START, PERSISTENT_STORAGE_SIZE;


#define DEFAULT_I2C_ADDRESS 0x2C
#define DEFAULT_I2C_HID_DESCRIPTOR_ADDRESS 0x0020
#define DEFAULT_I2C_FWUPDATE_REPORT_ID HID_Rep_ID_FWUpdate

__attribute__((section(".bl_host_dr_config"))) __attribute__((used)) const uint8_t BLHostDrConfig = ((HOST_DR_ACTIVE_HIGH) ? 0x80 : 0) | (HOST_DR_ICIO_NUM & 0x7F);

__attribute__((section(".bl_i2c_config"))) __attribute__((used))  const BL_I2C_config BLI2cConfig =
{
		DEFAULT_I2C_HID_DESCRIPTOR_ADDRESS,
		DEFAULT_I2C_ADDRESS,
		DEFAULT_I2C_FWUPDATE_REPORT_ID
};

__attribute__((section(".bl_hid_config"))) __attribute__((used)) const BL_HID_config BLHidConfig = { BL_DEFAULT_VID, BL_DEFAULT_PID };

__attribute__((section(".bl_i2c_pin_mux_config"))) __attribute__((used)) volatile const I2cPinMux_t ProjectI2cPinMuxConfig __attribute__ ((aligned (1))) =
	{ .sclGpio = PLATFORM_DEFAULT_I2C_SCL_GPIO, .sdaGpio = PLATFORM_DEFAULT_I2C_SDA_GPIO };

typedef struct {
    BL_image_header     image;
    BL_region_header    regions[1];
    uint32_t            checksum;
} BL_Header_t;

extern int BL_ROM_REGION_START, BL_ROM_REGION_SIZE;

void _start(void);

/* Checksums are filled in with a post-link stage command. */
__attribute((used)) __attribute__((section(".bl_header"))) const BL_Header_t BLHeader =
{
    .image = {
        .entry_point = _start,
        .ctrl = {
            .dual_image = 0,
            .n_fixed_pages = 0,
            .rsvd = 0,
#if (SECURE_BL_MODE == 1)
            .is_secure = 1,
#endif
            .n_regions = sizeof(((BL_Header_t *)0)->regions) / sizeof(((BL_Header_t *)0)->regions[0]),
            .sequence_cntr = 0,
        },
        .extra_data = (DEFAULT_I2C_FWUPDATE_REPORT_ID << 24) | (DEFAULT_I2C_ADDRESS << 16) | (DEFAULT_I2C_HID_DESCRIPTOR_ADDRESS),
        .hdr_chksum = 0,
    },

    .regions = {
        [0] = {
            .region_offset = (uint32_t)&BL_ROM_REGION_START,
            .region_size = (uint32_t)&BL_ROM_REGION_SIZE,
            .region_chksum = 0,
        },
        /*[1] = {
            .region_offset = (uint32_t)&PERSISTENT_STORAGE_START,
            .region_size = (uint32_t)&PERSISTENT_STORAGE_SIZE,
            .region_chksum = 0,
        },*/
    },

    .checksum = 0,
};

__attribute((used)) const uint32_t *BLImage_ExtraData = &BLHeader.image.extra_data;

typedef struct {
	void *initialStackValue;
	void (*entry_point)(void);
} UpdateUtilityExpectedData_t;

__attribute((used)) __attribute__((section(".fw_update_data"))) UpdateUtilityExpectedData_t FwUpdateData = {
		.initialStackValue = NULL,
		.entry_point = _start,
};

I2cPinMux_t Get_I2C_pin_mux(void)
{
	const I2cPinMux_t settings = {
		.sclGpio = PLATFORM_DEFAULT_I2C_SCL_GPIO,
		.sdaGpio = PLATFORM_DEFAULT_I2C_SDA_GPIO
	};

	if(ProjectI2cPinMuxConfig.sclGpio == 0xFF)
	{
		return settings;
	}
	else
	{
		return ProjectI2cPinMuxConfig;
	}
}
