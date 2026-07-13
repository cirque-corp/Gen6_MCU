#include "DotProductEngine.h"
#if AFE_OLYMPUS_VER >= 102
#include "../Environment/Oly_1p2/Platform/Includes/olympus_1p2.h"
#else
    #error Olympus 1p0 has been deprecated
#endif
#include "PowerManager.h"
#include <stddef.h>

#define MAX_SENSE_COUNT_IN_ONE_PASS (A_DP_RSLT_BASE_ADDR__NUM_ADC_MASK >> A_DP_RSLT_BASE_ADDR__NUM_ADC_SHIFT)

typedef struct DotProductInfo {
    DotProductConfig_t  config;
    int16_t             *destination;
    int16_t             *source;
    int16_t             *comp;
    uint8_t             senseLines_completed;
    uint8_t             senseLines_lastRun;
} DotProductInfo;

static DotProductInfo Info;


static void SetupAndRun(DotProductInfo *info)
{
    uint8_t senseLines_remaining = info->config.NumberOfSenses - info->senseLines_completed;

    if (senseLines_remaining > MAX_SENSE_COUNT_IN_ONE_PASS) {
        info->senseLines_lastRun = MAX_SENSE_COUNT_IN_ONE_PASS;
    }
    else
    {
        info->senseLines_lastRun = senseLines_remaining;
    }
    OLY_REG_WRITE(_DotProduct.COMP_BASE_ADDR, A_DP_COMP_BASE_ADDR, (uint32_t)info->comp);
    OLY_REG_WRITE(_DotProduct.OMTRX_BASE_ADDR, A_DP_OMTRX_BASE_ADDR, (uint32_t)info->config.OrthogonalMatrix);
    OLY_REG_WRITE(_DotProduct.RSLT_BASE_ADDR, A_DP_RSLT_BASE_ADDR, (uint32_t)(A_DP_RSLT_BASE_ADDR__RSLT_ADDR_MASK & (uint32_t)info->source) | (info->senseLines_lastRun << A_DP_RSLT_BASE_ADDR__NUM_ADC_SHIFT));
    OLY_REG_WRITE(_DotProduct.DMUX_BASE_ADDR, A_DP_DMUX_BASE_ADDR, (uint32_t)info->destination);

    uint32_t configReg =
        ((((info->config.OrthogonalMatrixSize / 4) - 1) << A_DP_CONFIG__O_MATRIX_SIZE_SHIFT) & A_DP_CONFIG__O_MATRIX_SIZE_MASK) |
        (uint32_t)((info->config.ResultShiftAmount << A_DP_CONFIG__COMP_SHIFT_UP_SHIFT) & A_DP_CONFIG__COMP_SHIFT_UP_MASK) |
        (uint32_t)((info->config.ResultShiftAmount << A_DP_CONFIG__DMUX_SHIFT_DOWN_SHIFT) & A_DP_CONFIG__DMUX_SHIFT_DOWN_MASK);

    if (info->comp != NULL)
    {
        configReg |= A_DP_CONFIG__USE_COMP;
    }
    OLY_REG_WRITE(_DotProduct.CONFIG, A_DP_CONFIG, A_DP_CONFIG__START | A_DP_CONFIG__DOT_PROD_EN | A_DP_CONFIG__INT_EN | configReg);
}

static void AdvancePointers(DotProductInfo *info)
{
    size_t imageAdvanceAmount = info->senseLines_lastRun * info->config.OrthogonalMatrixSize;

    info->destination += imageAdvanceAmount;
    info->source += imageAdvanceAmount;
    if (info->comp != NULL)
    {
        info->comp += imageAdvanceAmount;
    }

    info->senseLines_completed += info->senseLines_lastRun;
}

void DotProductEngine_InterruptHandler( void )
{
    uint32_t regConfig = OLY_REG_READ( _DotProduct.CONFIG, A_DP_CONFIG );
    OLY_REG_WRITE( _DotProduct.CONFIG, A_DP_CONFIG, regConfig | A_DP_CONFIG__INT_STAT );

    if ((Info.senseLines_completed + Info.senseLines_lastRun) < Info.config.NumberOfSenses)
    {
        AdvancePointers(&Info);
        SetupAndRun(&Info);
    }
    else
    {
        OLY_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) | A_SYS_CLKS_DISABLE__DOT_PROD);
        PowerManager_CantSuspend();
    }
}

