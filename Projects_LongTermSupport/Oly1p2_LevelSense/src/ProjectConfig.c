
#include "olympus_1p2.h"

#include "ProjectConfig.h"
#include "ExtAccessCmdInterface.h"
#include "ExtAccess_MeasInterfaces.h"
#include "ExtAccess_MeasInterfaces_CustomMeas.h"
#include "ExtAccess_PeripheralInterfaces.h"
#include "ExtAccess_PeripheralInterfaces_Gpio.h"
#include "ExtAccess_PeripheralInterfaces_I2c.h"
#include "prebuildStep_versionControlRev.h"

#include "CustomMeas.h"
#include "CustomMeas_Olympus.h"
#include "CustomMeas_Olympus_AFEConfigData.h"
#include "AfePwrMgmt_Olympus.h"
#include "MultiSample_WaveformConfig.h"

/******   Cirque APIs    ******/

#include "CRQ_RandomApi_CStandardLib.h"
CRQ_RandomGetBits_t Cirque_RandomGetBits = RandomGetBits_CStandardLib;

#include "PersistentStorageLib.h"
const CRQ_PersistentStorageApi_t * CONST_API Cirque_PersistentStorageApi = &PersistentStorageApi;

#include "HidOverI2c.h"
const CRQ_HidHwFunctions_t * CONST_API Cirque_HidHw = &Cirque_HidHw_I2c;

#include "FeedControl.h"
#include "PowerManager.h"
#include "UpsetRecovery.h"
#include "CustomMeas_BckGndComp.h"
#include "CustomMeas_TransientSuppression.h"
#include "CustomMeas_PersistentStorage.h"
#include "InactivityShutdown.h"
#include "MeasurementConfigs_Load.h"

#if (SHTD_FEATURE_ENABLE == 1)
#include "ShutdownControl.h"
#endif

// debug
#include "DebugGpio.h"
#include "DebugPrintf.h"

void Cirque_HidPowerTransition( Hid_PowerState_t state )
{
	if( state == HID_power_state_on )
	{
        FeedControl__Enable_I2C();
		PowerManager_CancelForceSleep();
	}
	else if( state == HID_power_state_sleep )
	{
        FeedControl__Disable_I2C();
		PowerManager_ForceSleep();
	}
}

#include "CRQ_ResetApi.h"
static CRQ_ResetStatus_t Reset_Request(
    CRQ_ResetType_t                 type,
    CRQ_ResetCompletionCallback_t   callback,
    void                            *ctx
    )
{
    if (type == CRQ_ResetFromHost)
    {
    	// prevent an upset recovery
    	UpsetRecovery_ClearUpsetKey();

        // Perform system reset,
    	*A_SYS_FW_RST = A_SYS_FW_RST__FW_RST_COOKIE;

        //// use callback when finished
        //if(callback != NULL) callback(ctx);
    }

    return CRQ_ResetOK;
}
CONST_API CRQ_ResetRequest_t Cirque_ResetRequest = Reset_Request;

/******   GPIOs ******/
// pre init all unused GPIOs to gnd
const uint32_t UnusedGPIOs = 	(1 << 0) |  // DR 42 pin package
								(1 << 1) |
								(1 << 2) |
								(1 << 3) |
								//(1 << 4) |  // I2C_SCL
								//(1 << 5) |  // I2C_SDA
								(1 << 6) |	// DR 64 pin package
								(1 << 7) |
								(1 << 8) |	// UART RX
								(1 << 9) |	// UART TX
								//(1 << 10) |	// JTAG TDO
								//(1 << 11) | 	// JTAG nRSTB
								0;

// turn on pull-ups for jtag GPIOs
const uint32_t jtagGPIOs = 	(1 << 10) |		// JTAG TDO
							(1 << 11) | 	// JTAG nRSTB
							0;

void GPIOs_Setup(void)
{
	*A_GPIO_OE |= UnusedGPIOs;
	*A_GPIO_DATA_OUT &= ~UnusedGPIOs;
	//*A_GPIO_PULL_EN |= jtagGPIOs;

	//GPIOs_JTAGElec_SetPullups(true);
	//GPIOs_GPIOElec_SetPullups(true);

	GPIO_DEBUG_PIN_OUTPUT_ENABLE(1)
	GPIO_DEBUG_PIN_OUTPUT_ENABLE(2)
	GPIO_DEBUG_PIN_OUTPUT_ENABLE(3)
	GPIO_DEBUG_PIN_OUTPUT_ENABLE(7)
}

const uint32_t jtagElectrodes = (1 << 12) |		// E47 / JTAG TMS
						 	 	(1 << 13) | 	// E46 / JTAG TCK
								(1 << 14) | 	// E45 / JTAG TDI
								0;

#if (OLY_PROTECT_JTAG_PINS == 1)
#warning Warning - JTAG Electrodes are in debug mode.
void GPIOs_JTAGElec_SetPullups(bool bOn){}
#else
void GPIOs_JTAGElec_SetPullups(bool bOn)
{
	if(bOn)
		*A_GPIO_PULL_EN |= jtagElectrodes;
	else
		*A_GPIO_PULL_EN &= ~jtagElectrodes;
}
#endif // OLY_PROTECT_JTAG_PINS

const uint32_t gpioElectrodes = (1 << 15) |		// E44 / GPIO15
						 	 	(1 << 16) | 	// E43 / GPIO16
								(1 << 17) | 	// E42 / GPIO17
								0;

void GPIOs_GPIOElec_SetPullups(bool bOn)
{
	if(bOn)
		*A_GPIO_PULL_EN |= gpioElectrodes;
	else
		*A_GPIO_PULL_EN &= ~gpioElectrodes;
}

