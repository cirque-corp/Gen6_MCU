/*--------------------------------------------------------------------------*\

  Copyright (C) 2015 ALPS ELECTRIC CO., LTD. <www.alps.com>. All rights reserved.

  This Software is copyrighted and owned by ALPS ELECTRIC CO., LTD. and is being
  licensed, not sold.  Licensee acknowledges that the Software contains
  copyrighted and proprietary material and Licensee may not decompile,
  reverse engineer or otherwise reduce the object code form of the
  Software.  Licensee may not modify, sell, rent, lease, loan, distribute,
  or create derivative works based upon the Software in whole or in part.
  Licensee may not remove any copyright or other proprietary notices from
  the Software.  Licensee may not copy or reproduce the Software.  ALPS ELECTRIC
  CO., LTD. does not grant any express or implied right to Licensee
  under any patents, copyrights, trademarks, trade secret or any other
  intellectual property or proprietary right.

  ALPS ELECTRIC CO., LTD. MAKES NO WARRANTIES, EXPRESSED OR IMPLIED, AS TO
  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, OR THE USEFULNESS OR
  CORRECTNESS OF THIS CODE.

                        ----- CONFIDENTIAL -----

\*--------------------------------------------------------------------------*/
#include "FlareFingerFinder/Plugin_FlareFingerFinderPrivate.h"

/*===============================================================================*
      Proto Type Definition
 *===============================================================================*/
void Make_Idle_Data(Plugin_FlareFingerFinder_Ctx_t *ctx);
void Pad_Data_Processing_Job(Plugin_FlareFingerFinder_Ctx_t *ctx);
void Finger_Data_Processing(Plugin_FlareFingerFinder_Ctx_t *ctx);
int16_t Calc_QUD_Position(Plugin_FlareFingerFinder_Ctx_t *ctx, int32_t *Data);
int32_t Gamma_Correction(int32_t h);
void Cursor_Jitter_Check(Plugin_FlareFingerFinder_Ctx_t *ctx);
void Cursor_Jitter_Update(Plugin_FlareFingerFinder_Ctx_t *ctx, Pointer_Data *dir);
void Abs_Jitter_Filter(Plugin_FlareFingerFinder_Ctx_t *ctx, Pointer_Data *dir, uint32_t finger_index);
void Abs_Adaptive_Filter(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t finger_index);
void Abs_Adaptive_Calc(int32_t a, int32_t d, Pointer_Data *dir, uint32_t finger_index);
void Acceleration_Filter(Plugin_FlareFingerFinder_Ctx_t *ctx);
void Make_Pointing_Data(Plugin_FlareFingerFinder_Ctx_t *ctx);
void Clear_REL_Data(Plugin_FlareFingerFinder_Ctx_t *ctx);
int32_t VectorXY(int32_t x, int32_t y);
void Finger_Sorting(Plugin_FlareFingerFinder_Ctx_t *ctx);
void Jump_Filter(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t finger_index);
void Damping_Filter(Plugin_FlareFingerFinder_Ctx_t *ctx, Pointer_Data *dir, uint8_t on_length);
uint32_t Get_Valid_Finger(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t Finger_Condition, uint32_t Expect_Value);
uint32_t Get_Num_Match_Finger(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t Finger_Condition, uint32_t Expect_Value);
void Bit_Finger_Sort(Plugin_FlareFingerFinder_Ctx_t *ctx, uint8_t *finger_order, uint16_t *target);
uint32_t Test_Profile_Peak(Pointer_Data *dir, int32_t *profile_data);
void BYTE_Finger_Sort(Plugin_FlareFingerFinder_Ctx_t *ctx, uint8_t *finger_order, uint8_t *target);
uint32_t DataExistCheck(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t direction, uint32_t point);
uint32_t ON_OFF_Check(uint32_t *ON_Data, uint32_t point, uint8_t num_senses_X);
void Set_ON_Data(uint32_t *ON_Data, uint32_t point, uint8_t num_senses_X);
void Clear_Internal_SUM_Counter(Plugin_FlareFingerFinder_Ctx_t *ctx);
uint16_t Exchange_ABS_Position(Plugin_FlareFingerFinder_Ctx_t *ctx, Pointer_Data *dir, uint16_t pos);
void Abs_FIR_Filter(Plugin_FlareFingerFinder_Ctx_t *ctx, Pointer_Data *dir);
void Abs_LeastChange_Filter(Pointer_Data *dir, uint32_t finger_index);
void set_large_finger_by_length(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t on_length_x, uint32_t on_length_y);
void set_large_finger_by_area(Plugin_FlareFingerFinder_Ctx_t *ctx, int32_t num_on_block);
int32_t fill_block_map(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t *block_map, uint32_t on_min_x, uint32_t on_max_x, uint32_t on_min_y, uint32_t on_max_y);
#if FLARE_FINGER_FINDER__AROUND_LF == 1
void enlarge_block_map(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t *src_block_map, uint32_t *enlarged_block_map);							// FLARE_FINGER_FINDER__AROUND_LF
void get_large_finger_candidate_by_around(Plugin_FlareFingerFinder_Ctx_t *ctx, int32_t * sum_round_adc, int32_t * sum_round_num, int32_t Zs );	// FLARE_FINGER_FINDER__AROUND_LF
void set_large_finger_by_around_adc(Plugin_FlareFingerFinder_Ctx_t *ctx);															// FLARE_FINGER_FINDER__AROUND_LF
void store_around_adc(uint8_t *pack_sort, int32_t sum_data );
void remove_quater_from_around_adc(uint8_t *pack_sort, int32_t* sum_around_adc, int32_t * sum_around_num );
#endif
#if FLARE_FINGER_FINDER__EDGE_FILTER == 1
void set_large_finger_at_edge(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t* finger_block_map, uint32_t on_length_x, uint32_t on_length_y, int32_t num_on_block);
void get_finger_length_at_edge(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t* block_map, uint8_t* ptop, uint8_t* pright, uint8_t* pleft);
uint32_t num_on_edge(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t edge_status, uint32_t max_elec);
uint32_t count_on_edge(uint32_t edge_status, uint32_t max_elec);
#endif // end of _EDGE_FILTER
uint32_t SUM_ADC_CHG(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t start_point, uint32_t end_point);
void Proxitimity_Palm_Check(Plugin_FlareFingerFinder_Ctx_t *ctx);
void update_acceleration_table(Plugin_FlareFingerFinder_Ctx_t *ctx);
void Damping_Filter2(Plugin_FlareFingerFinder_Ctx_t *ctx, uint8_t touch_time);

