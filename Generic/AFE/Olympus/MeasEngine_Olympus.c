#include <stddef.h>
#include <string.h>
#if AFE_OLYMPUS_VER >= 102
#include "../Environment/Oly_1p2/Platform/Includes/olympus_1p2.h"
#else
    #error Olympus 1p0 has been deprecated
#endif
#include "PowerManager.h"
#include "MeasEngine_Olympus.h"
#include "PlatformFunctions.h"

static MeasEngine_Olympus_t *IsrContext;

typedef struct ESelShiftRegs_t
{
    // This is how the ESEL data is represented in the E_SEL_SHIFT#
    // registers. If looked at as a byte-array, it would be orderly
    // with every ESel's values one after another. (e.g. ESel0[7:0],
    // E0[15:8], E0[23:16], E0[31:24], E0[39:42], E0[47:40], E1[7:0],
    // E1[15:8], E1[23:16], ...)
    // Since the CPU is 32-bits, we can only access 32-bits at a time.
    uint32_t SHIFT[6];
} ESelShiftRegs_t;
typedef struct ESelSegments_t
{
    // This interprets the E_SEL_SHIFT# register data as 16-bit arrays where
    // each ESel is split into 3 segments. This makes it easier to relate the
    // same bits of one ESel to another (e.g. ESel1[15:0] | ESel2[15:0] | ESel3[15:0])
    uint16_t E0[3];
    uint16_t E1[3];
    uint16_t E2[3];
    uint16_t E3[3];
} ESelSegments_t;

typedef union {
    // Unifies the way the HW represents the ESel shift data and
    // the way we tend to use the ESel data.
    ESelSegments_t u16;
    ESelShiftRegs_t u32;
} ESelUnion_t;

static void CaptureESelDataIntoShiftRegisters(void)
{
    OLY_REG_WRITE(_AFE.CFG_SHIFT[0], A_AFE_CFG_SHIFT, A_AFE_CFG_SHIFT__MANUAL_SHIFT | A_AFE_CFG_SHIFT__CAPTURE_SHIFT);
    // Wait until shift finishes
    while( OLY_REG_READ(_AFE.CFG_SHIFT[0], A_AFE_CFG_SHIFT) & A_AFE_CFG_SHIFT__MANUAL_SHIFT);
}
static void ShiftOutESelShiftData(void)
{
    OLY_REG_WRITE(_AFE.CFG_SHIFT[0],   A_AFE_CFG_SHIFT,   A_AFE_CFG_SHIFT__MANUAL_SHIFT | A_AFE_CFG_SHIFT__MANUAL_LOAD);
    // We could wait for the shift to finish here, but other CPU code
    // can be executed while this shift happens.
}
static void ReadShiftContents(ESelShiftRegs_t *shiftRegs)
{
    shiftRegs->SHIFT[0] = OLY_REG_READ(_AFE.E_SEL_SHIFT[0], A_AFE_E_SEL_SHIFT0);
    shiftRegs->SHIFT[1] = OLY_REG_READ(_AFE.E_SEL_SHIFT[1], A_AFE_E_SEL_SHIFT1);
    shiftRegs->SHIFT[2] = OLY_REG_READ(_AFE.E_SEL_SHIFT[2], A_AFE_E_SEL_SHIFT2);
    shiftRegs->SHIFT[3] = OLY_REG_READ(_AFE.E_SEL_SHIFT[3], A_AFE_E_SEL_SHIFT3);
    shiftRegs->SHIFT[4] = OLY_REG_READ(_AFE.E_SEL_SHIFT[4], A_AFE_E_SEL_SHIFT4);
    shiftRegs->SHIFT[5] = OLY_REG_READ(_AFE.E_SEL_SHIFT[5], A_AFE_E_SEL_SHIFT5);
}
static void WriteShiftContents(ESelShiftRegs_t *shiftRegs)
{
    OLY_REG_WRITE(_AFE.E_SEL_SHIFT[0], A_AFE_E_SEL_SHIFT0, shiftRegs->SHIFT[0]);
    OLY_REG_WRITE(_AFE.E_SEL_SHIFT[1], A_AFE_E_SEL_SHIFT1, shiftRegs->SHIFT[1]);
    OLY_REG_WRITE(_AFE.E_SEL_SHIFT[2], A_AFE_E_SEL_SHIFT2, shiftRegs->SHIFT[2]);
    OLY_REG_WRITE(_AFE.E_SEL_SHIFT[3], A_AFE_E_SEL_SHIFT3, shiftRegs->SHIFT[3]);
    OLY_REG_WRITE(_AFE.E_SEL_SHIFT[4], A_AFE_E_SEL_SHIFT4, shiftRegs->SHIFT[4]);
    OLY_REG_WRITE(_AFE.E_SEL_SHIFT[5], A_AFE_E_SEL_SHIFT5, shiftRegs->SHIFT[5]);
}