/******   Debug Out Structures    ******/
void Uart_ByteReceivedCallback ( uint8_t data )
{
	CmdInterface_StreamPort(&ExtAccessCmdInterface, data);
}

#include "CRQ_DebugOutApi_UART.h"
#include "CRQ_DebugOutApi_HIDSerial.h"

const CRQ_DebugOutApi_t* Cirque_DebugOutApiList[4] =
{
	&Cirque_DebugOutApi_UART_Functions,
	&Cirque_DebugOutApi_HIDSerial_Functions,
	NULL,
	NULL,
};

static void CommonCmdInterface_SendByteBuffer(  uint8_t* pBuffer, uint32_t numBytes )
{
	Cirque_DebugOutApi_HIDSerial_Functions.SendByteBuffer( pBuffer, numBytes );
	Cirque_DebugOutApi_UART_Functions.SendByteBuffer( pBuffer, numBytes );
}

void ExtAccessCmdInterface_SendByteBuffer( uint8_t* pBuffer, uint32_t numBytes )
{
	CommonCmdInterface_SendByteBuffer( pBuffer, numBytes );
}


#if (DEBUG_TRACING == 1)
Config_QuickMeasView_NonPersist_t  QMVDataControl =
{
	// Ortho2D
	.preDemux			= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.postDemux			= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.postComp			= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.comp				= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.factoryComp		= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.preContactFinding	= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.noise				= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.contacts			= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),

	// Pad Prox
	.PadProxMeas		= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.PadProxCal			= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.PadProxProcessed	= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),

	// Grip Prox
	.GripProxMeas		= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.GripProxCal		= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.GripProxProcessed	= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),

	// Other
	.security			= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.IMUData			= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.NFCData			= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.CongruenceData		= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.AnyMeasData		= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.CompEvalData		= (QMV_DISABLED | QMV_TRANSPORT_UARTSERIAL),
	.TextData           = (QMV_ENABLED | QMV_TRANSPORT_UARTSERIAL),

#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
	.ProjectSpecificData = (QMV_ENABLED | QMV_TRANSPORT_UARTSERIAL),
#endif

};
#endif


/******   Config Structures    ******/

static Config_PowerManagement_NonPersist_t powerNonPersist = { 0 };
static Config_SysInfo_NonPersist_t sysInfoNonPersist = { 0 };

GlobalConfig_RW_t	GlobalConfig_RW;
const GlobalConfig_RW_t	GlobalConfig_RW_FactoryDefault = {
	.setHeader = {INIT_READ_WRITE_CFG_SET_HEADER(sizeof(GlobalConfig_RW), GLOBAL_CONFIG_READ_WRITE_SCHEMA)},

    .feedControl = {
        CONFIG_FEED_CONTROL_INIT_RW( true ),
    },

    .sysInfoRW = { 0 },

    .power = {
		CONFIG_POWER_MANAGEMENT_RW_DEFAULT,
    },
};

const GlobalConfig_RO_t     GlobalConfig_RO = {
	.setHeader = {INIT_READ_ONLY_CFG_SET_HEADER(sizeof(GlobalConfig_RO), GLOBAL_CONFIG_READ_ONLY_SCHEMA)},

    .sysInfo = {
        CONFIG_SYS_INFO_INIT_HEADER(GlobalConfig_RW.sysInfoRW, sysInfoNonPersist),
        CONFIG_SYS_INFO_INIT_IDS(HWID_OLYMPUS_1P2, PCB_ID, PROJECT_VID, PROJECT_PID, PROJECT_ID, FW_REVISION_NUMBER),
        CONFIG_SYS_INFO_INIT_CONFIG_MEMORY(&GlobalConfig_RO, &GlobalConfig_RW, NULL, false),
    },

	.sensor = {
		.sensorCommon = {
            .configDataHeader = CONFIG_SENSOR_OLYMPUS_INIT_HEADER(0),
			CONFIG_SENSOR_INIT_BASIC_VALUES(0, 0, 0, 0, Afe_Olympus),
		},
	},

    .feedControl = {
        CONFIG_FEED_CONTROL_INIT_HEADER(GlobalConfig_RW.feedControl),
    },

#if (DEBUG_TRACING == 1)
    .qmv = {
    	CONFIG_QUICK_MEAS_VIEW_INIT_HEADER(),
	},
#endif

	.power = {
		CONFIG_POWER_MANAGEMENT_INIT_HEADER(GlobalConfig_RW.power, powerNonPersist),
	},
};

/******   Interrupts    ******/
#include <esirisc/interrupt.h>
#include "MeasEngine_Olympus.h"
#include "olympus_1p2.h"
#include "Isr.h"
#include "BL_interface.h"