//===============================================================================
//      Externs
//===============================================================================
extern void CLR_F(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t CLR_bit);
extern void SET_F(Plugin_FlareFingerFinder_Ctx_t *ctx, uint32_t SET_bit);
extern void Gesture_Check(void);
extern void Sensor_Data_StartUp(void);
extern void Tap_Gesture_Detection(void);
extern void BYTE_COPY(uint32_t num_byte, uint8_t *get, uint8_t *set);
extern void WORD_COPY(uint8_t num_word, uint16_t *get, uint16_t *set);
extern uint16_t Abs(int16_t x);
extern void Clear_UINT32(uint32_t num, uint32_t *mem);
extern void Clear_UINT16(uint32_t num, uint16_t *mem);
extern void Update_Idle_Calib_Data(void);
extern void Count_Up_uint8(uint8_t *mem);
extern void S16_FIR_Filter_1_2(int16_t data, int16_t *dst);
extern void U16_FIR_SUM16(uint16_t data, uint16_t *dst);

/*===============================================================================*
      Constant Table Definition
 *===============================================================================*/
// Acceleration curve setting
struct CURVEPARAM	
{
	uint32_t Vector_Threshold;										// Vector quantity threshold
	uint32_t Coef;													// A coefficient of y = ax + b
	uint32_t Cnst;													// Constant B of y = ax + b
};

const struct CURVEPARAM	pad_curve_base[] = {						// Thresh, coef, cnst
		{   143, 545,	656154  },
		{   214, 429,	672660  },
		{   285, 348,	690009  },
		{   428, 271,	712012  },
		{   641, 200,	742355  },
		{   925, 145,	777374  },
		{  1352, 104,	815169  },
		{  1992,  74,	856804  },
		{  3342,  48,	908085  },
		{  4551,  34,	954377  },
		{  6542,  23,	1004449 },
		{  9101,  17,	1047395 },
		{ 13011,  12,	1088775 },
		{ 18060,   8,	1134151 },
		{ 28012,   6,	1182434 },
		{ 48060,   4,	1246375 },
		{	  0,   0,	1413148 }
};
//static uint32_t pad_curve_thresh[17];		// Acceleration curve threshold
	
