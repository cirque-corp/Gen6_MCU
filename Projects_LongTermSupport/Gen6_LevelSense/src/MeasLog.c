#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "MeasLog.h"

#if (MEAS_LOG_ENABLE == 1)

#include "FlashControl.h"

extern unsigned long _MEAS_LOG_START;
extern unsigned long _MEAS_LOG_STOP;

#define MEAS_LOG_MAGIC (0x4D4C4F47u) /* 'MLOG' */
#define MEAS_LOG_ALIGN_BYTES (4u)

typedef struct
{
    uint32_t magic;
    uint32_t timestampUs;
    uint16_t valueCount;
    uint16_t payloadBytes;
} MeasLog_RecordHeader_t;

static uint32_t MeasLogWriteOffset = 0;
static bool MeasLogInitialized = false;

static uint32_t MeasLog_StartAddress(void)
{
    return (uint32_t)(uintptr_t)&_MEAS_LOG_START;
}

static uint32_t MeasLog_StopAddress(void)
{
    return (uint32_t)(uintptr_t)&_MEAS_LOG_STOP;
}

static uint32_t MeasLog_Size(void)
{
    return MeasLog_StopAddress() - MeasLog_StartAddress();
}

static uint32_t MeasLog_AlignUpU32(uint32_t value, uint32_t align)
{
    const uint32_t mask = align - 1u;
    return (value + mask) & ~mask;
}

void MeasLog_Init(void)
{
    const uint32_t startAddress = MeasLog_StartAddress();
    const uint32_t totalBytes = MeasLog_Size();

    MeasLogWriteOffset = 0;
    MeasLogInitialized = flash__erase(startAddress, totalBytes);
}

void MeasLog_LogCustomMeasFrame(const int16_t *values, uint16_t count, uint32_t timestampUs)
{
    MeasLog_RecordHeader_t header;
    uint32_t startAddress;
    uint32_t totalBytes;
    uint32_t payloadBytes;
    uint32_t recordBytes;
    uint32_t alignedRecordBytes;
    uint32_t writeAddress;

    if ((!MeasLogInitialized) || (values == NULL) || (count == 0u))
    {
        return;
    }

    if (count > MEAS_LOG_MAX_VALUES)
    {
        count = MEAS_LOG_MAX_VALUES;
    }

    startAddress = MeasLog_StartAddress();
    totalBytes = MeasLog_Size();

    payloadBytes = (uint32_t)count * (uint32_t)sizeof(int16_t);
    recordBytes = (uint32_t)sizeof(header) + payloadBytes;
    alignedRecordBytes = MeasLog_AlignUpU32(recordBytes, MEAS_LOG_ALIGN_BYTES);

    if ((MeasLogWriteOffset + alignedRecordBytes) > totalBytes)
    {
        return;
    }

    writeAddress = startAddress + MeasLogWriteOffset;

    header.magic = MEAS_LOG_MAGIC;
    header.timestampUs = timestampUs;
    header.valueCount = count;
    header.payloadBytes = (uint16_t)payloadBytes;

    if (!flash__write((uint8_t *)&header, (uint32_t)sizeof(header), writeAddress))
    {
        return;
    }

    if (!flash__write((uint8_t *)values, payloadBytes, writeAddress + (uint32_t)sizeof(header)))
    {
        return;
    }

    if (alignedRecordBytes > recordBytes)
    {
        uint8_t paddingBytes[MEAS_LOG_ALIGN_BYTES] = {0xFFu, 0xFFu, 0xFFu, 0xFFu};
        const uint32_t padLen = alignedRecordBytes - recordBytes;
        (void)flash__write(paddingBytes, padLen, writeAddress + recordBytes);
    }

    MeasLogWriteOffset += alignedRecordBytes;
}

#endif // (MEAS_LOG_ENABLE == 1)