void Interrupts_Setup(void)
{
	if(BL_connect())
	{
		// Setup ISR vectors
		BL_interface *bl = BL_GetInterface();

		bl->ISR_register( VectorNumber_Vtimer0, TimerIsr0);
		bl->ISR_register( VectorNumber_Vtimer1, TimerIsr1);
#if UART_INSTANCE == 0
		bl->ISR_register( VectorNumber_Vuart0, Uart0Isr);
#else
		bl->ISR_register( VectorNumber_Vuart1, Uart1Isr);
#endif
		bl->ISR_register( VectorNumber_Vafe, AfeIsr);
		//bl->ISR_register( VectorNumber_VdotProduct, DotProductIsr);
		//bl->ISR_register( VectorNumber_VdmaUart0,);
		//bl->ISR_register( VectorNumber_VdmaUart1,);
		//bl->ISR_register( VectorNumber_VdmaI2c,);
		bl->ISR_register( VectorNumber_Vgpio, GpioIsr);  // I2c NAK bug work-around
		//bl->ISR_register( VectorNumber_Vpwm0, PwmTimerIsr0);
		bl->ISR_register( VectorNumber_Vpwm1234, PwmTimerIsr1);	// low power timer
		bl->ISR_register( VectorNumber_Vi2cSlave, I2cSlaveIsr);
#if (SHTD_FEATURE_ENABLE == 1)
		// bl->ISR_register( VectorNumber_Vshutdown, ShutdownIsr);
#endif
		//bl->ISR_register( VectorNumber_Vshutdown,);
		//bl->ISR_register( VectorNumber_Vps2c,);
		//bl->ISR_register( VectorNumber_Vps2h,);
		//bl->ISR_register( VectorNumber_Vi2cMaster,);
	}

	// Set interrupt priorities (all default to 0 (highest))
	//esi_interrupt_set_priority_0(0); 		// VectorNumber_Vtimer0			0
	//esi_interrupt_set_priority_1(0); 		// VectorNumber_Vtimer1			1
	//esi_interrupt_set_priority_2(0); 		// VectorNumber_Vuart0			2
	//esi_interrupt_set_priority_3(0); 		// VectorNumber_Vuart1			3
	esi_interrupt_set_priority_4(1); 		// VectorNumber_Vafe			4
	//esi_interrupt_set_priority_5(0); 		// VectorNumber_VdotProduct		5
	//esi_interrupt_set_priority_6(0); 		// VectorNumber_VdmaUart0		6
	//esi_interrupt_set_priority_7(0); 		// VectorNumber_VdmaUart1		7
	//esi_interrupt_set_priority_8(0); 		// VectorNumber_VdmaI2c        	8
	//esi_interrupt_set_priority_9(0); 		// VectorNumber_Vgpio          	9
	//esi_interrupt_set_priority_10(0); 	// VectorNumber_Vpwm0          	10
	//esi_interrupt_set_priority_11(0); 	// VectorNumber_Vpwm1          	11
	//esi_interrupt_set_priority_12(0); 	// VectorNumber_Vi2cSlave      	12
	//esi_interrupt_set_priority_13(0); 	// VectorNumber_Vshutdown      	13
	//esi_interrupt_set_priority_14(0); 	// VectorNumber_Vps2c          	14
	//esi_interrupt_set_priority_15(0); 	// VectorNumber_Vps2h          	15
	//esi_interrupt_set_priority_16(0); 	// VectorNumber_Vi2cMaster     	16

	// Enable all used interrupts to the CPU
	esi_interrupt_set_mask(
		(1 << VectorNumber_Vtimer0) |
		//(1 << VectorNumber_Vtimer1) |
		//(1 << VectorNumber_Vuart0) |
		//(1 << VectorNumber_Vuart1) |
		(1 << VectorNumber_Vafe) |
		//(1 << VectorNumber_VdotProduct) |
		//(1 << VectorNumber_VdmaUart0) |
		//(1 << VectorNumber_VdmaUart1) |
		//(1 << VectorNumber_VdmaI2c) |
		(1 << VectorNumber_Vgpio) |				// I2c NAK bug work-around
		//(1 << VectorNumber_Vpwm0) |
		(1 << VectorNumber_Vpwm1234) |			// low power timer
		(1 << VectorNumber_Vi2cSlave) |
#if (SHTD_FEATURE_ENABLE == 1)
		// (1 << VectorNumber_Vshutdown) |
#endif
		//(1 << VectorNumber_Vps2c) |
		//(1 << VectorNumber_Vps2h) |
		//(1 << VectorNumber_Vi2cMaster) |
		esi_interrupt_get_mask());

    // do project specific emergency bootloader entry check
    EmergencyBootloaderAccessCheck();
}

void __attribute__((interrupt)) AfeIsr( void )
{
	// clear AFE peripheral interrupt
	OLY_REG_WRITE( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL, OLY_REG_READ( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL ) );
	// clear EnSillica interrupt routed to Cirque AFE block
	esi_interrupt_acknowledge(VectorNumber_Vafe);
	// re-enable global interrupts to let higher priority ints in.
	esi_interrupt_enable();
	// process AFE interrupt
	MeasEngine_Olympus_ISR();
}

#include "DotProductEngine.h"
void __attribute__((interrupt)) DotProductIsr( void )
{
	// process dot product interrupt
	DotProductEngine_InterruptHandler();
	// clear EnSillica interrupt routed to Cirque DotProduct block
    esi_interrupt_acknowledge(VectorNumber_VdotProduct);
}

//-----------------------------------------------------------------------------
// CmdInterfaces
//-----------------------------------------------------------------------------

CmdInterface_CmdRespStructUnion CmdInterface_CmdBuffer;
CmdInterface_CmdRespStructUnion CmdInterface_RespBuffer;

CmdInterface_Info_t ExtAccessCmdInterface =
{
    .HeaderID = EXTACCESSINTERFACE_HEADER_ID,
    .FooterID = EXTACCESSINTERFACE_FOOTER_ID,

    .CmdInterfaceState = CMDINTERFACESTATE_AQUIRING_HEADER,
    .ByteIndex = 0,

    .CmdBufferIndex  = 0,
    .Checksum = 0x0000,
    .CommandPending = false,

    .pCmdBuffer = &CmdInterface_CmdBuffer,
    .pRespBuffer = &CmdInterface_RespBuffer,
};

//-------------------------------------------------------------------
// Olympus Meas Engine
//-------------------------------------------------------------------
MeasEngine_Olympus_t measEngineOlympus;

//-----------------------------------------------------------------------------
// CustomMeas
//-----------------------------------------------------------------------------

// ----- persisted info
__attribute__((section(".sect_CustomMeasInfo"))) CustomMeasPersistData_t CustomMeasPersistData;
// ----- end persisted info

