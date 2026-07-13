/*--------------------------------------------------------------------------*\



\*--------------------------------------------------------------------------*/

//#ifdef __cplusplus
//extern "C" {
//#endif

#ifndef __STICKPOINTERCONFIG_H__
/** @cond GUARD_MACRO */
#define __STICKPOINTERCONFIG_H__ /**< Guard macro */
/** @endcond */

// stickpointer measurement set
//#define TEST1_LOW_GAIN
//#define TEST2_HIGH_GAIN
#define TEST3_LOW_GAIN_NO_OFFSET

#define TARGET_BRECKENRIDGE (1)

#define cImage_Filter		 		(0x2F)					// FaceSheet Sensor -> 0x7F,  LNS Sensor = 0x2F

#define cSP_Noise_Continue_Time	(300)		//	SP noise filter time set 3 seconds = 300 * 10 ms   

#define SP_TO_WHEEL_COUNTS (50)

// --- StickPointer Configuration ------------------------------
#define cSP_Device_Ctrl_Flag		(cI2C_SP_As_Mouse_Enable_f)
#define cSP_MaxNumScanPerFrame  	(4)	                    // max SP number of meas scans per stick frame
#define cSP_Configration			(cReverse_SP_X | (XYZ_Support << 1) | (SP_KGEB << 2) | (Cap_Dell << 5))
#define cReverse_SP_X				(cTrue)				// cFalse(0) = Don't invert X-axis coordinates  cTrue(1) =Invert X-axis coordinates
#define cSP_Num_Button				(0x33)					// Physical keys, logical keys make 3 keys
#define cSP_HW_Gain					(0x03)					// 
#define cSP_SW_Gain_X				(0x6A)					// Set to ADC output value adjustment RUBY equivalent 106d= 128*168/202(+/-202(@500g) -> adjust to +/-168(@500g))
#define cSP_SW_Gain_Y				(0x6A)					// Set to ADC output value adjustment RUBY equivalent 106d= 128*168/202(+/-202(@500g) -> adjust to +/-168(@500g))
#define cSP_SW_Gain_Z				(0x80)					// 
#define cSP_Noise_Th				(30)					// SP noise abnormal data removal threshold
#define cSP_Noise_delta_Th			(255)					// SP noise judgment variable threshold (cumulative value of the difference of the four data)<--Maximum value required for review (provisional)
#define cSP_Cusor_Curve_Type		(Standard1)				// 
#define cSP_Cusor_ACL				(100)					// 100d = x1.0
#define cSP_Filter_Ctrl				(0x01)					// 
#define cSP_Calib_Ctrl				(0x01)					// 
#define cSP_Output_TH_Normal		(21)//(7)				// SP data output existence judgment threshold	23gf
#define cSP_Output_TH_Overload		(20)					// SP data output existence criteria 60gf (when excessive load)
#define cSP_Output_TH_Noisy			(60)					// SP data output presence / absence determination threshold 180 gf (Big & Middle noise)
#define cSP_Move_TH_XY				(4)						// SP operation presence / absence XY determination threshold value
#define cSP_Move_TH_Z				(4)						// SP operation presence / absence (Zch) determination threshold
#define cSP_Naderu_Move_TH_XY		(15)					// SP stroking operation presence XY decision threshold
#define cSP_Zch_Output_Err_TH		(3) 					// SP_Zch abnormal output decision threshold
#define cSP_Stability_Count			(255) 					// SP operation presence or absence measurement counter value 5100ms = 255 * 2 * 10ms
#define cSP_Braking_TH 				(12)					// SP braking processing effective threshold about 35gf
#define cSP_Cursor_STOP_TH			(12)					// SP cursor stop processing effective threshold about 35gf
#define cSP_Tap_Ctrl				(4)						// Tap control (cBIT0) tap permission flag 0=Disable
#define cSP_Output_TH_Z				(50)//(10) 				// SP_Z data output (for RAW mode) decision threshold about 60gf Z=9.25mV:90cnt(@500g) => 10cnt(@60g)
#define cSP_TAPOFDT2				(0)						// about +/-12gf : Tap judgment data offset value (X^2 + Y^2)					 unused
#define cSP_TAP_P_Normal			(6)						// about +/-?gf  : g_tap_p    Tap Enable decision peak data reference value
#define cSP_TAPDLT_P_Normal			(0)						// about +/-?gf  : g_tapdlt_p Tap effective judgment variation peak data reference value	 unused
#define cSP_TAPOKTM_Normal			(21)					// about 210ms  : g_tapoktm  Tap judgment effective time
#define cSP_TAPTM_P_Normal			(8)						// about  80ms  : Time to peak value for the tap valid judgment
#define cSP_W_ACTTM_Normal			(18)					// about 180ms  : g_w_acttm  Double action latency

