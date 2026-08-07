
#ifndef PROJECTCONFIG_H_
#define PROJECTCONFIG_H_

#include "HID.h"
#include "BL.h"

#include "Config.h"
#include "Config_SysInfo.h"
#include "Config_Sensor_Olympus.h"
#include "Config_Plugin_CompAndCorrection.h"
#include "Config_Plugin_FilterJitter.h"
#include "Config_Plugin_FilterAdaptiveExp.h"
#include "Config_Plugin_NoiseAvoidance.h"
#include "Config_HidReports_Mouse.h"
#include "Config_FeedControl.h"
#include "Config_Plugin_XYFTrack.h"
#include "Config_Plugin_FastHadamardDemuxQuads.h"
#include "Config_Plugin_LogicalScalar.h"
#include "Config_Plugin_TouchStabilizer.h"
#include "Config_QuickMeasView.h"
#include "Config_PowerManagement.h"

#include "ExtAccess_PeripheralInterfaces.h"

#include "PatternGen.h"
#include "MeasEngine_Olympus.h"
#include "AFEConfig.h"
#include "Sensor.h"
#include "DotProductEngine.h"
#include "CustomMeas_Olympus.h"

#define GLOBAL_CONFIG_READ_WRITE_SCHEMA     1
#define GLOBAL_CONFIG_READ_ONLY_SCHEMA      1

#define PROJECT_VID 	ENV_VENDOR_ID
#define PROJECT_PID 	ENV_PRODUCT_ID
#define PROJECT_ID		ENV_VERSION_ID
#define PCB_ID			ENV_PCB_ID

#define DEFAULT_I2C_ADDRESS 				0x2C
#define DEFAULT_I2C_HID_DESCRIPTOR_ADDRESS 	0x0020
#define DEFAULT_I2C_FWUPDATE_REPORT_ID 		HID_Rep_ID_FWUpdate

#define HOST_DR_DYNAMIC         (1)
#define HOST_DR_ICIO_NUM 		0
#define HOST_DR_ACTIVE_HIGH 	false

#define DEBUG_UART_CONFIG_ID (6) // UART0 TX_RX_GPIO9_GPIO8

#define HIDOVERI2C_SEND_BUFFER_SIZE	(1032)

//#define OLY_PROTECT_JTAG_PINS 1
//#define GPIO_DEBUG

#define LED_PCA9532_I2C_ADDR 0x61
#define LED_PCA9532_RST_ICIO 9
#define LED_COUNT_PCA9532_CONNECTED 12

#define I2C_MASTER_HW 1
#define I2C_MASTER_SDA_ICIO 0
#define I2C_MASTER_SCL_ICIO 1
#define DELAY_CALLBACK 1


#define DEFAULT_FACTORY_COMP 0

//#define ENABLE_UART_DEBUG_CHANNEL
//#define ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA

#define DEEP_SLEEP_DISABLE_75M_OSC 1

// if defined, the debug emergency bootloader entry code is enabled
//#define EMERGENCY_BOOTLOADER_ACCESS
#ifdef EMERGENCY_BOOTLOADER_ACCESS
#warning WARNING: EMERGENCY DEBUG BOOTLOADER CODE ENABLED - DEBUG ONLY, DO NOT RELEASE
#define EMERGENCY_BOOTLOADER_GPIO	(HOST_DR_ICIO_NUM)
#endif
void EmergencyBootloaderAccessCheck(void);

void Uart_ByteReceivedCallback ( uint8_t data );

void Interrupts_Setup(void);
void GPIOs_Setup(void);
void GPIOs_JTAGElec_SetPullups(bool bOn);
void GPIOs_GPIOElec_SetPullups(bool bOn);

void CustomMeasPersistedInfoInit(CustomMeasTaskInfo_t* pCustomMeasTaskInfo);

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

typedef struct {
    ConfigSetHeader_t   setHeader;

    Config_FeedControl_RW_t                 feedControl;
    Config_SysInfo_RW_t                     sysInfoRW;
    Config_PowerManagement_RW_t				power;
} GlobalConfig_RW_t;

typedef struct {
    ConfigSetHeader_t   setHeader;

    Config_SysInfo_RO_t                     sysInfo;
    Config_Sensor_Olympus_RO_t              sensor;
    Config_FeedControl_RO_t                 feedControl;
#if (DEBUG_TRACING == 1)
    Config_QuickMeasView_RO_t				qmv;
#endif
    Config_PowerManagement_RO_t				power;
} GlobalConfig_RO_t;

extern       GlobalConfig_RW_t  GlobalConfig_RW;
extern const GlobalConfig_RW_t	GlobalConfig_RW_FactoryDefault;
extern const GlobalConfig_RO_t  GlobalConfig_RO;

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

extern ExtAccess_PeripheralInterface_ProcessInfo_t* ExtAccess_PeripheralInterface_Processors[];
extern const uint32_t ExtAccess_PeripheralInterface_Processors_Count;


#endif /* PROJECTCONFIG_H_ */