void CustomMeasPersistedInfoInit(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
	CustomMeasPersistData.CustomMeasPersistKey.header = CUSTOMMEAS_PERSIST_KEY_HEADER;
	CustomMeasPersistData.CustomMeasPersistKey.version = PROJECT_ID;

	pCustomMeasTaskInfo->pCustomMeasConfig->Enable = 0;
	pCustomMeasTaskInfo->pCustomMeasConfig->msFrameTime = 10;
	pCustomMeasTaskInfo->pCustomMeasConfig->Persist = 0;
	pCustomMeasTaskInfo->pCustomMeasConfig->Restore = 0;
	pCustomMeasTaskInfo->pCustomMeasConfig->POR_Enable = 0;
	pCustomMeasTaskInfo->pCustomMeasConfig->LowPowerMode = 0;

	for(size_t i = 0; i < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS; ++i)
	{
		pCustomMeasTaskInfo->pGroupInfoArray[i].Mode = 0;
		pCustomMeasTaskInfo->pGroupInfoArray[i].CalConfig = 0;
		pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.framesBetweenComps = 750;
		pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.compNegativityThreshold = -75;
		pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.compSpeedThreshold = 300;
		pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.activityThreshold = 600;
		pCustomMeasTaskInfo->pGroupInfoArray[i].BckGndCalParams.activityTimeout = 150;
	}

	for(size_t i = 0; i < CUSTOMMEAS_NUM_INFO_SLOTS; ++i)
	{
		// init meas info array
		pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo = 0;

		for(size_t j = 0; j < CUSTOMMEAS_ELECTRODE_STATES_ARRAY_SIZE; ++j)
		{
			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ElectrodeStates[j] = 0;
		}

		pCustomMeasTaskInfo->pCustomMeasInfoArray[i].Gain = 0;
		pCustomMeasTaskInfo->pCustomMeasInfoArray[i].GlobalOffset = 0;
		pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ChannelOffsetMultiplier = 1;

		for(size_t j = 0; j < CUSTOMMEAS_CHANNEL_OFFSETS_ARRAY_SIZE; ++j)
		{
			pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ChannelOffsets[j] = 0;
		}

		pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ToggleFrequency = 19;
		pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ApertureLength = 0;
		pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ADCChannelMask = 0xFFFF;
		pCustomMeasTaskInfo->pCustomMeasInfoArray[i].Waveform = 0;
	}

	for(size_t i = 0; i < CUSTOMMEAS_NUM_RESULT_SLOTS; ++i)
	{
		pCustomMeasTaskInfo->pNoiseConfigArray[i].AltFreqIndex = 0;
		pCustomMeasTaskInfo->pNoiseConfigArray[i].NoiseThreshold = 200;
		pCustomMeasTaskInfo->pNoiseConfigArray[i].MaxAltAdjustmentPerFrame = 10;
		pCustomMeasTaskInfo->pNoiseConfigArray[i].AltAdjustmentFilterWeight = 25;
		pCustomMeasTaskInfo->pNoiseConfigArray[i].CleanCleanCountThreshold = 5;
	}

	CustomMeas_LoadFromGenerated(pCustomMeasTaskInfo);

	for(size_t i = 0; i < CUSTOMMEAS_NUM_INFO_SLOTS; ++i)
	{
		// init transient suppression configs
		pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel = TRANSIENT_SUPPRESSION_ADC_CHANNEL;
		pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].MaxConsecutive = TRANSIENT_SUPPRESSION_MAX_CONSECUTIVE;
		pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].MinThreshold = TRANSIENT_SUPPRESSION_MIN_THRESHOLD;
		pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].MaxThreshold = TRANSIENT_SUPPRESSION_MAX_THRESHOLD;
		pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].CalibrationWeight = TRANSIENT_SUPPRESSION_CAL_WEIGHT;
	}
}

Olympus_MeasurementResult_t CustomMeasResultArray[CUSTOMMEAS_NUM_RESULT_SLOTS];
Olympus_MeasurementResult_t CustomMeasAltFreqResultArray[CUSTOMMEAS_NUM_RESULT_SLOTS];
Olympus_MeasurementResult_t CustomMeasAltFreqOffsetArray[CUSTOMMEAS_NUM_RESULT_SLOTS] = {0};
CustomMeasNoiseData_t CustomMeasNoiseDataArray[CUSTOMMEAS_NUM_RESULT_SLOTS] = {0};

uint16_t TransientSuppressionChannelData[CUSTOMMEAS_NUM_MEAS] = {0};
uint16_t TransientSuppressionChannelAltData[CUSTOMMEAS_NUM_MEAS] = {0};

__attribute__((section(".sect_UpsetRecovery"))) Olympus_MeasurementResult_t CustomMeasCalibrationArray[CUSTOMMEAS_NUM_RESULT_SLOTS] = {0};

MeasEngineDescriptor_Olympus_t CustomMeasMeasEngineDescriptor =
{
	.LAST = 1,
	.STOP = 1,
	.R_IDX = 0,
	.RE = 0,
	.M_IDX = 0,
	.XH = 0,
	.Freq_Sync = 0,
	.OS_IDX = 0,
	.P = 0,
	.E_IDX = 0,
	.R2 = 1,
	.DR = 1,
	.P_IDX = 0,
};

MeasEngineSet_Olympus_t CustomMeasMeasEngineSet =
{
	.descriptorBaseAddr = &CustomMeasMeasEngineDescriptor,
	.patternBaseAddr = &CustomMeasPatternVector,
	.electrodeBaseAddr = &CustomMeasElectrodeVector,
	.offsetBaseAddr = &CustomMeasOffsetVector,
	.offset2BaseAddr = &CustomMeasOffset2Vector,
	.miscBaseAddr = &CustomMeasMiscVector,

	.autoStoreResults = false,
	.transposeResultsForDemux = false,
	.maxEnabledADCCount = 0,
	.orthoMatrixSize = 0,
	.resultBaseAddr = NULL,

	//.measCallback = CustomMeas_ProcessMeas,
	//.callbackContext = &CustomMeasTaskInfo,
};

