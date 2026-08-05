/*
 * Level Sense Application
 */

#include <stdio.h>
#include <string.h>
#include <esirisc/interrupt.h>
#include "olympus_1p2.h"
#include "BL_interface.h"
#include "PlatformFunctions.h"
#include "CRQ_API.h"
#include "CRQ_DebugOutApi_UART.h"
#include "CRQ_TimestampApi.h"
#include "TimerHw.h"
#include "Config.h"
#include "FeedControl.h"
#include "HID.h"
#include "HidInfo.h"
#include "PowerManager.h"
#include "AfePwrMgmt.h"
#include "AfePwrMgmt_Olympus.h"

#include "ExtAccessCmdInterface.h"

#include "cmsis_os.h"
#include "Isr.h"
#include "ProjectConfig.h"

#if (SHTD_FEATURE_ENABLE == 1)
#include "ShutdownControl.h"
#endif

#include "GpioIsrManager.h"
#include "PowerLib.h"
#include "CRQ_HostDataReadyApi_Gpio.h"
#include "UpsetRecovery.h"
#include "CustomMeas.h"
#include "CustomMeas_Olympus.h"
#include "InactivityShutdown.h"
#include "Watchdog.h"
#include "DebugPrintf.h"

// debug
#include "DebugGpio.h"

#define INACTIVITY_SHUTDOWN_TIMEOUT_US (45u * 1000u * 1000u)

extern CustomMeasTaskInfo_t CustomMeasTaskInfo;
extern UpsetRecoveryChecksumRegionSet UpsetChecksumRegions;

int main()
{
    CRQ_HID_t	hHID;

#if (HOST_DR_USE_DELAY == 1)
    bool HostDRDelayTimestampValid = false;
    uint32_t HostDRDelayTimestamp;
#endif

    Interrupts_Setup();
	Platform_Setup();

	//#warning WARNING - WATCHDOG DISABLED
	Watchdog_Start(210000); // 210 ms (just longer than max sleep time)

	GPIOs_Setup();
	GpioIsrManager_Init();

	// Initialize ExtAccess
	ExtAccess_PeripheralInterfaces_Init(ExtAccess_PeripheralInterface_Processors, ExtAccess_PeripheralInterface_Processors_Count);

	// Timestamp
	Timestamp_Init();

	// Power sub-system
	Power_Init();

	// Init Host Data Ready (on GPIO0 (42 pin package) and GPIO6 (64 pin package) and GPIO8 (64Pin Nebo package)
	Cirque_HostDataReadyApi->Init();
	Cirque_HostDataReadyApi->SetMask((1<<0) | (1<<6)| (1<<8));

	// Setup Configuration
	Config_Initialize(&GlobalConfig_RO.setHeader, &GlobalConfig_RW.setHeader, &GlobalConfig_RW_FactoryDefault.setHeader, &GlobalConfig_RO.sysInfo);

    // Initialize HID
    hHID = InitHidAndReportHandlers(NULL);
	DebugPrintf_Init(hHID);
    FeedControl__Init( &GlobalConfig_RW.feedControl, I2C_FEED_INTERFACE, PS2_FEED_INTERFACE );



    // Init power manager // 200 ms max sleep time
    PowerManager_Init(200000, (Config_PowerManagement_NonPersist_t *)GlobalConfig_RO.power.configDataHeader.nonPersistData);
    PowerManager_SuspendLowPowerUntil(0);

#if (SHTD_FEATURE_ENABLE == 1)
	ShutdownControl_Init();
#endif

    // power up the AFE, get the electrodes in a known state
    AfePwrMgmt_SetPower_Olympus( NULL, AfePwrMgmtStatus_Ready );
    MeasEngine_Olympus_Init(CustomMeasTaskInfo.pMeasEngine, CustomMeasTaskInfo.pWFandFilterData);
    // make one default measuerment (defined in ProjectConfig.h) to get electrodes in proper states
    StartMeasSet_Olympus(CustomMeasTaskInfo.pMeasEngine, CustomMeasTaskInfo.pMeasEngineSet);
    while(GetMeasStatus_Olympus(CustomMeasTaskInfo.pMeasEngine) == MeasEngineStatus_Measuring)
    {}
    AfePwrMgmt_SetPower_Olympus( NULL, AfePwrMgmtStatus_LowPower );

#ifdef ENABLE_UART_DEBUG_CHANNEL
	Cirque_DebugOutApi_UART_Functions.Init(Uart_ByteReceivedCallback);
#endif //ENABLE_UART_DEBUG_CHANNEL

    // LDO CONFIG ????
    //*A_SYS_LDO |= A_SYS_LDO__LDO24_REF_SEL;

	// Init CustomMeas
	CustomMeasTaskInfo.hHID = hHID;
	CustomMeas_Init(&CustomMeasTaskInfo);

	// Init upset recovery
	UpsetRecovery_Init(&UpsetChecksumRegions);

	// check for upset recovery
	if(!UpsetRecovery_IsKeyValid() ||
	   !UpsetRecovery_IsChecksumValid(UpsetRecovery_GenChecksum()))
	{
		// can't upset recover, init un-recoverable items
		CustomMeasPersistedInfoInit(&CustomMeasTaskInfo);
		CustomMeas_Restore(&CustomMeasTaskInfo);
		// qualify upset recovery
		UpsetRecovery_SetUpsetKey();
		UpsetRecovery_SetChecksum(UpsetRecovery_GenChecksum());
	}

	InactivityShutdown_Init(INACTIVITY_SHUTDOWN_TIMEOUT_US);

	// Main Processing Loop
	while (1)
	{

        // Process CustomMeas task
		CustomMeas_TaskProcess(&CustomMeasTaskInfo);

		// Process command interfaces
        //ExtAccessCmdInterface_ProcessCommand( &ExtAccessCmdInterface);

		Config_ProcessCommands();

		InactivityShutdown_Process();

		// reset the watchdog
		Watchdog_Kick();

		// send string every second
		static uint32_t lastDebugTimestamp = 0;
		uint32_t currentTimestamp = Cirque_GetTimestampUs();
		if(currentTimestamp - lastDebugTimestamp >= 1000000)
		{
			lastDebugTimestamp = currentTimestamp;
			DEBUG_PRINTF("Timestamp: %lu\n", currentTimestamp);
		}

#if (HOST_DR_USE_DELAY == 1)
		// Process delayed Host DR actions when I2C is not busy.
		if( ( (*A_I2C_CTL & A_I2C_CTL__BUSY) == 0)
			||
			// If I2C has been busy for 100ms or more, process HostDR actions anyway.
			// This can happen if ESD puts I2C in a strange, constantly busy state.
			( HostDRDelayTimestampValid && ( (Cirque_GetTimestampUs() - HostDRDelayTimestamp) >= 100000) ) )
		{
			HostDRDelayTimestampValid = false;
			HostDataReady_ProcessDelay();
		}
		else if(!HostDRDelayTimestampValid)
		{
			// I2C is busy and timestamp hasn't been taken yet.
			// Start timing the period where the I2C HW has prevented
			// processing HostDR actions. If it gets to be too long,
			// we'll process them anyway.
			HostDRDelayTimestampValid = true;
			HostDRDelayTimestamp = Cirque_GetTimestampUs();
		}
#endif

		// Process Power Management
        PowerManager_Process();
	}

	return 0;
}