void MeasEngine_Olympus_SetupElectrodesForIdle(void)
{
    ESelUnion_t eSel;
    uint16_t E_SEL_MASK[3];

    CaptureESelDataIntoShiftRegisters();

    ReadShiftContents(&eSel.u32);

    // Create mask of all bits in ESEL 1-3 (Any TX, DS, Self-cap, or RX pins)
    E_SEL_MASK[0] = eSel.u16.E1[0] | eSel.u16.E2[0] | eSel.u16.E3[0];
    E_SEL_MASK[1] = eSel.u16.E1[1] | eSel.u16.E2[1] | eSel.u16.E3[1];
    E_SEL_MASK[2] = eSel.u16.E1[2] | eSel.u16.E2[2] | eSel.u16.E3[2];

    // Use mask to clear bits away from ESEL 0 (TX or RX pins get set to Ground)
    eSel.u16.E0[0] &= ~E_SEL_MASK[0];
    eSel.u16.E0[1] &= ~E_SEL_MASK[1];
    eSel.u16.E0[2] &= ~E_SEL_MASK[2];

    // Clear ESel 1-3
    eSel.u16.E1[0] = 0;
    eSel.u32.SHIFT[2] = 0;
    eSel.u32.SHIFT[3] = 0;
    eSel.u32.SHIFT[4] = 0;
    eSel.u32.SHIFT[5] = 0;

    WriteShiftContents(&eSel.u32);

    ShiftOutESelShiftData();
}


void MeasEngine_Olympus_ISR( void )
{
    //bool nextMeasStarted;

    // Clear interrupt
    OLY_REG_WRITE( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL, OLY_REG_READ( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL ) );
    MeasEngine_Olympus_SetupElectrodesForIdle();

    // Set status now in-case the callback kicks off another measurement cycle
    IsrContext->status = MeasEngineStatus_Inactive;
    size_t index = IsrContext->descriptorIndex++;

    // Call callback if available
    if ( IsrContext->measCallback != NULL )
    {
        MeasEngineDescriptor_Olympus_t descriptor = ( ( MeasEngineDescriptor_Olympus_t * ) OLY_REG_READ( _AFE.DESC_BASE_ADDR, A_AFE_DESC_BASE_ADDR ) )[index];
        IsrContext->measCallback( IsrContext->callbackContext, descriptor, (Olympus_MeasurementResult_t*)A_AFE_ADC_RESULT0, NULL );
    }

    PowerManager_CantSuspend();
}

bool MeasEngine_Olympus_Init( MeasEngine_Olympus_t *context, const Olympus_WFandDecimationData_t *regFileData )
{
    if ( ( context == NULL ) || ( regFileData == NULL ) )
    {
        return false;
    }

    IsrContext = context;

    memset( context, 0, sizeof( *context ) );

    MeasEngine_Olympus_SetupFilterAndWaveform( regFileData );

    return true;
}

void MeasEngine_Olympus_UpdateFrameElectrodeExtension( Olympus_FrameElectrodeExtensionUnion_t frameSettings )
{
    const uint32_t FEEM_FEEC_mask = A_AFE_WF_CONFIG__FEEM_MASK | A_AFE_WF_CONFIG__FEEC_MASK;
    const uint32_t newSettings = ( frameSettings.u8 << 16 ) & FEEM_FEEC_mask;
    OLY_REG_WRITE( _AFE.WF_CONFIG, A_AFE_WF_CONFIG, ( OLY_REG_READ( _AFE.WF_CONFIG, A_AFE_WF_CONFIG ) & ~FEEM_FEEC_mask ) | newSettings );
}