compState_t CustomMeasGroupBckGndCompStateArray[CUSTOMMEAS_NUM_GROUP_INFO_SLOTS] =
{
	{
		.firstComp = true,
		.compNow = true,
		.compCount = 0,
	},
	{
		.firstComp = true,
		.compNow = true,
		.compCount = 0,
	},
	{
		.firstComp = true,
		.compNow = true,
		.compCount = 0,
	},
	{
		.firstComp = true,
		.compNow = true,
		.compCount = 0,
	},
	{
		.firstComp = true,
		.compNow = true,
		.compCount = 0,
	},
};

uint32_t CustomMeasChannelNoiseArray[CUSTOMMEAS_MAX_NOISE_CHANNELS] = {0};

typedef struct
{
	uint8_t measIndex;
	uint8_t resultIndex;
	int16_t threshold;
} ElectrodeButtonConfig_t;

static ElectrodeButtonConfig_t ElectrodeButtonConfigs[2] =
{
	{ // AS Button
		.measIndex = 2,
		.resultIndex = 11,
		.threshold = 10000,
	},
	{ // DS Button
		.measIndex = 2,
		.resultIndex = 12,
		.threshold = 10000,
	},
};

static uint32_t ButtonState = 0;

const ElectrodeLEDConfig_t ElectrodeLEDConfigs[16] = 
{
	{ .pinIndex = 27, .reserved = 0 }, // SL6
	{ .pinIndex = 28, .reserved = 0 }, // SL5
	{ .pinIndex = 29, .reserved = 0 }, // SL4
	{ .pinIndex = 30, .reserved = 0 }, // SL3
	{ .pinIndex = 31, .reserved = 0 }, // SL2
	{ .pinIndex = 32, .reserved = 0 }, // SL1
	{ .pinIndex = 33, .reserved = 0 }, // S_CENTER
	{ .pinIndex = 34, .reserved = 0 }, // SR1
	{ .pinIndex = 35, .reserved = 0 }, // SR2
	{ .pinIndex = 36, .reserved = 0 }, // SR3
	{ .pinIndex = 37, .reserved = 0 }, // SR4
	{ .pinIndex = 38, .reserved = 0 }, // SR5
	{ .pinIndex = 39, .reserved = 0 }, // SR6
	{ .pinIndex = 40, .reserved = 0 }, // LOW_POWER_LED
	{ .pinIndex = 41, .reserved = 0 }, // LIVE_WIRE_LED
	{ .pinIndex = 42, .reserved = 0 }, // DEEP_SCAN_LED
};
const size_t ElectrodeLEDConfigsSize = sizeof(ElectrodeLEDConfigs) / sizeof(ElectrodeLEDConfigs[0]);

uint32_t ElectrodeLED_CurrentState = 0x0001;
COMPILE_TIME_ASSERT(sizeof(ElectrodeLEDConfigs) / sizeof(ElectrodeLEDConfigs[0]) <= 32, ElectrodeLEDConfigs_must_not_exceed_32_for_ElectrodeLED_CurrentState);

int16_t StudDetectValues[13] = {0};
bool RecalibrationNeeded = false;
#define STUD_DETECT_THRESHOLD 700
#define STUD_DETECT_HYSTERESIS 100
#define NEGATIVITY_SUM_THRESHOLD -6000

void UpdateStudDetectValues(int16_t* frameImage, int16_t* studDetectValues)
{
	// grab indexes that correspond to the stud detect values in the frame image
	static int indexes[13] = {1, 3, 5, 7, 9, 11, 13, 15, 16+1, 16+3, 16+5, 16+7, 16+9};
	int32_t negativitySum = 0;
	for(size_t i = 0; i < 13; ++i)
	{
		studDetectValues[i] = frameImage[indexes[i]];
		if(studDetectValues[i] < 0)
		{
			negativitySum += studDetectValues[i];
		}
	}
	if(negativitySum < NEGATIVITY_SUM_THRESHOLD)
	{
		RecalibrationNeeded = true;
	}
	else
	{
		RecalibrationNeeded = false;
	}
}

static bool WakeButtonState = false;
void CheckWakeButton()
{
    // get wakebuttonState from ldo register
    uint32_t ldoReg = OLY_REG_READ(_SysController.LDO, A_SYS_LDO);
    bool newWakeButtonState = ((ldoReg & A_SYS_LDO__SHTD_REQ) != 0u);
    if (WakeButtonState != newWakeButtonState)
    {
        InactivityShutdown_NotifyActivity();
    }
    WakeButtonState = newWakeButtonState;
}

void ProcessElectrodeButtons(Olympus_MeasurementResult_t *pResultsArray);

void SetElectrodeLeds();

void CustomMeasEndOfFrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
    // User-defined end of frame processing can be added here
	UpdateStudDetectValues(pCustomMeasTaskInfo->pResultsArray[0].result, StudDetectValues);
	// button handling
    CheckWakeButton();
	// electrode button handling
    ProcessElectrodeButtons(pCustomMeasTaskInfo->pResultsArray);
    SetElectrodeLeds();
}

