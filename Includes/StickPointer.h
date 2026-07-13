/*--------------------------------------------------------------------------*\

    Filename       : StickPointer.h
    Description    : conatins core stick pointer code from U1 source
  ------------------
    Date           : 2020-04-10
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __STICKPOINTER_H__
/** @cond GUARD_MACRO */
#define __STICKPOINTER_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>

#include "FWMisc.h"

//-------------------------------------------------------------------------------------------------
// U1 stick pointer related defines
// -------------------------------------------------------------------------------------------------
#define cSWL_OUT				(cBIT0) 				// PS2 bit position at the time of output

#define	cADC_Range_Low_Limit	(1000)				    // Range that can be used in ADC(1000 or less is not used, a signal more than 1000 is required)
#define	cADC_Range_High_Limit	(3500)					// Range that can be used in ADC(3500 or more can not be used)

//-------------------------------------------------------------------------------------------------
// U1 stick pointer related enumerations
// -------------------------------------------------------------------------------------------------

enum eSP_Cursor_Curve_Type
{
    Standard1,											// 0
    Standard2,											// 1
    Lenovo_Custom										// 2
};

enum eSP_Z_Function
{
    XY_Only,											// 0
    XYZ_Support											// 1
};

enum eSP_Sensor_Type
{
    SP_KGEB,											// 0
    //SP_KGEC,											// 1
    //SP_KGED,											// 2
    //SP_KGEE,											// 3
    //SP_reserve1,										// 4
    //SP_reserve2,										// 5
    //SP_reserve3,										// 6
    //SP_reserve4											// 7
};
//
enum eSP_Cap_Type
{
    //	Cap_Standard,										// 0
    Cap_Dell,											// 1
//	Cap_Lenovo,											// 2
//	Cap_reserve											// 3
};


//enum ePacketFormat_I2C
//{
//		I2C_HID_Report_format,							// 0 I2C product state
//		I2C_Debug_ADC_Change_Value,						// 1 Debug Mode 1(ADC conversion value of 8-bit data output)
//		I2C_Debug_ADC_Absolute_Value,					// 2 Debug Mode 2(ADC absolute value of 16-bit data output)
//		I2C_Debug_Idle_Value,							// 3 Debug Mode 3(IDLE scan data)
//		I2C_Debug_Noise_Value,							// 4 Debug Mode 4(Amount of noise data)
//		I2C_Debug_SP_Absolute_Value,					// 5 Debug mode 5 (SP_ADC absolute value 16-bit data output)
//		I2C_Debug_SP_Power_ON_Value,					// 6 Debug mode 6 (SUM data output at SP_Power_ON)
//		I2C_Debug_SP_Value_onPC,						// 7 Debug mode 7 (SP_ADC 16 bit data output on PCj
//		I2C_Debug_SP_RawValue_onPC					    // 8 Debug mode 8 (SP_ADC_Raw)	
//};

enum eFIR_Strength
{
    No_Filter,
    Filter1_2,
    Filter1_4,
    Filter1_8
};


void Update_ADC_SP_RAW(void);
void Update_SP_ADC(void);

//-----------------------------------------------------
// from sp_data_processing.h
// -----------------------------------------------------

/*===============================================================================*
      Proto Type Definition
 *===============================================================================*/
void SP_Data_Processing_Job(void);
void SP_ABS_Data_Processing(void);
void SP_Calc_Vector_data(void);
void SP_Calc_Relative_data(void);
void SP_Tap_Detection(void);
void SP_Tap_All_Init(void);
void SP_Tap_Parameter_Init(void);
void SP_Press_Detection(void);
void SP_Press_Check_Sub(void);
void SP_ZSW_Make(void);
void SP_ZSW_Make_Press_Check(void);
void SP_Update_ADC(void);
void SP_Save_ADC(void);
void SP_Set_REF(void);
void SP_Acceleration_Filter(void);
void SP_Cursor_Brake_Filter(void);
void SP_Straight_Line_Assistance_Filter(void);
void SP_Tap_Sensibility_Set(unsigned char);
//uint8_t SP_ADC_ratio(void);
uint32_t SP_Acceleration(uint32_t h);
void SP_INIT_PARAMETER(void);
void SP_SUM_INIT(void);
void SP_REF_INIT(void);
void SP_Abs_Jitter_Filter(int16_t *org, int16_t *sp_abs);

//===============================================================================
//      Externs
//===============================================================================
//void CLR_F(uint32_t CLR_bit);
//void SET_F(uint32_t SET_bit);
void SP_CLR_F(uint32_t CLR_bit);
void SP_SET_F(uint32_t SET_bit);
uint16_t Abs(int16_t x);
int32_t VectorXY(int32_t x, int32_t y);

uint16_t Calibration_Offset(void);

void U32_FIFO_AVG32(uint32_t data, uint16_t *dst1, uint32_t *dst2);

/*===============================================================================*
      Constant Table Definition
 *===============================================================================*/

/** Stick pointer accelleration */
struct SP_ACCELPARAM
{
    uint32_t Vector_In;													/**< Vector in */
    uint32_t Accel_Out;													/**< Acceleration out */
};

extern const struct SP_ACCELPARAM	sp_curve[];

/** Touchpad accelleration */
struct TP_ACCELPARAM
{
    uint32_t Vector_In;													/**< Vector in */
    uint32_t Accel_Out;													/**< Acceleration out */
};

extern const struct TP_ACCELPARAM	tp_curve[];

#endif // __STICKPOINTER_H__

#ifdef __cplusplus
}
#endif