bool DotProductEngine_Start( const DotProductConfig_t * config, int16_t * DestinationBuffer, int16_t * MuxedResultsBuffer, int16_t * Comp )
{
	OLY_REG_WRITE( _SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ( _SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & ~A_SYS_CLKS_DISABLE__DOT_PROD);

    // Init the runtime info
    Info.config = *config;
    Info.destination = DestinationBuffer;
    Info.source = MuxedResultsBuffer;
    Info.comp = Comp;
    Info.senseLines_completed = 0;
    Info.senseLines_lastRun = 0;

    SetupAndRun(&Info);

    return true;
}

bool DotProductEngine_Done( void )
{
    bool areClocksDisabled = OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & A_SYS_CLKS_DISABLE__DOT_PROD;

    if (areClocksDisabled)
    {
        OLY_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & ~A_SYS_CLKS_DISABLE__DOT_PROD);
    }

	bool isDone = ( OLY_REG_READ( _DotProduct.CONFIG, A_DP_CONFIG ) & A_DP_CONFIG__START ) != 0 ? false : true;

    if (areClocksDisabled)
    {
        OLY_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) | A_SYS_CLKS_DISABLE__DOT_PROD);
    }

	return isDone;
}

void DotProductEngine_GetMinMax( int16_t *preMin, int16_t *preMax, int16_t *postMin, int16_t *postMax )
{
    bool areClocksDisabled = OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & A_SYS_CLKS_DISABLE__DOT_PROD;

    if (areClocksDisabled)
    {
        OLY_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & ~A_SYS_CLKS_DISABLE__DOT_PROD);
    }

    *preMin = ( int16_t ) ( OLY_REG_READ( _DotProduct.MIN_PRE_DMUX, A_DP_MIN_PRE_DMUX ) );
    *preMax = ( int16_t ) ( OLY_REG_READ( _DotProduct.MAX_PRE_DMUX, A_DP_MAX_PRE_DMUX ) );
    *postMin = ( int16_t ) ( OLY_REG_READ( _DotProduct.MIN_POST_DMUX, A_DP_MIN_POST_DMUX ) );
    *postMax = ( int16_t ) ( OLY_REG_READ( _DotProduct.MAX_POST_DMUX, A_DP_MAX_POST_DMUX ) );

    if (areClocksDisabled)
    {
        OLY_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) | A_SYS_CLKS_DISABLE__DOT_PROD);
    }
}

int16_t DotProductEngine_GetMin( void )
{
    bool areClocksDisabled = OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & A_SYS_CLKS_DISABLE__DOT_PROD;

    if (areClocksDisabled)
    {
        OLY_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & ~A_SYS_CLKS_DISABLE__DOT_PROD);
    }

    int16_t post, pre;
    pre = ( int16_t ) ( OLY_REG_READ( _DotProduct.MIN_PRE_DMUX, A_DP_MIN_PRE_DMUX ) );
    post = ( int16_t ) ( OLY_REG_READ( _DotProduct.MIN_POST_DMUX, A_DP_MIN_POST_DMUX ) );

    if (areClocksDisabled)
    {
        OLY_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) | A_SYS_CLKS_DISABLE__DOT_PROD);
    }

    return ( pre < post ) ? pre : post;
}

int16_t DotProductEngine_GetMax( void )
{
    bool areClocksDisabled = OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & A_SYS_CLKS_DISABLE__DOT_PROD;

    if (areClocksDisabled)
    {
        OLY_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) & ~A_SYS_CLKS_DISABLE__DOT_PROD);
    }

    int16_t post, pre;
    pre = ( int16_t ) ( OLY_REG_READ( _DotProduct.MAX_PRE_DMUX, A_DP_MAX_PRE_DMUX ) );
    post = ( int16_t ) ( OLY_REG_READ( _DotProduct.MAX_POST_DMUX, A_DP_MAX_POST_DMUX ) );

    if (areClocksDisabled)
    {
        OLY_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE, OLY_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE) | A_SYS_CLKS_DISABLE__DOT_PROD);
    }

    return ( pre > post ) ? pre : post;
}
