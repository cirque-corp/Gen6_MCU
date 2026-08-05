#ifndef CRQAPI_CUSTOMMEAS_H_
#define CRQAPI_CUSTOMMEAS_H_

/**
 ******************************************************************************
 * @file    CrqApi_CustomMeas.h
 * @brief   This file contains the declaration of the Cirque API CustomMeas 
 *          structs.
 *
 * @date    2026-07-17
 * @copyright (C) 2026 by Cirque Corporation
 *
 * @attention Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

// Structs are broken into individual bytes to enforce little endian byte order
#pragma pack(1)
typedef struct {
    uint8_t Enable;
    uint8_t FrameMillisLSB; 
    uint8_t FrameMillisMSB;
    uint8_t Persist;
    uint8_t Restore;
    uint8_t POR_Enable;
    uint8_t LowPowerMode;
} CustomMeasGlobalInfo_t;

typedef struct {
    uint8_t Mode;
    uint8_t Calibration;
    uint8_t FrameBetweenCompsLSB;
    uint8_t FrameBetweenCompsMSB;
    uint8_t NegativeThresholdLSB;
    uint8_t NegativeThresholdMSB;
    uint8_t SpeedThresholdLSB;
    uint8_t SpeedThresholdMSB;
    uint8_t ActivityThresholdLSB;
    uint8_t ActivityThresholdMSB;
    uint8_t ActivityTimeoutLSB;
    uint8_t ActivityTimeoutMSB;
} CustomMeasGroupInfo_t;

typedef struct {
    uint8_t Control;
    uint8_t ElectrodeStates[24];
    uint8_t Gain;
    uint8_t GlobalOffset;
    uint8_t ChannelOffsetMultiplier;
    uint8_t ChannelOffsets[8];
    uint8_t ToggleFrequency;
    uint8_t ApertureLength;
    uint8_t Waveform;
    uint8_t ADCChannelMaskLSB;
    uint8_t ADCChannelMaskMSB;
} CustomMeasInfo_t;

typedef struct {
    uint8_t AlternateFrequencyIndex;
    uint8_t NoiseChangeThresholdLSB; 
    uint8_t NoiseChangeThresholdMSB;
    uint8_t MaxAltAdjustmentPerFrameLSB;
    uint8_t MaxAltAdjustmentPerFrameMSB;
    uint8_t AltOffsetAdjustmentFilterWeight;
    uint8_t CleanCleanCountThreshold;
} CustomMeasNoiseConfig_t;

typedef struct {
    uint8_t HardwareID;
    uint8_t FirmwareID;
    uint8_t VendorID_LSB;
    uint8_t VendorID_MSB;
    uint8_t ProductID_LSB;
    uint8_t ProductID_MSB;
    uint8_t VersionID_LSB;
    uint8_t VersionID_MSB;
    uint8_t FirmwareRevision_B0; 
    uint8_t FirmwareRevision_B1;
    uint8_t FirmwareRevision_B2;
    uint8_t FirmwareRevision_B3;
    uint8_t Unused_0;
    uint8_t Unused_1;
    uint8_t Unused_2;
    uint8_t Unused_3;
    uint8_t GlobalROConfigRawAddr_B0;
    uint8_t GlobalROConfigRawAddr_B1;
    uint8_t GlobalROConfigRawAddr_B2;
    uint8_t GlobalROConfigRawAddr_B3;
    uint8_t GlobalRWConfigRawAddr_B0;
    uint8_t GlobalRWConfigRawAddr_B1;
    uint8_t GlobalRWConfigRawAddr_B2;
    uint8_t GlobalRWConfigRawAddr_B3;
    uint8_t GlobalPersistentConfigRawAddr_B0;
    uint8_t GlobalPersistentConfigRawAddr_B1;
    uint8_t GlobalPersistentConfigRawAddr_B2;
    uint8_t GlobalPersistentConfigRawAddr_B3;
    uint8_t IsBigEndian;
} SystemInfo_t;

typedef struct
{
  uint32_t RevisionRegister;  // This is simply the 4 bytes packed into a uint32_t type
  uint16_t SvnRevision;       // SVN commit number
  bool IsBranch;              // SVN location (true: located in a BRANCH, false: located in the TRUNK)
  bool IsDirty;               // SVN state (true: FW doesn't match the SVN repository, false: FW matches the SVN repository)
} firmwareRevInfo_t;
#pragma pack()
void CrqApi_CustomMeas_FirmwareRevBytes_To_FirmwareRevInfo(uint8_t* bytes, firmwareRevInfo_t* firmwareRevInfo);
#ifdef __cplusplus
}
#endif

#endif // CRQAPI_CUSTOMMEAS_H_