// Coordinate gamma correction curve
struct GAMMAPARAM
{
	int16_t Pos_In;			// Threshold of input value
	int16_t Pos_Out;			// Output value
};

const struct GAMMAPARAM	gamma_curve[] = 
{// 		  in, 	 out
									// Gamma = 0.1 ( out = Power(in/600,0.1 * 600 * 1) )
			{  0,    200 },			// <-Avoid bug
			{  1,    316 },
			{  4,    364 },
			{  8,    390 },
			{ 16,    418 },
			{ 24,    435 },
			{ 32,    448 },
			{ 40,    458 },
			{ 56,    473 },
			{ 72,    485 },
			{ 88,    495 },
			{104,    504 },
			{120,    511 },
			{152,    523 },
			{184,    533 },
			{216,    542 },
			{248,    549 },
			{280,    556 },
			{312,    562 },
			{344,    568 },
			{376,    573 },
			{408,    577 },
			{440,    582 },
			{472,    586 },
			{504,    590 },
			{568,    597 },
			{632,    603 },
			{696,    609 },
			{760,    614 },
			{824,    619 },
			{888,    624 },
			{952,    628 },
			{1016,   632 },
			{1080,   636 },
			{1144,   640 },
			{1208,   643 },
			{1272,   647 },
			{1336,   650 },
			{1400,   653 },
			{1464,   656 },
			{1528,   659 },
			{1656,   664 },
			{1784,   669 },
			{1912,   674 },
			{2040,   678 },
			{2168,   682 },
			{2296,   686 },
			{2424,   690 },
			{2552,   693 },
			{2680,   697 },
			{2808,   700 },
			{2936,   703 },
			{3064,   706 },
			{3192,   709 }
};

// Contour tracing
//const int8_t RightFrontTbl[4]  = {  33, -31, -33, 31 };  	// Right diagonally forward
//const int8_t RelTbl[4]         = {  32,   1, -32, -1 };	// Next contour tracking number

// Relative output attenuation rate
//                                0   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15
const uint8_t Damped_Rate[16]  = {  5,  6,  7,  9, 11, 14, 17, 21, 25, 31, 37, 45, 56, 69, 84, 100 };	// (%)
	
// Jump filter threshold          0   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15
const uint8_t Rel_Jump_Th[16]  = {255,170,120, 83, 58, 41, 29, 21, 15, 10,  7,  5,  4,  3,  2,  1 };	// (Count)

//===============================================================================
//   Define
//===============================================================================

// Jitter Trap Filter
#define	cJitter_Trap_Check_Interval		(100)	// Confirmation period of cursor jitter (x10mS) is set to around 1 second
#define	cJitter_Trap_Err_Th				(cResolution_Abs * 4 * 8 / 5)	// Jitter error threshold 400 count of each confirmation cycle @ absolute coordinate resolution = 256
#define	cJitter_Trap_Err_Time			(3)		// When the period continuously cursor jitter error of this number of seconds occurs error judges (12.5mSx100x3 = 3.75Sec)

// Finger change the number of abnormal-finger detection number exceeded calibration settings
#define cFinger_Change_Check_Interval	(240)	// Finger number change confirmation interval 12.5mS x 240 = 3Sec
#define cFinger_Change_Error			(120)	// Changes 120 times a finger number change number of outliers 3 seconds (120/240)
#define cFinger_Over_Error				(3200)	// inger number exceeded consecutive occurrences error time 12.5mS x 3200 = 40 seconds

#define cStop_Cursor_Count_Btn_Down		(cResolution_Abs * 4 * 4 / 5)	// Count suppress cursor movement when pressing the buttons of the button-less touchpad

//<<< finger-palm determination by ADC average    >>>
#if FLARE_FINGER_FINDER__AROUND_LF == 1
#define	cNum_Around					(2)					// The number of arrays that hold the outer circumference ADC average information
#define	cNum_Around_Inihibit_Dist	(2+cNum_Around)		// The number of arrays that hold the outer circumference ADC average information
#define	cNum_Around_Sort			(60)
#endif

#define	cProx_Guard_X					(128)
#define	cProx_Guard_Y					(512)

// <<< Operation curve adjustment >>>
#define cCurve_Base_Pitch			(35)		// Reference manipulation curve creation of the base pitch