MeasEngineStatus_t StartMeasSet_Olympus(
    MeasEngine_Olympus_t *context,
    const MeasEngineSet_Olympus_t *measSet
    )
{
    uint32_t adcControl;

    if ( ( context == NULL ) || ( measSet == NULL ) )
        return MeasEngineStatus_Error;

    // Record needed data from meas set
    context->descriptorIndex = 0;
    context->measCallback = measSet->measCallback;
    context->callbackContext = measSet->callbackContext;
    OLY_REG_WRITE( _AFE.DESC_BASE_ADDR, A_AFE_DESC_BASE_ADDR, ( uint32_t ) measSet->descriptorBaseAddr );
    OLY_REG_WRITE( _AFE.ELEC_BASE_ADDR, A_AFE_ELEC_BASE_ADDR, ( uint32_t ) measSet->electrodeBaseAddr );
    OLY_REG_WRITE( _AFE.PAT_BASE_ADDR, A_AFE_PAT_BASE_ADDR, ( uint32_t ) measSet->patternBaseAddr );
    OLY_REG_WRITE( _AFE.OS_BASE_ADDR, A_AFE_OS_BASE_ADDR, ( uint32_t ) measSet->offsetBaseAddr );
    OLY_REG_WRITE( _AFE.OS2_BASE_ADDR, A_AFE_OS2_BASE_ADDR, ( uint32_t ) measSet->offset2BaseAddr );
    OLY_REG_WRITE( _AFE.MISC_BASE_ADDR, A_AFE_MISC_BASE_ADDR, ( uint32_t ) measSet->miscBaseAddr );

    // Auto record data
    if ( measSet->autoStoreResults )
    {
        //if ( measSet->transposeResultsForDemux )
        {
            uint32_t value = (uint32_t)measSet->resultBaseAddr & A_AFE_RSLT_BASE_ADDR__ADDR_MASK;
            value |= ( ( measSet->orthoMatrixSize / 4 ) - 1 ) << A_AFE_RSLT_BASE_ADDR__MATRIX_SIZE_SHIFT;
            OLY_REG_WRITE( _AFE.RSLT_BASE_ADDR, A_AFE_RSLT_BASE_ADDR, value );
        }
        //else
        {
            uint32_t value = ( uint32_t ) measSet->resultBaseAddr & A_AFE_RSLT2_BASE_ADDR__ADDR_MASK;
            uint8_t adcCount = measSet->maxEnabledADCCount;
            if(adcCount & 0x01) ++adcCount;	// HW work-around where this count must be even.
            value |= adcCount << A_AFE_RSLT2_BASE_ADDR__LEN_SHIFT;
            OLY_REG_WRITE( _AFE.RSLT2_BASE_ADDR, A_AFE_RSLT2_BASE_ADDR, value );
        }

    }

    // Check if Frame Electrode Extension settings need to be set
    if ( measSet->electrodeFreqArray != NULL )
    {
        if ( measSet->targetEF >= measSet->electrodeFreqArrayCount )
        {
            return MeasEngineStatus_Error;
        }
        
        uint32_t WF_Config_reg = OLY_REG_READ( _AFE.WF_CONFIG, A_AFE_WF_CONFIG );

        WF_Config_reg = ( WF_Config_reg & ~( A_AFE_WF_CONFIG__FEEM_MASK | A_AFE_WF_CONFIG__FEEC_MASK ) );
        WF_Config_reg |= ( measSet->electrodeFreqArray[measSet->targetEF].u8 << A_AFE_WF_CONFIG__FEEM_SHIFT ) & ( A_AFE_WF_CONFIG__FEEM_MASK | A_AFE_WF_CONFIG__FEEC_MASK );

        OLY_REG_WRITE( _AFE.WF_CONFIG, A_AFE_WF_CONFIG, WF_Config_reg );
    }


    adcControl = OLY_REG_READ( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL );

    if ( measSet->autoStoreResults )
    {
        adcControl |= A_AFE_ADC_CONTROL__AUTO_STORE;
    }

    context->status = MeasEngineStatus_Measuring;

    OLY_REG_WRITE( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL, adcControl | A_AFE_ADC_CONTROL__AFE_CLK__INTERNAL | A_AFE_ADC_CONTROL__MEAS_STRT_STP | A_AFE_ADC_CONTROL__INT_EN | A_AFE_ADC_CONTROL__MEAS_END_INT );

    return MeasEngineStatus_Measuring;
}

