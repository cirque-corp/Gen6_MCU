/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_HOST_PROFILER_H__
/** @cond GUARD_MACRO */
#define __CONFIG_HOST_PROFILER_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"
#include "Utils.h"

/** Schema value */
#define CONFIG_HOST_PROFILER_SCHEMA_VALUE    (1)

/** Configuration header init helper */
#define CONFIG_HOST_PROFILER_INIT_HEADER(rwData, nonPersist) .configDataHeader = {INIT_CFG_DATA_HEADER_RO_RW_NON_PERSIST(CfgId_HostProfiler, 0, sizeof(Config_HostProfiler_RO_t), CONFIG_HOST_PROFILER_SCHEMA_VALUE, rwData, nonPersist)}

/** Configuration data init helper */
#define CONFIG_HOST_PROFILER_INIT_RW(SendInterval) \
    .sendDataIntervalUs = (SendInterval)

/** Configuration data default settings */
#define CONFIG_HOST_PROFILER_DEFAULT_RW \
    CONFIG_HOST_PROFILER_INIT_RW(4*1000*1000)


/** Record of statistic for 32-bit values */
typedef struct Stat32_t {
    uint32_t accum;     /**< Accumulator value. Used to get average when divided by count */
    uint32_t min;       /**< Minimum value */
    uint32_t max;       /**< Maximum value */
    uint32_t count;     /**< Count of items in accum */
} Stat32_t;

/** Data that will be periodically sent via QMV */
typedef struct StatDataPacket_t {
    Stat32_t    hostDrDelay;            /**< Delay between DR-asserting and DR-deasserting */
    Stat32_t    ptpPacketAttempts;      /**< Time between attempts by PTP packetizer to send data */
    Stat32_t    ptpDroppedPacketTime;   /**< Time of periods of dropped packets */
    Stat32_t    ptpDroppedPacketCount;  /**< A count of dropped packets */
} StatDataPacket_t;

#pragma pack(1)

/** Const data pertaining to Host Profiler settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */

} Config_HostProfiler_RO_t;
#pragma pack()

/** RW data pertaining to Host Profiler settings */
typedef struct {
    uint32_t    sendDataIntervalUs;     /**< Time (in microseconds) between sending stats data via QMV */
} Config_HostProfiler_RW_t;

/** Non-persist data pertaining to Host Profiler */
typedef struct {
    StatDataPacket_t stats;             /**< Statistics trackers */

    uint32_t    lastSentTimestamp;      /**< The timestamp when data was last sent and reset */
    uint32_t    ptpDroppedTime;         /**< The running elapsed time (in microseconds) of back-to-back dropped packets */
    uint16_t    droppedPacketCount;     /**< The running number of dropped packets back-to-back */
    bool        isDrAsserted;           /**< Tracks the current state of DR. This helps prevent double-counting multiple "Clear DR" calls in a row */
    uint8_t     reserved;               /**< Keep struct 32-bit aligned */
} Config_HostProfiler_NonPersist_t;

#endif //__CONFIG_HOST_PROFILER_H__


#ifdef __cplusplus
}
#endif