void SetElectrodeLeds()
{
    // set electrode leds based on stud detect values
    for (size_t i = 0; i < sizeof(StudDetectValues) / sizeof(StudDetectValues[0]); ++i)
    {
        // Apply hysteresis to avoid LED chattering near threshold.
        const uint32_t ledMask = (1u << i);
        const bool wasOn = (ElectrodeLED_CurrentState & ledMask) != 0u;

        if (wasOn)
        {
            if (StudDetectValues[i] < (STUD_DETECT_THRESHOLD - STUD_DETECT_HYSTERESIS))
            {
                ElectrodeLED_CurrentState &= ~ledMask;
            }
        }
        else
        {
            if (StudDetectValues[i] > (STUD_DETECT_THRESHOLD + STUD_DETECT_HYSTERESIS))
            {
                ElectrodeLED_CurrentState |= ledMask;
            }
        }
    }
    if (RecalibrationNeeded)
    {
        ElectrodeLED_CurrentState |= (1u << 14); // turn on LIVE_WIRE_LED to show a calibration is needed
    }
    else
    {
        ElectrodeLED_CurrentState &= ~(1u << 14); // turn off LIVE_WIRE_LED to show a calibration is not needed
    }
    if (true)
    {
        ElectrodeLED_CurrentState |= (1u << 13); // turn on LOW_POWER_LED to show the system is active
    }
}

void ProcessElectrodeButtons(Olympus_MeasurementResult_t *pResultsArray)
{
    uint32_t newButtonState = 0;
    for (size_t i = 0; i < sizeof(ElectrodeButtonConfigs) / sizeof(ElectrodeButtonConfigs[0]); ++i)
    {
        // process each electrode button config
        ElectrodeButtonConfig_t *btnConfig = &ElectrodeButtonConfigs[i];
        int16_t rawValue = pResultsArray[btnConfig->measIndex].result[btnConfig->resultIndex];
        if (rawValue > btnConfig->threshold)
        {
            // handle button press
            newButtonState |= (1 << i);
        }
    }
    if (newButtonState != ButtonState)
    {
        // handle button state change - only act on press events
        for (size_t i = 0; i < sizeof(ElectrodeButtonConfigs) / sizeof(ElectrodeButtonConfigs[0]); ++i)
        {
            bool wasPressed = (ButtonState & (1 << i)) != 0;
            bool isPressed = (newButtonState & (1 << i)) != 0;
            if (!wasPressed && isPressed)
            {
                InactivityShutdown_NotifyActivity();
                DEBUG_PRINTF("Button %d pressed\n", i);
                if (i == 0)
                {
                    // AS button: shutdown
                    DEBUG_PRINTF("Shutdown triggered by AS button\n");
                    ShutdownControl_Shutdown();
                }
                if (i == 1)
                {
                    // DS button: force calibration
                    CustomMeasPersistData.CustomMeasGroupInfoArray[0].CalConfig |= GROUP_CALCONFIG_FORCECAL; // Force compensation
                    DEBUG_PRINTF("Force compensation triggered for Group 0\n");
                }
            }
        }
    }
    ButtonState = newButtonState;
}

CustomMeasTaskInfo_t CustomMeasTaskInfo =
{
    .CustomMeasState = CustomMeasState_Idle,
    .PatternIndex = 0,
	.ResultIndex = 0,
	.NumResultsPerMeas = CUSTOMMEAS_NUM_RESULTS_PER_MEAS,

    .pCustomMeasConfig = &CustomMeasPersistData.CustomMeasConfig,

	.pCustomMeasInfoArray = CustomMeasPersistData.CustomMeasInfoArray,
    .CustomMeasInfoArraySize = sizeof( CustomMeasPersistData.CustomMeasInfoArray ) / sizeof( CustomMeasPersistData.CustomMeasInfoArray[0]),

    .pResultsArray = CustomMeasResultArray,
	.pAltFreqResultsArray = CustomMeasAltFreqResultArray,
	.pAltFreqOffsetArray = CustomMeasAltFreqOffsetArray,
	//.pProcessedResultsArray = CustomMeasProcessArray,
	.pTransientSuppressionInfoArray = CustomMeasPersistData.CustomMeasTransientSuppressionInfoArray,
	.pTransientSuppressionChannelData = TransientSuppressionChannelData,
	.pTransientSuppressionChannelAltData = TransientSuppressionChannelAltData,

    .pMeasEngine = &measEngineOlympus,
	.pMeasEngineSet = &CustomMeasMeasEngineSet,
    .pMeasEngineDescriptor = &CustomMeasMeasEngineDescriptor,
	.pWFandFilterData = &MultiSample_FilterAndWF,

	.filterAndWaveformNeedsSetup = true,
    .frameTimeStampActive = false,
    .frameTimeStamp = 0,

	.hHID = NULL,

	.pGroupInfoArray = CustomMeasPersistData.CustomMeasGroupInfoArray,
	.pCalibrationArray = CustomMeasCalibrationArray,

	.pBckGndCompStateArray = CustomMeasGroupBckGndCompStateArray,

	.pNoiseConfigArray = CustomMeasPersistData.CustomMeasNoiseConfigArray,
	.pNoiseDataArray = CustomMeasNoiseDataArray,
	.pChannelNoiseArray = CustomMeasChannelNoiseArray,
	.pEndOfFrameCallback = CustomMeasEndOfFrameCallback,
};

////-----------------------------------------------------------------------------
//// ExtAccess_MeasInterface processing
////-----------------------------------------------------------------------------

