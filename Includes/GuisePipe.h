/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#if (GUISEPIPE == 1)

#ifndef __GUISEPIPE_H__
/** @cond GUARD_MACRO */
#define __GUISEPIPE_H__    /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "HidReportIds.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#ifndef GUISEPIPE_HID_REPORT_ID
#define GUISEPIPE_HID_REPORT_ID (HID_Rep_ID_GuisePipe)
#endif

#ifndef GUISEPIPE_PACKET_SIZE
#define GUISEPIPE_PACKET_SIZE (30)	// must be <= HidInitInfo.maxInputReportLength
#endif

#ifndef MAX_GUISEPIPE_INTERCEPTS
#define MAX_GUISEPIPE_INTERCEPTS (4)
#endif

#define GUISEPIPE_PACKET_PAYLOAD_SIZE (GUISEPIPE_PACKET_SIZE - 3)
#define GUISEPIPE_HID_REPORT_ID_INDEX (2)	// base 0, third byte is always HID report id

// InterceptEnableKey + NumActiveIntercepts must equal GUISE_PIPE_KEY_SUM for GuisePipe to allow processing
#define GUISEPIPE_KEY_SUM (0xA6)

// NOTE: you may need to override the send ring buffer size (in ProjectConfig.h) to ensure fit of guised packets
//	Example to ensure fit of 5 guised PTP packets: define HIDOVERI2C_SEND_BUFFER_SIZE (GUISEPIPE_PACKET_SIZE * 5 + 64)

#pragma pack(1)

/** A GuisePipe read-only configuration. */
typedef struct GuisePipeConfigRO_t
{
    uint8_t PayloadSize;	/**< The size of the GuisePipe payload data */
    uint8_t MaxIntercepts;  /**< The maximum number of GuisePipe intercept channels */
    uint8_t reserved[2];    /**< 32-bit alignment */

} GuisePipeConfigRO_t;

/** A GuisePipe read-write configuration. */
typedef struct GuisePipeConfigRW_t
{
	uint8_t InterceptEnableKey;
	uint8_t NumActiveIntercepts;
	uint8_t InterceptIdArray[MAX_GUISEPIPE_INTERCEPTS];

#if ((2 + MAX_GUISEPIPE_INTERCEPTS) % 4)
    uint8_t reserved[4 - ((2 + MAX_GUISEPIPE_INTERCEPTS) % 4)]; /**< 32-bit alignment */
#endif

} GuisePipeConfigRW_t;

/** A GuisePipe information struct containing pointers to configs and data. */
typedef struct GuisePipeInfo_t
{
    GuisePipeConfigRO_t* pConfigRO;    /**< The read-only configuration */
    GuisePipeConfigRW_t* pConfigRW;    /**< The read-write configuration */

} GuisePipeInfo_t;

#pragma pack()

bool GuisePipe_Process(GuisePipeInfo_t* pGuisePipeInfo, uint8_t* pSrcReport, uint16_t srcSize, uint8_t* pDestReport);

#endif //__GUISEPIPE_H__

#endif // GUISEPIPE

#ifdef __cplusplus
}
#endif
