#ifndef __BL_STATUS_H_INCL__
#define __BL_STATUS_H_INCL__
#include <stdint.h>

typedef struct
{
    uint8_t dual_image : 1;
    uint8_t active_image : 2;
    uint8_t busy:1;
    uint8_t valid_image:1;
    uint8_t force:1;
    uint8_t is_secure:1;
    uint8_t rsvd:1;
} BL_status_flags;

enum
{
    sentinel_0 = 0x5A,  // Deprecated sentinel value in BL_ver 0x09
    sentinel_1 = 0xC3,  // Deprecated sentinel value in BL_ver 0x09

    sentinel_BLMode_0 = 'B',
    sentinel_BLMode_1 = 'l',

    sentinel_Image_0 = 'I',
    sentinel_Image_1 = 'm',
};

typedef struct
{
    uint8_t sentinel_0;
    uint8_t sentinel_1;
    uint8_t version;
    uint8_t last_err;
    BL_status_flags flags;
	uint8_t atomic_write_size;  // all flash writes must be a multiple of this
	uint8_t write_delay; 		// minimum needed 1us ticks per byte
	uint8_t format_delay;       // minimum delay needed, in ms ticks per 1K of format size
} BL_status;


#endif // __BL_STATUS_H_INCL__