ExtAccess_MeasInterface_CustomMeas_Info_t ExtAccess_MeasInterface_CustomMeas_Info =
{
	.globalDataRegionInfo = {(uint8_t*)&CustomMeasPersistData.CustomMeasConfig, sizeof(CustomMeasPersistData.CustomMeasConfig), sizeof(CustomMeasPersistData.CustomMeasConfig)},
	.measInfoDataRegionInfo = {(uint8_t*)CustomMeasPersistData.CustomMeasInfoArray, sizeof(CustomMeasPersistData.CustomMeasInfoArray), sizeof(CustomMeasPersistData.CustomMeasInfoArray[0])},
	.groupInfoDataRegionInfo = {(uint8_t*)CustomMeasPersistData.CustomMeasGroupInfoArray, sizeof(CustomMeasPersistData.CustomMeasGroupInfoArray), sizeof(CustomMeasPersistData.CustomMeasGroupInfoArray[0])},
	.resultDataRegionInfo = {(uint8_t*)CustomMeasResultArray, sizeof(CustomMeasResultArray), sizeof(CustomMeasResultArray[0])},
	.calibrationDataRegionInfo = {(uint8_t*)CustomMeasCalibrationArray, sizeof(CustomMeasCalibrationArray),sizeof(CustomMeasCalibrationArray[0])},
	.noiseInfoDataRegionInfo = {(uint8_t*)CustomMeasPersistData.CustomMeasNoiseConfigArray, sizeof(CustomMeasPersistData.CustomMeasNoiseConfigArray),sizeof(CustomMeasPersistData.CustomMeasNoiseConfigArray[0])},
	.transientSuppressionInfoDataRegionInfo = {(uint8_t*)CustomMeasPersistData.CustomMeasTransientSuppressionInfoArray, sizeof(CustomMeasPersistData.CustomMeasTransientSuppressionInfoArray),sizeof(CustomMeasPersistData.CustomMeasTransientSuppressionInfoArray[0])},
	.bCustomMeasWritten = false,
};

ExtAccess_MeasInterface_ProcessInfo_t ExtAccess_MeasInterface_CustomMeas_ProcessInfo =
{
	.InterfaceType = ExtAccess_MeasInterfaces_CustomMeas,
	.InterfaceProcessor = ExtAccess_MeasInterface_CustomMeasProcess,
	.pInterfaceProcessorInfo = (void*)&ExtAccess_MeasInterface_CustomMeas_Info,
	.InterfaceSetWritten = ExtAccess_CustomMeasSetWritten,
	.InterfaceGetWritten = ExtAccess_CustomMeasGetWritten,
};

ExtAccess_MeasInterface_ProcessInfo_t* ExtAccess_MeasInterface_Processors[] =
{
	&ExtAccess_MeasInterface_CustomMeas_ProcessInfo,
};

const size_t ExtAccess_MeasInterface_Processors_Count = sizeof(ExtAccess_MeasInterface_Processors) / sizeof(ExtAccess_MeasInterface_ProcessInfo_t*);

////-----------------------------------------------------------------------------
//// ExtAccess_PeripheralInterface processing
////-----------------------------------------------------------------------------

#define GPIO_TOTAL_NUM				(17)
#define GPIO_REGS_WIDTH_IN_BYTES	(4)

PeripheralInterface_Gpio_Info_t PeripheralInterface_Gpio_Info =
{
	.totalNumGpio = GPIO_TOTAL_NUM,
	.gpioRegsWidthInBytes = GPIO_REGS_WIDTH_IN_BYTES,
};

uint32_t PeripheralInterface_Gpio_Mask =
	//(1 <<  0 | // GPIO 0			Not bonded out
	(1 <<  1) | // GPIO 1
	(1 <<  2) | // GPIO 2
	(1 <<  3) | // GPIO 3
	(1 <<  4) | // GPIO 4
	//(1 <<  5) | // GPIO 5			DR
	(1 <<  6) | // GPIO 6
	(1 <<  7) | // GPIO 7
	//(1 <<  8) | // GPIO 8			UART RX
	//(1 <<  9) | // GPIO 9			UART TX
	//(1 << 10) | // GPIO 10		JTAG RSTB
	//(1 << 11) | // GPIO 11		Electrode RXTX47, JTAG TMS
	//(1 << 12) | // GPIO 12		Electrode RXTX46, JTAG TCK
	//(1 << 13) | // GPIO 13		Electrode RXTX45, JTAG TDI
	//(1 << 14) | // GPIO 14		Electrode RXTX44
	//(1 << 15) | // GPIO 15		Electrode RXTX43
	//(1 << 16) | // GPIO 16		Electrode RXTX42
	0;

ExtAccess_PeripheralInterface_Gpio_Info_t ExtAccess_PeripheralInterface_Gpio_Info =
{
	.InfoDataRegionInfo = {(uint8_t*)&PeripheralInterface_Gpio_Info, sizeof(PeripheralInterface_Gpio_Info), NULL, ExtAccess_PeripheralInterfaces_ReadOnlyAccess},
	.MaskInfoDataRegionInfo = {(uint8_t*)&PeripheralInterface_Gpio_Mask, sizeof(PeripheralInterface_Gpio_Mask), NULL, ExtAccess_PeripheralInterfaces_ReadOnlyAccess},
	.DataOutInfoDataRegionInfo = {(uint8_t*)A_GPIO_DATA_OUT, GPIO_REGS_WIDTH_IN_BYTES, (uint8_t*)&PeripheralInterface_Gpio_Mask, ExtAccess_PeripheralInterfaces_ReadWriteAccess},
	.DataInDataRegionInfo = {(uint8_t*)A_GPIO_DATA_IN, GPIO_REGS_WIDTH_IN_BYTES, (uint8_t*)&PeripheralInterface_Gpio_Mask, ExtAccess_PeripheralInterfaces_ReadWriteAccess},
	.InputEnableDataRegionInfo = {(uint8_t*)A_GPIO_IE, GPIO_REGS_WIDTH_IN_BYTES, (uint8_t*)&PeripheralInterface_Gpio_Mask, ExtAccess_PeripheralInterfaces_ReadWriteAccess},
	.OutputEnableDataRegionInfo = {(uint8_t*)A_GPIO_OE, GPIO_REGS_WIDTH_IN_BYTES, (uint8_t*)&PeripheralInterface_Gpio_Mask, ExtAccess_PeripheralInterfaces_ReadWriteAccess},
	.OpenDrainDataRegionInfo = {(uint8_t*)A_GPIO_OD, GPIO_REGS_WIDTH_IN_BYTES, (uint8_t*)&PeripheralInterface_Gpio_Mask, ExtAccess_PeripheralInterfaces_ReadWriteAccess},
	.PullUpDownEnableDataRegionInfo = {(uint8_t*)A_GPIO_PULL_EN, GPIO_REGS_WIDTH_IN_BYTES, (uint8_t*)&PeripheralInterface_Gpio_Mask, ExtAccess_PeripheralInterfaces_ReadWriteAccess},
	.PullPolarityDataRegionInfo = {(uint8_t*)A_GPIO_PULL_POL, GPIO_REGS_WIDTH_IN_BYTES, (uint8_t*)&PeripheralInterface_Gpio_Mask, ExtAccess_PeripheralInterfaces_ReadWriteAccess},
	.bGpioWritten = false,
};

