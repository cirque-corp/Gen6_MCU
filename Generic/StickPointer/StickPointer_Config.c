/*--------------------------------------------------------------------------*\



\*--------------------------------------------------------------------------*/

#include "config.h"						// Project Config
#include "StickPointer_GlobalRamMap.h"					// Global variables
#include "StickPointer.h"
#include "StickPointer_Config.h"

const struct SP_ACCELPARAM	sp_curve[] = {									// in, out
            {     0,     0 },			//
            {   772,     0 },			// ŒÅ’è’l‚Ì�ê�‡‚É‚Í�A“¯‚¶�o—Í’l‚ð�Ý’è
            {   773,    90 },
            {  1175,    90 },			// ŒÅ’è’l‚Ì�ê�‡‚É‚Í�A“¯‚¶�o—Í’l‚ð�Ý’è
            {  1176,   305 },
            {  1780,   305 },			// ŒÅ’è’l‚Ì�ê�‡‚É‚Í�A“¯‚¶�o—Í’l‚ð�Ý’è
            {  1781,   351 },
            {  2285,   969 },
            {  2789,  2000 },
            {  3628,  2000 },			// ŒÅ’è’l‚Ì�ê�‡‚É‚Í�A“¯‚¶�o—Í’l‚ð�Ý’è
            {  3629,  2072 },
            {  5208,  6026 },
            {  8198, 15990 },
            { 10214, 26093 },
            { 16799, 69996 },
};

const struct TP_ACCELPARAM	tp_curve[] = {									// in, out
            {     0,     0 },			//
            {   399,     0 },			// ŒÅ’è’l‚Ì�ê�‡‚É‚Í�A“¯‚¶�o—Í’l‚ð�Ý’è
            {   400,   125 },
            {   899,   125 },			// ŒÅ’è’l‚Ì�ê�‡‚É‚Í�A“¯‚¶�o—Í’l‚ð�Ý’è
            {   900,   600 },
            {  1000,   750 },
            {  1299,   750 },			// ŒÅ’è’l‚Ì�ê�‡‚É‚Í�A“¯‚¶�o—Í’l‚ð�Ý’è
            {  1300,   762 },
            {  1500,  1538 },
            {  1900,  2250 },
            {  2800,  4737 },
            { 12700, 44250 },
            { 18100, 44250 },
};

#if (STICKPOINTERDLL_BUILD == 1)

const unsigned char DevCfg[] =
{   					
    cSP_MaxNumScanPerFrame,         
	cImage_Filter,					
    cSP_Configration,				
	cSP_Noise_Th,					
	cSP_Noise_delta_Th,				
	cSP_Cusor_Curve_Type,			
	cSP_Cusor_ACL,					
	cSP_Filter_Ctrl,				
	cSP_Calib_Ctrl,					
	cSP_Output_TH_Normal,			
	cSP_Output_TH_Overload,			
	cSP_Move_TH_XY,					
	cSP_Move_TH_Z,					
	cSP_Stability_Count,			
	cSP_Braking_TH,					
	cSP_Cursor_STOP_TH,				
	cSP_Naderu_Move_TH_XY,			
	cSP_Tap_Ctrl,					
	cSP_Output_TH_Z,				
	cSP_TAP_P_Low,					
	cSP_TAPDLT_P_Low,				
    cSP_TAPOKTM_Low,				
    cSP_W_ACTTM_Low,				
    cSP_TAPTM_P_Low,				
    cSP_TAP_P_Normal,				
	cSP_TAPDLT_P_Normal,			
	cSP_TAPOKTM_Normal,				
	cSP_W_ACTTM_Normal,				
	cSP_TAPTM_P_Normal,				
	cSP_TAP_P_High,					
	cSP_TAPDLT_P_High,				
	cSP_TAPOKTM_High,				
	cSP_W_ACTTM_High,				
	cSP_TAPTM_P_High,				
	cSP_Press_Ctrl,					
	cSP_Press_Wait,					
	cSP_OverLoad_Vector,			
	cSP_Z_ONDT,						
	cSP_Jitter_Window,				
	cSP_Zch_Output_Err_TH,			
	cSP_BkGnd_Calib_Time,			
	cSP_Output_TH_Noisy,			
    cSP_X_Abs_Scaler,
    cSP_Y_Abs_Scaler,
    cSP_Z_Abs_Scaler,
	cSP_RawAbs_Send_Threshold,
	cSP_ZIdle_Value,
};

void StickPointerConfig_InitDefault()
{
	pLocalSPConfig->Device_Ctrl_Flag = cSP_Device_Ctrl_Flag;

    // do the 'Flash to RAM Copy' init
    uint8_t* pSrc = (uint8_t*)&DevCfg[0];
    uint8_t* pDest = &pLocalSPConfig->SP_NumScanPerFrame;

    for (uint32_t i = 0; pDest <= &pLocalSPConfig->SP_ZIdle_Value; ++i)
    {
        *pDest = *pSrc;
        pSrc++;
        pDest++;
    }
}

#endif // (STICKPOINTERDLL_BUILD == 1)

