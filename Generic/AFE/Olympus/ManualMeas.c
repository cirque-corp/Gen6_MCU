#include <string.h>
#include "ManualMeas.h"
#include <stdbool.h>
#include "PlatformFunctions.h"

static const Config_ManualMeas_RO_t * ConfigRO;
MeasEngineSet_Olympus_t measSet;
//Config_ManualMeas_NonPersist_t* nonPersist;

#if REAL_HW == 1
#include "MeasEngine_Olympus.h"
#define START_MEAS(context, measSet) StartMeasSet_Olympus(context, measSet)
#define GET_MEAS_STATUS(context) GetMeasStatus_Olympus(context)
#else
#include "VirtualMeasEngine.h"
#define START_MEAS(context, measSet) VirtualMeasEngineFunc.StartMeasSet(context, measSet)
#define GET_MEAS_STATUS(context) VirtualMeasEngineFunc.GetMeasStatus(context)
#endif

static bool ManualMeas_CheckMeasSet();

static const MeasEngineDescriptor_Olympus_t Pattern = {
    .P_IDX = 0,
    .DR = 1,
    .R2 = 1,
    .E_IDX = 0,
    .P = 0,
    .OS_IDX = 0,
    .Freq_Sync = 0,
    .XH = 0,
    .M_IDX = 0,
    .RE = 0,
    .R_IDX = 0,
    .STOP = 1,
    .LAST = 1,
};

bool ManualMeas_Init(const Config_ManualMeas_RO_t * configRO)
{


    if(configRO)
    {
        ConfigRO = configRO;

        Config_ManualMeas_NonPersist_t* nonPersist = (Config_ManualMeas_NonPersist_t*) ConfigRO->configDataHeader.nonPersistData;

        memset(nonPersist, 0, sizeof(Config_ManualMeas_NonPersist_t));

        ManualMeas_InitMeasSet();

        return true;
    }

    return false;
}
void ManualMeas_InitMeasSet()
{

    Config_ManualMeas_NonPersist_t* nonPersist = (Config_ManualMeas_NonPersist_t*) ConfigRO->configDataHeader.nonPersistData;

    measSet.descriptorBaseAddr = &Pattern;
    measSet.patternBaseAddr = &nonPersist->Pattern;
    measSet.electrodeBaseAddr = &nonPersist->Electrode;
    measSet.offsetBaseAddr = &nonPersist->Offset;
    measSet.offset2BaseAddr = &nonPersist->Offset2;
    measSet.miscBaseAddr = &nonPersist->Misc;
    measSet.autoStoreResults =  true;
    measSet.transposeResultsForDemux = false;
    measSet.maxEnabledADCCount = 16;
    measSet.orthoMatrixSize = 4;
    measSet.resultBaseAddr = &nonPersist->Results.result[0];
    measSet.measCallback = NULL;
    measSet.electrodeFreqArray = NULL;

}
void ManualMeas_ResetMeasSet()
{
    memset(&measSet, 0, sizeof(measSet));
}
MeasEngineStatus_t ManualMeas_StartMeas(MeasEngine_Olympus_t *measEngine)
{
    Config_ManualMeas_NonPersist_t* nonPersist = (Config_ManualMeas_NonPersist_t*)ConfigRO->configDataHeader.nonPersistData;

    MeasEngineStatus_t status = MeasEngineStatus_Error;

    bool isMeasRequested = ManualMeas_IsMeasRequested();
    bool isMeasSetOk = ManualMeas_CheckMeasSet();

    if(isMeasRequested && isMeasSetOk)
    {
        status = MeasEngineStatus_Measuring;
        
        uint32_t intStatus = Platform_DisableInterrupts();
        nonPersist->command = manual_meas_in_progress;
        Platform_EnableInterrupts(intStatus);


        START_MEAS(measEngine, &measSet);
    }

    return status;
}

uint8_t ManualMeas_Process(MeasEngine_Olympus_t *measEngine)
{
    uint8_t retVal = 0;

    if(ManualMeas_IsMeasRequested() == true)
    {
        ManualMeas_StartMeas(measEngine);
    }
    else
    {
        ManualMeas_FinishTransaction(measEngine);
    }

    return retVal;
}

bool ManualMeas_IsMeasRequested()
{
    Config_ManualMeas_NonPersist_t* nonPersist = (Config_ManualMeas_NonPersist_t*) ConfigRO->configDataHeader.nonPersistData;

    return (nonPersist->command == manual_meas_cmd_start_meas) ? true : false;
}

bool ManualMeas_IsMeasurementComplete(MeasEngine_Olympus_t *measEngine)
{
    MeasEngineStatus_t status = GET_MEAS_STATUS(measEngine);

    return (status == MeasEngineStatus_Inactive) ? true : false;
}

void ManualMeas_FinishTransaction(MeasEngine_Olympus_t *measEngine)
{
    Config_ManualMeas_NonPersist_t* nonPersist = (Config_ManualMeas_NonPersist_t*)ConfigRO->configDataHeader.nonPersistData;
    bool isDone = ManualMeas_IsMeasurementComplete(measEngine);

    if ((isDone == true) && (nonPersist->command == manual_meas_in_progress))
    {
        uint32_t intStatus = Platform_DisableInterrupts();
        nonPersist->command = manual_meas_results_ready;
        Platform_EnableInterrupts(intStatus);
    }
}
bool ManualMeas_CheckMeasSet()
{
    bool ret = false;
    Config_ManualMeas_NonPersist_t* nonPersist = (Config_ManualMeas_NonPersist_t*) ConfigRO->configDataHeader.nonPersistData;

    if(    measSet.descriptorBaseAddr == &Pattern
        && measSet.patternBaseAddr == &nonPersist->Pattern
        && measSet.electrodeBaseAddr == &nonPersist->Electrode
        && measSet.offsetBaseAddr == &nonPersist->Offset
        && measSet.offset2BaseAddr == &nonPersist->Offset2
        && measSet.miscBaseAddr == &nonPersist->Misc
        && measSet.autoStoreResults ==  true
        && measSet.transposeResultsForDemux == false
        && measSet.maxEnabledADCCount == 16
        && measSet.orthoMatrixSize == 4
        && measSet.resultBaseAddr == &nonPersist->Results.result[0])
    {
        ret = true;
    }

    return ret;
}