#define cSP_TAP_P_High				(3) 					// about +/-?gf    : Tap Enable decision peak data reference value		(High sensitivity setting) Interim
#define cSP_TAPDLT_P_High			(0)						// about +/-?gf    : Tap effective judgment variation peak data reference value(High sensitivity setting) unused
#define cSP_TAPOKTM_High			(21)					// about 210ms    : Tap judgment effective time				(High sensitivity setting)
#define cSP_TAPTM_P_High			(8) 					// about  80ms    : Time to peak value for the tap valid judgment(High sensitivity setting)
#define cSP_W_ACTTM_High			(18)					// about 180ms    : Double action latency				(High sensitivity setting)

#define cSP_TAP_P_Low				(15) 					// about +/-?gf    : Tap Enable decision peak data reference value		(Low sensitivity setting) Interim
#define cSP_TAPDLT_P_Low			(0)						// about +/-?gf    : Tap effective judgment variation peak data reference value(Low sensitivity setting) unused
#define cSP_TAPOKTM_Low				(23)					// about 230ms    : Tap judgment effective time				(Low sensitivity setting)
#define cSP_TAPTM_P_Low				(8) 					// about  80ms    : Time to peak value for the tap valid judgment(Low sensitivity setting)
#define cSP_W_ACTTM_Low				(20)					// about 200ms    : Double action latency				(Low sensitivity setting)

#define cSP_Press_Ctrl				(0)						// Press control
#define cSP_Press_Wait				(4)						// No operation stabilization time initial value (4x10mSec=40mSec)
#define cSP_OverLoad_Vector			(112)					// Vector value at the time of excessive load(300gf)
#define cSP_Z_ONDT					(20)//(45)				// Z-SW ON amount of change threshold(default value:about 250gf) Z=9.25mV:90cnt(@500g) => 45cnt(@250g)
#define cDual_Output_Mode			(0x02)					// GP / SP operating mode at the time of simultaneous operation 0 = alternating (tug of war) Operation, 1 = GP priority, 2 = SP priority, 3 = previous operation priority, 4 = post-operation priority
#define cDual_Priority_Time			(16)					// Dual priority device effective time Def
#define	cSP_Jitter_Window			(2)						// Jitter window set value of ABS data
#define	cSP_BkGnd_Calib_Time		(64)					// Background calibration implementation interval time			10ms x 64 = 640ms

//<<<<<    SP Sensor Setting   >>>>>
#define cSP_X						(0)			//
#define cSP_Y						(1)			//
#define cSP_Z						(2)			//

#define	cSP_Zch_output_Err_Time		(32)		// ZchˆÙío—ÍƒGƒ‰[‚Æ”»’f‚·‚é˜A‘±ŒŸo‰ñ” 		10ms x 32 = 320ms
#define	cSP_MissCalib_recovery_Time	(32)		// SPŒë•â³Žž‚ÌˆÙío—ÍˆÀ’èŒo‰ßŽžŠÔ 			10ms x 32 = 320ms

#define cSP_WAITTM_PS2				(4)			// –ñ 50ms  : ‘€ìI—¹ˆÀ’è‘Ò‚¿ŽžŠÔ
#define cSP_WAITTM_I2C				(5)			// –ñ 50ms  : ‘€ìI—¹ˆÀ’è‘Ò‚¿ŽžŠÔ
#define cSP_TAPWAITTM_PS2			(5)			// –ñ 60ms  : À¯ÌßŠ®—¹ˆÀ’è‘Ò‚¿ŽžŠÔ
#define cSP_TAPWAITTM_I2C			(6)			// –ñ 60ms  : À¯ÌßŠ®—¹ˆÀ’è‘Ò‚¿ŽžŠÔ
#define cSP_DRAGOFF_PS2				(12)		// –ñ150ms  : ÄÞ×¯¸Þ“®ì‰ðœ‘Ò‚¿ŽžŠÔ
#define cSP_DRAGOFF_I2C				(15)		// –ñ150ms  : ÄÞ×¯¸Þ“®ì‰ðœ‘Ò‚¿ŽžŠÔ

#define cSP_Tap_Sense_Low			(0x00)		//
#define cSP_Tap_Sense_Middle		(0x01)		//
#define cSP_Tap_Sense_High			(0x02)		//

#define cSP_tap_p					(0)			//
#define cSP_tapdlt_p				(1)			//
#define cSP_tapoktm					(2)			//
#define cSP_w_acttm					(3)			//
#define cSP_taptm_p					(4)			//

#define cSP_X_Abs_Scaler            (50)
#define cSP_Y_Abs_Scaler            (50)
#define cSP_Z_Abs_Scaler            (50)

#define cSP_RawAbs_Send_Threshold	(10)

#define cSP_ZIdle_Value				(30)

#if (STICKPOINTERDLL_BUILD == 1)
    void StickPointerConfig_InitDefault();
#endif

#endif // __STICKPOINTERCONFIG_H__

//#ifdef __cplusplus
//}
//#endif
