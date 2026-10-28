# MeasLog Guide (Customer-Facing)

## 1) What MeasLog Is

MeasLog is a lightweight on-device data logger for CustomMeas output frames.
It writes selected measurement results into dedicated flash memory so logs can be reviewed after runtime events, even across resets.

In practical terms, MeasLog lets you:
- Capture time-stamped measurement snapshots in firmware.
- Preserve those snapshots in flash memory.
- Export and decode log records offline for debug, validation, and field analysis.

## 2) How It Is Currently Implemented in Gen6_LevelSense

### Build-time enable
- Logging is enabled by compiler define: `-DMEAS_LOG_ENABLE=1`.
- This define is currently set in `build-config.ps1`.

### Flash allocation
- The linker reserves a fixed flash region for logs using `_MEAS_LOG_START` and `_MEAS_LOG_STOP`.
- Current sizing in `linker.ld`:
  - `_MEAS_LOG_NUM_SECTORS = 8`
  - `FLASH_SECTOR_SIZE = 0x800` (2 KB)
  - Total MeasLog area = 16 KB
- Resolved addresses (Gen6_LevelSense, current `linker.ld` + `PlatformDefines.ld`): logging starts at
  **`_MEAS_LOG_START = 0x0003B800`** and the region ends at `_MEAS_LOG_STOP = 0x0003F800` (exclusive).
  The very first record's 12-byte header is written at `0x0003B800`; subsequent records follow at
  `0x0003B800 + MeasLogWriteOffset`.
  - `_MEAS_LOG_START` is computed as `FLASH_MAIN_START (0x20000) + _CODE_FLASH_AVAILABLE (0x1B800)`, where
    `_CODE_FLASH_AVAILABLE = FLASH_MAIN_TOTAL_SIZE (0x20000) - _PERSIST_STORE_SIZE (0x800) - _MEAS_LOG_SIZE (0x4000)`.
  - This is a fixed reservation, not based on actual compiled code size — it only shifts if
    `FLASH_MAIN_TOTAL_SIZE`, `_PERSIST_STORE_NUM_PAGES`, or `_MEAS_LOG_NUM_SECTORS` changes.
  - Confirm the resolved value for your own project/linker script by checking the generated `.map` file
    (built by `PlatformCommon_PostBuild.bat` via `esirisc-elf-objdump -t <output>.elf | sort`) for the
    `_MEAS_LOG_START` symbol.

### Runtime flow
- `MeasLog_Init()`:
  - Resets write offset to zero.
  - Erases the entire MeasLog flash region.
  - Marks logger initialized only if erase succeeds.
  - Can be tied to a GPIO/user action (as in this project) so erase and logging do not begin until explicitly triggered.
- `MeasLog_LogCustomMeasFrame(values, count, timestampUs)`:
  - Does nothing until `MeasLog_Init()` has completed successfully.
  - Truncates count to `MEAS_LOG_MAX_VALUES`.
  - Default `MEAS_LOG_MAX_VALUES` is 320 values and can be changed by customers.
  - Builds a record header.
  - Writes header and payload to flash.
  - Pads to 4-byte alignment with `0xFF` bytes if needed.
  - Advances write offset.
  - Stops logging silently when the region is full.

### Current trigger points in this project
- Initialization currently occurs from application button logic (`MeasLog_Init()`).
- Record logging occurs in `CustomMeas_SendResults(...)`, using:
  - Payload values from the CustomMeas result buffer.
  - Timestamp from `Cirque_GetTimestampUs()`.

## 3) On-Flash Record Format

Each record is:
1. Header (12 bytes)
2. Payload (`valueCount` signed 16-bit values)
3. Optional alignment padding (`0xFF`) to 4-byte boundary

### Header layout (little-endian)

| Offset | Size | Field | Meaning |
|---|---:|---|---|
| 0 | 4 | `magic` | Constant `0x4D4C4F47` (`'MLOG'`) |
| 4 | 4 | `timestampUs` | Timestamp in microseconds |
| 8 | 2 | `valueCount` | Number of `int16_t` values |
| 10 | 2 | `payloadBytes` | Number of payload bytes |

Payload immediately follows at offset 12.

### Byte-order note
- Platform writes data little-endian.
- The 32-bit magic value `0x4D4C4F47` appears in flash byte order as:
  - `47 4F 4C 4D`
  - ASCII: `G O L M`

This is expected for a little-endian system.

## 4) Capacity and Sizing

For the current 16 KB region:
- Default max record payload: 320 values x 2 bytes = 640 bytes.
- Header: 12 bytes.
- Total per default max-sized record: 652 bytes (already 4-byte aligned).
- Approximate capacity at default max size: `16384 / 652 = 25` full records, plus unused remainder.

