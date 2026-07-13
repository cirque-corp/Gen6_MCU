#ifndef __NV_ERR_H_INCL__
#define __NV_ERR_H_INCL__

// (c) Cirque, 2014

typedef enum
{
    NV_err_none,					// 0
    NV_err_not_initialized,			// 1
    NV_err_sector_out_of_range,		// 2
    NV_err_offset_out_of_range,		// 3
    NV_err_null_ptr,				// 4
    NV_err_timeout,					// 5
    NV_err_unknown,					// 6
    NV_err_no_recent_image,			// 7
    NV_err_access_violation,		// 8
    NV_err_protection_violation,	// 9
    NV_err_misaligned_address,		// 10
    NV_err_cmd_unknown,				// 11
    NV_err_chksum_mismatch,			// 12
    NV_err_last_cmd_not_complete,   // 13
    NV_err_data_mismatch,           // 14


    // This mask is OR'd with a SelectorErrors_t error value
    // and stored in BL_status.last_err
    SelectorErrMask = 0x80,
} NV_err;


#endif // __NV_ERR_H_INCL__