MeasEngineStatus_t StopMeasSet_Olympus(
    MeasEngine_Olympus_t *context
    )
{
    uint32_t adcControl;
    MeasEngineStatus_t returnStatus;
    uint32_t intStatus = Platform_DisableInterrupts();

    adcControl = OLY_REG_READ( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL );

    if ( adcControl & (A_AFE_ADC_CONTROL__MEAS_STRT_STP | A_AFE_ADC_CONTROL__MEAS_END_INT) )
    {
        context->status = MeasEngineStatus_Stopping;

    	/* Clearing the STRT_STP bit doesn't work in all cases.
    	 * (Specifically the time between measurements while data
    	 * is being saved automatically.)
    	 * Wait until the current measurement set is done, then report
    	 * to the calling function that it is inactive.
    	 *
         */

#if AFE_OLYMPUS_VER >= 102
        // This bug was fixed in Oly1p2 ASIC
        adcControl &= ~A_AFE_ADC_CONTROL__MEAS_STRT_STP;
        OLY_REG_WRITE( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL, adcControl );
#endif

        returnStatus = MeasEngineStatus_Stopping;
    }
    else
    {
    	returnStatus = MeasEngineStatus_Inactive;
    }

    Platform_EnableInterrupts(intStatus);

    return returnStatus;
}

MeasEngineStatus_t GetMeasStatus_Olympus(
    MeasEngine_Olympus_t *context
    )
{
    if ( context == NULL )
    {
        return MeasEngineStatus_Error;
    }

    return context->status;
}



MeasEngineInterface MeasEngineInterface_Olympus = {
    .StartMeasSet = (StartMeasSet_Interface) StartMeasSet_Olympus,
    .StopMeasSet = (StopMeasSet_Interface) StopMeasSet_Olympus,
    .GetMeasStatus = (GetMeasStatus_Interface) GetMeasStatus_Olympus,
};

void MeasEngine_Olympus_SetupFilterAndWaveform( const Olympus_WFandDecimationData_t *regFileData )
{
	MeasEngine_Olympus_SetupFilterAndWaveformConfig(regFileData);
	MeasEngine_Olympus_SetupFilterAndWaveformData(regFileData);
}

void MeasEngine_Olympus_SetupFilterAndWaveformConfig( const Olympus_WFandDecimationData_t *regFileData )
{
    OLY_REG_WRITE( _AFE.DEC_FILT_CFG, A_AFE_DEC_FILT_CFG, regFileData->Register_DEC_FILT_CFG );
    OLY_REG_WRITE( _AFE.FILT_ACC_START, A_AFE_FILT_ACC_START, regFileData->Register_FILT_ACC_START );

    OLY_REG_WRITE( _AFE.ADC_MEAS_CONFIG, A_AFE_ADC_MEAS_CONFIG, regFileData->Register_ADC_MEAS_CONFIG );
    OLY_REG_WRITE( _AFE.WF_CONFIG, A_AFE_WF_CONFIG, regFileData->Register_WF_Config );

    OLY_REG_WRITE( _AFE.WF_START, A_AFE_WF_START, regFileData->Register_WF_Start );
}

void MeasEngine_Olympus_SetupFilterAndWaveformData( const Olympus_WFandDecimationData_t *regFileData )
{
	size_t i;
	uint32_t clockSettings = OLY_REG_READ( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL );

	// Clock must be set to IPS clock when writing to Register file
	OLY_REG_WRITE( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL, ( clockSettings & ~A_AFE_ADC_CONTROL__AFE_CLK__MASK ) | A_AFE_ADC_CONTROL__AFE_CLK__IPS );

	// Put filter and waveform data into register file
	OLY_REG_WRITE( _AFE.RF_ADDR, A_AFE_RF_WADDR, A_AFE_RF__FILTER_START_ADDR );
	for ( i = 0; i < regFileData->filterAndWaveformElements; ++i )
	{
		OLY_REG_WRITE( _AFE.RF_DATA_BASE, A_AFE_RF_WDATA, regFileData->filterAndWaveformData[i] );
	}

	// Restore clock settings
	OLY_REG_WRITE( _AFE.ADC_CONTROL, A_AFE_ADC_CONTROL, clockSettings );
}

void MeasEngine_Olympus_SetupLFSR( const Olympus_LFSRData_t *lfsrData )
{
    OLY_REG_WRITE( _AFE.LFSR_SEED, A_AFE_LFSR_SEED, lfsrData->Seed );
    OLY_REG_WRITE( _AFE.LFSR_MASK, A_AFE_LFSR_MASK, lfsrData->Mask & 0x1FF );
}