Capacity depends on actual value count per frame; fewer values per frame means more stored records.

You can increase/decrease retention by changing `_MEAS_LOG_NUM_SECTORS` in `linker.ld`.

## 5) How to Implement MeasLog in a New Project

Use this checklist:

1. Add API header include:
   - Include `MeasLog.h` where needed.

2. Compile source:
   - Add `src\MeasLog.c` to your source manifest/list.

3. Enable compile define:
   - Add `-DMEAS_LOG_ENABLE=1` to build defines.

  Optional max-values override:
  - Add `-DMEAS_LOG_MAX_VALUES=<your_limit>` to set your own cap.

4. Reserve flash region in linker script:
   - Define `_MEAS_LOG_START` and `_MEAS_LOG_STOP`.
   - Ensure region is within valid main flash range.

5. Initialize once when you want to start a capture window:
   - Call `MeasLog_Init()`.
   - This erases previous logs.
  - If desired, tie this call to a GPIO/event trigger so logging only begins on demand.

6. Log data per event/frame:
   - Call `MeasLog_LogCustomMeasFrame(values, count, timestampUs)`.

7. Export and decode logs offline:
   - Read raw flash bytes from `_MEAS_LOG_START` to `_MEAS_LOG_STOP`.
   - Parse records until invalid magic or erased area (`0xFF...`).

## 6) How to Use It in Firmware

Typical pattern:
- Start of session (or user action): call `MeasLog_Init()`.
- During measurement loop: call `MeasLog_LogCustomMeasFrame(...)` for each frame.
- When full: logger stops appending automatically.

Important:
- `MeasLog_LogCustomMeasFrame(...)` will not start logging by itself.
- Logging only begins after `MeasLog_Init()` sets initialization state successfully.

Recommended integration choices:
- Initialize at test start, calibration complete, or explicit user command.
- Avoid frequent re-initialization, because each init erases the whole log area.

## 7) How to Read and Decode Logs (Host Side)

There is currently no in-firmware "read-back API" in `MeasLog.c`.
Logs are intended to be read from flash externally (dump tool, debugger memory read, or post-build/field extraction flow).

Below is a reference Python parser for a raw binary dump of the MeasLog region.

```python
import struct

MAGIC = 0x4D4C4F47
ALIGN = 4


def align_up(value, align):
    return (value + (align - 1)) & ~(align - 1)


def parse_measlog_region(blob: bytes):
    offset = 0
    records = []

    while offset + 12 <= len(blob):
        magic, timestamp_us, value_count, payload_bytes = struct.unpack_from('<IIHH', blob, offset)

        # Erased flash tail usually reads as 0xFF bytes.
        if magic == 0xFFFFFFFF:
            break

        if magic != MAGIC:
            # Stop at first invalid marker.
            break

        end_payload = offset + 12 + payload_bytes
        if end_payload > len(blob):
            break

        values = list(struct.unpack_from('<' + 'h' * value_count, blob, offset + 12))

        record_size = align_up(12 + payload_bytes, ALIGN)
        records.append({
            'timestamp_us': timestamp_us,
            'value_count': value_count,
            'values': values,
        })

        offset += record_size

    return records
```

## 8) Current Behavior, Limitations, and Extension Options

### Current behavior
- One-way append-only logging.
- No wrap-around.
- No checksum/CRC in record header.
- Full erase at init.
- Logging is gated by initialization state from `MeasLog_Init()`.
- Silent stop when full.


## 9) Validation Checklist for Customers

- Confirm linker symbols map to expected flash region.
- Confirm `MeasLog_Init()` returns successful erase path in your environment.
- Verify first records show magic `0x4D4C4F47`.
- Verify timestamps increment as expected.
- Verify values decode correctly against live measurement outputs.
- Fill region to confirm full-region behavior is acceptable.

## 10) Frequently Asked Questions

### Q: Does MeasLog survive reset?
Yes. Records are stored in flash and remain until the region is erased.

### Q: Why do old logs disappear?
`MeasLog_Init()` erases the entire log region, by design.

### Q: Why are no records written even though `MeasLog_LogCustomMeasFrame(...)` is being called?
Logging is blocked until `MeasLog_Init()` runs successfully. If init never runs (or erase fails), records are skipped.

### Q: Why does logging stop after some time?
Current implementation does not wrap. It stops appending when region capacity is reached.

### Q: What does `0x4D4C4F47` mean?
It is the record magic constant (`'MLOG'`) used to identify valid log records.