ExtAccess_PeripheralInterface_ProcessInfo_t ExtAccess_PeripheralInterface_Gpio_ProcessInfo =
{
	.InterfaceType = ExtAccess_PeripheralInterfaces_GPIO,
	.InterfaceProcessor = ExtAccess_PeripheralInterface_GpioProcess,
	.pInterfaceProcessorInfo = (void*)&ExtAccess_PeripheralInterface_Gpio_Info,
	.InterfaceSetWritten = ExtAccess_GpioSetWritten,
	.InterfaceGetWritten = ExtAccess_GpioGetWritten,
};


PeripheralInterface_I2c_Diagnostic_t PeripheralInterface_I2c_Diagnostic =
{
	.resetCount = 0,
};

ExtAccess_PeripheralInterface_I2c_Info_t ExtAccess_PeripheralInterface_I2c_Info =
{
	.DiagnosticDataRegionInfo = {(uint8_t*)&PeripheralInterface_I2c_Diagnostic, sizeof(PeripheralInterface_I2c_Diagnostic), NULL, ExtAccess_PeripheralInterfaces_ReadOnlyAccess},
	.bI2cWritten = false,
};

ExtAccess_PeripheralInterface_ProcessInfo_t ExtAccess_PeripheralInterface_I2c_ProcessInfo =
{
	.InterfaceType = ExtAccess_PeripheralInterfaces_I2C,
	.InterfaceProcessor = ExtAccess_PeripheralInterface_I2cProcess,
	.pInterfaceProcessorInfo = (void*)&ExtAccess_PeripheralInterface_I2c_Info,
	.InterfaceSetWritten = ExtAccess_I2cSetWritten,
	.InterfaceGetWritten = ExtAccess_I2cGetWritten,
};


ExtAccess_PeripheralInterface_ProcessInfo_t* ExtAccess_PeripheralInterface_Processors[] =
{
	&ExtAccess_PeripheralInterface_Gpio_ProcessInfo,
	&ExtAccess_PeripheralInterface_I2c_ProcessInfo,
};

const uint32_t ExtAccess_PeripheralInterface_Processors_Count = sizeof(ExtAccess_PeripheralInterface_Processors) / sizeof(ExtAccess_PeripheralInterface_ProcessInfo_t*);


//-----------------------------------------------------------------------------
// Upset Recovery
//-----------------------------------------------------------------------------

// array of memory regions to be checksummed for upset recovery
UpsetRecoveryChecksumRegion_t UpsetChecksumRegionArray[] =
{
	[0] =
	{
		.startAddress = (uint32_t)(uint8_t*)&CustomMeasPersistData.CustomMeasConfig,
		.length = sizeof(CustomMeasConfig_t),
	},
	[1] =
	{
		.startAddress = (uint32_t)(uint8_t*)CustomMeasPersistData.CustomMeasGroupInfoArray,
		.length = sizeof(CustomMeasPersistData.CustomMeasGroupInfoArray),
	},
	[2] =
	{
		.startAddress = (uint32_t)(uint8_t*)CustomMeasPersistData.CustomMeasInfoArray,
		.length = sizeof(CustomMeasPersistData.CustomMeasInfoArray),
	},
};

// structure indicating the location and number of checksum regions
UpsetRecoveryChecksumRegionSet UpsetChecksumRegions =
{
	.numRegions = sizeof(UpsetChecksumRegionArray) / sizeof(UpsetChecksumRegionArray[0]),
	.pRegions = UpsetChecksumRegionArray,
};

//-----------------------------------------------------------------------------
// Emergency Bootloader Access
//-----------------------------------------------------------------------------

#ifdef EMERGENCY_BOOTLOADER_ACCESS
#include "BL_interface.h"
void EmergencyBootloaderAccessCheck(void)
{
	// EMERGENCY_BOOTLOADER_GPIO grounded at POR to activate bootloader
	*A_GPIO_OE &= ~(1 << EMERGENCY_BOOTLOADER_GPIO);
	*A_GPIO_IE |= (1 << EMERGENCY_BOOTLOADER_GPIO);
	*A_GPIO_PULL_POL &= ~(1 << EMERGENCY_BOOTLOADER_GPIO);
	*A_GPIO_PULL_EN |= (1 << EMERGENCY_BOOTLOADER_GPIO);

	BL_interface *bl = BL_GetInterface();
	int32_t blCountdown = 50000;

	while(1)
	{
		if( (*A_GPIO_DATA_IN & (1 << EMERGENCY_BOOTLOADER_GPIO)) != 0 )
	break;
		if(--blCountdown < 0)
			bl->enter_bootloader();
	}
}
#else
void EmergencyBootloaderAccessCheck(void){}
#endif //EMERGENCY_BOOTLOADER_ACCESS


