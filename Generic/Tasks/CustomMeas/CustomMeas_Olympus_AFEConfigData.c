/**
 ******************************************************************************
 * @file    CustomMeas_Olympus_AFEConfigData.c
 * @brief   This file contains the CustomMeas Olympus Default AFE Config
 *
 * @date    2020-09-04
 * @copyright(C) 2020 by Cirque Corporation
 * Restrictions apply.www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup CustomMeas_Oly1p0_AFEConfigData CustomMeas Olympus AFE Config Data
 * @brief CustomMeas Olympus AFE Config Data
 * @{
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "MeasEngine_Olympus.h"
#include "CirqueApi.h"
#include "CustomMeas.h"
#include "CustomMeas_Olympus.h"
#include "CustomMeas_Olympus_AFEConfigData.h"

//------------------------------------------------------------------------------
// Default AFE Const Configuration
//------------------------------------------------------------------------------

const uint8_t CustomMeas_ElectrodeStatesTable[16] =
{
	0x00,	// 0 G 
	0x01,	// 1 H 
	0x02,	// 2 - 
	0x03,	// 3 + 
	0x05,	// 4 D 
	0x06,	// 5 D- **UNUSED**
	0x07,	// 6 D+ 
	0x08,	// 7 R 
	0x0A,	// 8 R- **UNUSED**
	0x0B,	// 9 R+ 
	0x05,	// 10 D **UNUSED**
	0x05,	// 11 D **UNUSED**
	0x05,	// 12 D **UNUSED**
	0x05,	// 13 D **UNUSED**
	0x05,	// 14 D **UNUSED**
	0x05,	// 15 D **UNUSED**
};

const MutualSelfCapModeElements CustomMeas_MutualSelfCapModeTable[] =
{
	// 0 - Mutual
	{.cc2_vcom_sel = 0x01, .ds_mode_sel = 0x00, .cc2_vref_high_sel = 0x0B, .cc2_vref_mid_sel = 0x07, .cc2_vref_low_sel = 0x04, .cc2_vref_ramp_cnt = 0x00},
	// 1 - Self
	{.cc2_vcom_sel = 0x00, .ds_mode_sel = 0x03, .cc2_vref_high_sel = 0x0B, .cc2_vref_mid_sel = 0x08, .cc2_vref_low_sel = 0x04, .cc2_vref_ramp_cnt = 0x01},
};

const GainConfig_t CustomMeas_GainCfgTable[] =
{
	{.cc2_gr_mult = 0, .cc2_gr_div = 6, .csx_sel_g = 7, .sdm_range = 0},	// 0 - Gain: 0.026
	{.cc2_gr_mult = 1, .cc2_gr_div = 6, .csx_sel_g = 7, .sdm_range = 0},	// 1 - Gain: 0.051
	{.cc2_gr_mult = 2, .cc2_gr_div = 6, .csx_sel_g = 7, .sdm_range = 0},	// 2 - Gain: 0.077
	{.cc2_gr_mult = 3, .cc2_gr_div = 6, .csx_sel_g = 7, .sdm_range = 0},	// 3 - Gain: 0.103
	{.cc2_gr_mult = 4, .cc2_gr_div = 6, .csx_sel_g = 7, .sdm_range = 0},	// 4 - Gain: 0.128
	{.cc2_gr_mult = 5, .cc2_gr_div = 6, .csx_sel_g = 7, .sdm_range = 0},	// 5 - Gain: 0.154
	{.cc2_gr_mult = 6, .cc2_gr_div = 6, .csx_sel_g = 7, .sdm_range = 0},	// 6 - Gain: 0.179
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 7, .sdm_range = 0},	// 7 - Gain: 0.205
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 6, .sdm_range = 0},	// 8 - Gain: 0.296
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 5, .sdm_range = 0},	// 9 - Gain: 0.43
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 4, .sdm_range = 0},	// 10 - Gain: 0.62
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 3, .sdm_range = 0},	// 11 - Gain: 0.889
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 2, .sdm_range = 0},	// 12 - Gain: 1.27
	{.cc2_gr_mult = 6, .cc2_gr_div = 6, .csx_sel_g = 1, .sdm_range = 0},	// 13 - Gain: 1.667
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 1, .sdm_range = 0},	// 14 - Gain: 1.905
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 0, .sdm_range = 0},	// 15 - Gain: 2.667
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 2, .sdm_range = 1},	// 16 - Gain: 3.81
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 1, .sdm_range = 1},	// 17 - Gain: 5.714
	{.cc2_gr_mult = 7, .cc2_gr_div = 6, .csx_sel_g = 0, .sdm_range = 1},	// 18 - Gain: 8
	{.cc2_gr_mult = 0, .cc2_gr_div = 4, .csx_sel_g = 7, .sdm_range = 0},	// 19 - Gain: 0.103
	{.cc2_gr_mult = 1, .cc2_gr_div = 4, .csx_sel_g = 7, .sdm_range = 0},	// 20 - Gain: 0.205
	{.cc2_gr_mult = 2, .cc2_gr_div = 4, .csx_sel_g = 7, .sdm_range = 0},	// 21 - Gain: 0.308
	{.cc2_gr_mult = 3, .cc2_gr_div = 4, .csx_sel_g = 7, .sdm_range = 0},	// 22 - Gain: 0.41
	{.cc2_gr_mult = 4, .cc2_gr_div = 4, .csx_sel_g = 7, .sdm_range = 0},	// 23 - Gain: 0.513
	{.cc2_gr_mult = 5, .cc2_gr_div = 4, .csx_sel_g = 7, .sdm_range = 0},	// 24 - Gain: 0.615
	{.cc2_gr_mult = 6, .cc2_gr_div = 4, .csx_sel_g = 7, .sdm_range = 0},	// 25 - Gain: 0.718
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 7, .sdm_range = 0},	// 26 - Gain: 0.821
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 6, .sdm_range = 0},	// 27 - Gain: 1.185
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 5, .sdm_range = 0},	// 28 - Gain: 1.72
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 4, .sdm_range = 0},	// 29 - Gain: 2.481
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 3, .sdm_range = 0},	// 30 - Gain: 3.556
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 2, .sdm_range = 0},	// 31 - Gain: 5.079
	{.cc2_gr_mult = 6, .cc2_gr_div = 4, .csx_sel_g = 1, .sdm_range = 0},	// 32 - Gain: 6.667
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 1, .sdm_range = 0},	// 33 - Gain: 7.619
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 0, .sdm_range = 0},	// 34 - Gain: 10.66
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 2, .sdm_range = 1},	// 35 - Gain: 15.23
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 1, .sdm_range = 1},	// 36 - Gain: 22.85
	{.cc2_gr_mult = 7, .cc2_gr_div = 4, .csx_sel_g = 0, .sdm_range = 1},	// 37 - Gain: 32
	{.cc2_gr_mult = 0, .cc2_gr_div = 2, .csx_sel_g = 7, .sdm_range = 0},	// 38 - Gain: 0.41
	{.cc2_gr_mult = 1, .cc2_gr_div = 2, .csx_sel_g = 7, .sdm_range = 0},	// 39 - Gain: 0.821
	{.cc2_gr_mult = 2, .cc2_gr_div = 2, .csx_sel_g = 7, .sdm_range = 0},	// 40 - Gain: 1.231
	{.cc2_gr_mult = 3, .cc2_gr_div = 2, .csx_sel_g = 7, .sdm_range = 0},	// 41 - Gain: 1.641
	{.cc2_gr_mult = 4, .cc2_gr_div = 2, .csx_sel_g = 7, .sdm_range = 0},	// 42 - Gain: 2.051
	{.cc2_gr_mult = 5, .cc2_gr_div = 2, .csx_sel_g = 7, .sdm_range = 0},	// 43 - Gain: 2.462
	{.cc2_gr_mult = 6, .cc2_gr_div = 2, .csx_sel_g = 7, .sdm_range = 0},	// 44 - Gain: 2.872
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 7, .sdm_range = 0},	// 45 - Gain: 3.282
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 6, .sdm_range = 0},	// 46 - Gain: 4.741
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 5, .sdm_range = 0},	// 47 - Gain: 6.882
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 4, .sdm_range = 0},	// 48 - Gain: 9.922
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 3, .sdm_range = 0},	// 49 - Gain: 14.222
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 2, .sdm_range = 0},	// 50 - Gain: 20.317
	{.cc2_gr_mult = 6, .cc2_gr_div = 2, .csx_sel_g = 1, .sdm_range = 0},	// 51 - Gain: 26.667
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 1, .sdm_range = 0},	// 52 - Gain: 30.476
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 0, .sdm_range = 0},	// 53 - Gain: 42.667
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 2, .sdm_range = 1},	// 54 - Gain: 60.952
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 1, .sdm_range = 1},	// 55 - Gain: 91.429
	{.cc2_gr_mult = 7, .cc2_gr_div = 2, .csx_sel_g = 0, .sdm_range = 1},	// 56 - Gain: 128
};

const GlobalOffsetConfig_t CustomMeas_GlobalOffsetTable[] =
{
	{.g_os_cm = 0, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 0 - Offset: 0
	{.g_os_cm = 1, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 1 - Offset: 1
	{.g_os_cm = 2, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 2 - Offset: 2
	{.g_os_cm = 3, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 3 - Offset: 3
	{.g_os_cm = 4, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 4 - Offset: 4
	{.g_os_cm = 5, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 5 - Offset: 5
	{.g_os_cm = 6, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 6 - Offset: 6
	{.g_os_cm = 7, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 7 - Offset: 7
	{.g_os_cm = 8, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 8 - Offset: 8
	{.g_os_cm = 9, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 9 - Offset: 9
	{.g_os_cm = 10, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 10 - Offset: 10
	{.g_os_cm = 11, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 11 - Offset: 11
	{.g_os_cm = 12, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 12 - Offset: 12
	{.g_os_cm = 13, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 13 - Offset: 13
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 14 - Offset: 14
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 0, .g_os_td = 1},	// 15 - Offset: 15
	{.g_os_cm = 8, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 1},	// 16 - Offset: 16
	{.g_os_cm = 9, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 1},	// 17 - Offset: 18
	{.g_os_cm = 10, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 1},	// 18 - Offset: 20
	{.g_os_cm = 11, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 1},	// 19 - Offset: 22
	{.g_os_cm = 12, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 1},	// 20 - Offset: 24
	{.g_os_cm = 13, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 1},	// 21 - Offset: 26
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 1},	// 22 - Offset: 28
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 1},	// 23 - Offset: 30
	{.g_os_cm = 9, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 2},	// 24 - Offset: 36
	{.g_os_cm = 10, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 2},	// 25 - Offset: 40
	{.g_os_cm = 11, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 2},	// 26 - Offset: 44
	{.g_os_cm = 12, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 2},	// 27 - Offset: 48
	{.g_os_cm = 13, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 2},	// 28 - Offset: 52
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 2},	// 29 - Offset: 56
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 2},	// 30 - Offset: 60
	{.g_os_cm = 11, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 3},	// 31 - Offset: 66
	{.g_os_cm = 12, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 3},	// 32 - Offset: 72
	{.g_os_cm = 13, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 3},	// 33 - Offset: 78
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 3},	// 34 - Offset: 84
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 3},	// 35 - Offset: 90
	{.g_os_cm = 12, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 4},	// 36 - Offset: 96
	{.g_os_cm = 13, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 4},	// 37 - Offset: 104
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 4},	// 38 - Offset: 112
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 4},	// 39 - Offset: 120
	{.g_os_cm = 13, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 5},	// 40 - Offset: 130
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 5},	// 41 - Offset: 140
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 5},	// 42 - Offset: 150
	{.g_os_cm = 13, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 6},	// 43 - Offset: 156
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 6},	// 44 - Offset: 168
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 6},	// 45 - Offset: 180
	{.g_os_cm = 13, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 7},	// 46 - Offset: 182
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 7},	// 47 - Offset: 196
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 7},	// 48 - Offset: 210
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 8},	// 49 - Offset: 224
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 8},	// 50 - Offset: 240
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 9},	// 51 - Offset: 252
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 9},	// 52 - Offset: 270
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 10},	// 53 - Offset: 280
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 10},	// 54 - Offset: 300
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 11},	// 55 - Offset: 308
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 11},	// 56 - Offset: 330
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 12},	// 57 - Offset: 336
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 12},	// 58 - Offset: 360
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 13},	// 59 - Offset: 364
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 13},	// 60 - Offset: 390
	{.g_os_cm = 14, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 14},	// 61 - Offset: 392
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 14},	// 62 - Offset: 420
	{.g_os_cm = 15, .g_os_td_2x = 0, .os_2x_g = 1, .g_os_td = 15},	// 63 - Offset: 450
	{.g_os_cm = 15, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 8},	// 64 - Offset: 480
	{.g_os_cm = 14, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 9},	// 65 - Offset: 504
	{.g_os_cm = 15, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 9},	// 66 - Offset: 540
	{.g_os_cm = 14, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 10},	// 67 - Offset: 560
	{.g_os_cm = 15, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 10},	// 68 - Offset: 600
	{.g_os_cm = 14, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 11},	// 69 - Offset: 616
	{.g_os_cm = 15, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 11},	// 70 - Offset: 660
	{.g_os_cm = 14, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 12},	// 71 - Offset: 672
	{.g_os_cm = 15, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 12},	// 72 - Offset: 720
	{.g_os_cm = 14, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 13},	// 73 - Offset: 728
	{.g_os_cm = 15, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 13},	// 74 - Offset: 780
	{.g_os_cm = 14, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 14},	// 75 - Offset: 784
	{.g_os_cm = 15, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 14},	// 76 - Offset: 840
	{.g_os_cm = 15, .g_os_td_2x = 1, .os_2x_g = 1, .g_os_td = 15},	// 77 - Offset: 900
};

const ChannelOffsetMultConfig_t CustomMeas_ChannelOffsetMultTable[] =
{
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 0},	// 0 - Multiplier: 0
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 1},	// 1 - Multiplier: 1
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 2},	// 2 - Multiplier: 2
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 3},	// 3 - Multiplier: 3
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 4},	// 4 - Multiplier: 4
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 5},	// 5 - Multiplier: 5
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 6},	// 6 - Multiplier: 6
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 7},	// 7 - Multiplier: 7
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 8},	// 8 - Multiplier: 8
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 9},	// 9 - Multiplier: 9
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 10},	// 10 - Multiplier: 10
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 11},	// 11 - Multiplier: 11
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 12},	// 12 - Multiplier: 12
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 13},	// 13 - Multiplier: 13
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 14},	// 14 - Multiplier: 14
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 0, .ch_os_cm = 15},	// 15 - Multiplier: 15
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 1, .ch_os_cm = 8},	// 16 - Multiplier: 16
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 1, .ch_os_cm = 9},	// 17 - Multiplier: 18
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 1, .ch_os_cm = 10},	// 18 - Multiplier: 20
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 1, .ch_os_cm = 11},	// 19 - Multiplier: 22
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 1, .ch_os_cm = 12},	// 20 - Multiplier: 24
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 1, .ch_os_cm = 13},	// 21 - Multiplier: 26
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 1, .ch_os_cm = 14},	// 22 - Multiplier: 28
	{.ch_os_td_2x = 0, .ch_os_cm_2x = 1, .ch_os_cm = 15},	// 23 - Multiplier: 30
	{.ch_os_td_2x = 1, .ch_os_cm_2x = 1, .ch_os_cm = 8},	// 24 - Multiplier: 32
	{.ch_os_td_2x = 1, .ch_os_cm_2x = 1, .ch_os_cm = 9},	// 25 - Multiplier: 36
	{.ch_os_td_2x = 1, .ch_os_cm_2x = 1, .ch_os_cm = 10},	// 26 - Multiplier: 40
	{.ch_os_td_2x = 1, .ch_os_cm_2x = 1, .ch_os_cm = 11},	// 27 - Multiplier: 44
	{.ch_os_td_2x = 1, .ch_os_cm_2x = 1, .ch_os_cm = 12},	// 28 - Multiplier: 48
	{.ch_os_td_2x = 1, .ch_os_cm_2x = 1, .ch_os_cm = 13},	// 29 - Multiplier: 52
	{.ch_os_td_2x = 1, .ch_os_cm_2x = 1, .ch_os_cm = 14},	// 30 - Multiplier: 56
	{.ch_os_td_2x = 1, .ch_os_cm_2x = 1, .ch_os_cm = 15},	// 31 - Multiplier: 60
};

const ToggleFreqConfig_t CustomMeas_ToggleFreqTable[] =
{
	{.eec = 7, .eem = 3},	// 0	128000 Hz
	{.eec = 6, .eem = 3},	// 1	144000 Hz
	{.eec = 5, .eem = 3},	// 2	164000 Hz
	{.eec = 4, .eem = 3},	// 3	191000 Hz
	{.eec = 7, .eem = 2},	// 4	208000 Hz
	{.eec = 6, .eem = 2},	// 5	228000 Hz
	{.eec = 5, .eem = 2},	// 6	253000 Hz
	{.eec = 4, .eem = 2},	// 7	284000 Hz
	{.eec = 7, .eem = 1},	// 8	302000 Hz
	{.eec = 6, .eem = 1},	// 9	323000 Hz
	{.eec = 5, .eem = 1},	// 10	347000 Hz
	{.eec = 4, .eem = 1},	// 11	375000 Hz
	{.eec = 7, .eem = 0},	// 12	390000 Hz
	{.eec = 6, .eem = 0},	// 13	407000 Hz
	{.eec = 5, .eem = 0},	// 14	426000 Hz
	{.eec = 4, .eem = 0},	// 15	446000 Hz
	{.eec = 3, .eem = 0},	// 16	468000 Hz
	{.eec = 2, .eem = 0},	// 17	493000 Hz
	{.eec = 1, .eem = 0},	// 18	520000 Hz
	{.eec = 0, .eem = 0},	// 19	551000 Hz
};

const ApertureLengthConfig_t CustomMeas_ApertureLengthTable[] =
{
	{.awm = 0, .awc = 1},	// 0	Counts: 1
	{.awm = 0, .awc = 2},	// 1	Counts: 2
	{.awm = 0, .awc = 3},	// 2	Counts: 3
	{.awm = 0, .awc = 4},	// 3	Counts: 4
	{.awm = 0, .awc = 5},	// 4	Counts: 5
	{.awm = 0, .awc = 6},	// 5	Counts: 6
	{.awm = 0, .awc = 7},	// 6	Counts: 7
	{.awm = 0, .awc = 8},	// 7	Counts: 8
	{.awm = 0, .awc = 9},	// 8	Counts: 9
	{.awm = 0, .awc = 10},	// 9	Counts: 10
	{.awm = 0, .awc = 11},	// 10	Counts: 11
	{.awm = 0, .awc = 12},	// 11	Counts: 12
	{.awm = 0, .awc = 13},	// 12	Counts: 13
	{.awm = 0, .awc = 14},	// 13	Counts: 14
	{.awm = 0, .awc = 15},	// 14	Counts: 15
	{.awm = 1, .awc = 8},	// 15	Counts: 16
	{.awm = 1, .awc = 9},	// 16	Counts: 18
	{.awm = 1, .awc = 10},	// 17	Counts: 20
	{.awm = 1, .awc = 11},	// 18	Counts: 22
	{.awm = 1, .awc = 12},	// 19	Counts: 24
	{.awm = 1, .awc = 13},	// 20	Counts: 26
	{.awm = 1, .awc = 14},	// 21	Counts: 28
	{.awm = 1, .awc = 15},	// 22	Counts: 30
	{.awm = 2, .awc = 8},	// 23	Counts: 32
	{.awm = 2, .awc = 9},	// 24	Counts: 36
	{.awm = 2, .awc = 10},	// 25	Counts: 40
	{.awm = 2, .awc = 11},	// 26	Counts: 44
	{.awm = 2, .awc = 12},	// 27	Counts: 48
	{.awm = 2, .awc = 13},	// 28	Counts: 52
	{.awm = 2, .awc = 14},	// 29	Counts: 56
	{.awm = 2, .awc = 15},	// 30	Counts: 60
	{.awm = 3, .awc = 8},	// 31	Counts: 64
	{.awm = 3, .awc = 9},	// 32	Counts: 72
	{.awm = 3, .awc = 10},	// 33	Counts: 80
	{.awm = 3, .awc = 11},	// 34	Counts: 88
	{.awm = 3, .awc = 12},	// 35	Counts: 96
	{.awm = 3, .awc = 13},	// 36	Counts: 104
	{.awm = 3, .awc = 14},	// 37	Counts: 112
	{.awm = 3, .awc = 15},	// 38	Counts: 120
	{.awm = 0, .awc = 0},	// 39	Counts: Open
};

#define WFStart0 192
#define WFStart1 204
#define WFStart2 219
#define WFStart3 240
const uint8_t CustomMeas_WFStartAddressTable[] =
{
    WFStart0,   // 0
    WFStart1,   // 1
    WFStart2,   // 2
    WFStart3,   // 3
};

const uint8_t CustomMeas_GainCfgTableSize = sizeof(CustomMeas_GainCfgTable) / sizeof(CustomMeas_GainCfgTable[0]);
const uint8_t CustomMeas_GlobalOffsetTableSize = sizeof(CustomMeas_GlobalOffsetTable) / sizeof(CustomMeas_GlobalOffsetTable[0]);
const uint8_t CustomMeas_ChannelOffsetMultTableSize = sizeof(CustomMeas_ChannelOffsetMultTable) / sizeof(CustomMeas_ChannelOffsetMultTable[0]);
const uint8_t CustomMeas_ToggleFreqTableSize = sizeof(CustomMeas_ToggleFreqTable) / sizeof(CustomMeas_ToggleFreqTable[0]);
const uint8_t CustomMeas_ApertureLengthTableSize = sizeof(CustomMeas_ApertureLengthTable) / sizeof(CustomMeas_ApertureLengthTable[0]);
const uint8_t CustomMeas_MutualSelfCapModeTableSize = sizeof(CustomMeas_MutualSelfCapModeTable) / sizeof(CustomMeas_MutualSelfCapModeTable[0]);
const uint8_t CustomMeas_NumWFStartAddressIndices = 4;

//------------------------------------------------------------------------------
// Default AFE Variable Configuration
//------------------------------------------------------------------------------

Olympus_PatternVector_t CustomMeasPatternVector =
{
	.E_SEL0_31_0 = 0x00000000,
	.E_SEL0_47_32 = 0xE000,		// Work-around for Olympus JTAG debugging. Force last 3 electrodes to inputs by default
	.AWC = 0x00,
	.AWM = 0x00,
	.EEM = 0x01,
	.EEC = 0x07,
	.G_OS_P = 0x00,
	.G_OS_TD = 0x00,
};

Olympus_ElectrodeVector_t CustomMeasElectrodeVector =
{
	.E_SEL1_31_0 = 0x00000000,
	.E_SEL1_47_32 = 0x0000,
	.E_SEL2_15_0 = 0x0000,
	.E_SEL2_47_16 = 0x00000000,
	.E_SEL3_31_0 = 0x00000000,
	.E_SEL3_47_32 = 0x0000,
	.CC2_GR_DIV = 0x00,
	.CC2_GR_MULT = 0x00,
	.CC2_VCOM_SEL = 0x00,
	.CH_OS_TX_2X = 0x00,
	.G_OS_TX_2X = 0x00,
	.CSx_SEL_G = 0x07,
	.DS_MODE_SEL = 0x02,
	.SDM_RANGE = 0x01,

	.OS_2X_G = 0x00,

	.CH0_MAP = 0,
	.CH1_MAP = 1,
	.CH2_MAP = 2,
	.CH3_MAP = 3,
	.CH4_MAP = 4,
	.CH5_MAP = 5,
	.CH6_MAP = 6,
	.CH7_MAP = 7,
	.CH8_MAP = 8,
	.CH9_MAP = 9,
	.CH10_MAP = 10,
	.CH11_MAP = 11,
	.CH12_MAP = 12,
	.CH13_MAP = 13,
	.CH14_MAP = 14,
	.CH15_MAP = 15,
};

Olympus_OffsetVector_t CustomMeasOffsetVector =
{
	.CH_OS_TD0 = 0,
	.CH_OS_P0 = 0,
	.CH_OS_TD1 = 0,
	.CH_OS_P1 = 0,
	.CH_OS_TD2 = 0,
	.CH_OS_P2 = 0,
	.CH_OS_TD3 = 0,
	.CH_OS_P3 = 0,
	.CH_OS_TD4 = 0,
	.CH_OS_P4 = 0,
	.CH_OS_TD5 = 0,
	.CH_OS_P5 = 0,
	.CH_OS_TD6 = 0,
	.CH_OS_P6 = 0,
	.CH_OS_TD7 = 0,
	.CH_OS_P7 = 0,
	.CH_OS_TD8 = 0,
	.CH_OS_P8 = 0,
	.CH_OS_TD9 = 0,
	.CH_OS_P9 = 0,
	.CH_OS_TD10 = 0,
	.CH_OS_P10 = 0,
	.CH_OS_TD11 = 0,
	.CH_OS_P11 = 0,
	.CH_OS_TD12 = 0,
	.CH_OS_P12 = 0,
	.CH_OS_TD13 = 0,
	.CH_OS_P13 = 0,
	.CH_OS_TD14 = 0,
	.CH_OS_P14 = 0,
	.CH_OS_TD15 = 0,
	.CH_OS_P15 = 0,
};

Olympus_Offset2Vector_t CustomMeasOffset2Vector =
{
	.CH_OS_CM_IDX0 = 0x0F,
	.G_OS_CM_IDX0 = 0x0F,
	.CH_OS_CM_IDX1 = 0x00,
	.G_OS_CM_IDX1 = 0x00,
	.CH_OS_CM_IDX2 = 0x00,
	.G_OS_CM_IDX2 = 0x00,
	.CH_OS_CM_IDX3 = 0x00,
	.G_OS_CM_IDX3 = 0x00,
};

Olympus_MiscVector_t CustomMeasMiscVector =
{
	.BUFSEL_G = 0x00,
	.Reserved4 = 0x00,
	.STRONG_HOLD_EN = 0x00,
	.QuantEnB4Phi = 0x00,
	.Reserved3 = 0x00,
	.PhiB4Dec = 0x01,
	.Reserved2 = 0x00,
	.QuantUSR = 0x02, //0x01,
	.MaxPhiPerQuantEn = 0x01,
	.MaxTogsPerMeas = 0x00,
	.FrameTogExt_EN = 0x00,
	.Reserved = 0x00,
	.Repeat_Num = 0x00,
	.WFStart = 0x00,
};

uint32_t CustomMeasFilterAndWaveformData[] =
{
	// Filter Start
	0x00000000,
	0x01000000,
	0x00000000,
	0x00000100,
	0x00010000,
	0x00000100,
	0x00000100,
	0x01000001,
	0x00010000,
	0x01000001,
	0x01000100,
	0x00010000,
	0x01010001,
	0x01000100,
	0x00010100,
	0x01010001,
	0x01010100,
	0x00010100,
	0x01010101,
	0x01010100,
	0x01000101,
	0x01010101,
	0x01010101,
	0x01010101,
	0x01010101,
	0x01010201,
	0x02010101,
	0x02010101,
	0x01020101,
	0x01010201,
	0x01020102,
	0x02010201,
	0x01020201,
	0x02020102,
	0x01020201,
	0x02010202,
	0x01020202,
	0x02020202,
	0x02020202,
	0x02020202,
	0x02020202,
	0x02030202,
	0x03020202,
	0x02030202,
	0x02020302,
	0x02030203,
	0x02030203,
	0x02030203,
	0x03020303,
	0x03030203,
	0x03030203,
	0x03030303,
	0x03030302,
	0x03030303,
	0x04030303,
	0x03030303,
	0x03040303,
	0x03040303,
	0x03030403,
	0x04030304,
	0x04030403,
	0x04030403,
	0x04030403,
	0x03040403,
	0x04030404,
	0x04040304,
	0x04040304,
	0x04040304,
	0x03040404,
	0x04040404,
	0x04040404,
	0x04040404,
	0x03040404,
	0x04040405,
	0x04040404,
	0x04040404,
	0x04040404,
	0x05040404,
	0x04040404,
	0x04040404,
	0x04040504,
	0x04040404,
	0x05040404,
	0x04040404,
	0x04040404,
	0x04040404,
	0x04050404,
	0x04040404,
	0x03040404,
	0x04040404,
	0x04040404,
	0x04030404,
	0x04040404,
	0x04040403,
	0x03040403,
	0x04030404,
	0x03040304,
	0x04040304,
	0x03040303,
	0x04030304,
	0x03040303,
	0x03040303,
	0x03030303,
	0x03030303,
	0x03030303,
	0x03030303,
	0x03030302,
	0x02030302,
	0x02030203,
	0x02030203,
	0x02020302,
	0x02020203,
	0x02020202,
	0x02020202,
	0x02020202,
	0x01020201,
	0x02010202,
	0x02010201,
	0x01020101,
	0x02010101,
	0x01010101,
	0x01010101,
	0x01010100,
	0x00010100,
	0x00010001,
	0x01000001,
	0x01000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
	// waveform start
	0x08219011,
	0x000090A4,
	0x0040D004,
	0x0020D00E,
	0xFFC0C147,
	0x0000CA42,
	0x0040A040,
	0x0000A048,
	0x00008411,
	0x000084A4,
	0x0040E404,
	0x0020E40C,
	0x08219011,
	0x000090A4,
	0x02C0D004,
	0x0000D00C,
	0x0020D00E,
	0xFFC0C147,
	0x0000CA42,
	0x02C0A040,
	0x0000A048,
	0x00008048,
	0x00008411,
	0x000084A4,
	0x02C0E404,
	0x0000E40C,
	0x0020C40C,
	0x08219011,
	0x000090A4,
	0x09C0D004,
	0x0000D00C,
	0x0000D00C,
	0x0000D00C,
	0x0020D00E,
	0xFFC0C147,
	0x0000CA42,
	0x09C0A040,
	0x00008048,
	0x00008048,
	0x00008048,
	0x00008048,
	0x00008411,
	0x000084A4,
	0x09C0E404,
	0x0000C40C,
	0x0000C40C,
	0x0000C40C,
	0x0020C40C,
	0x08219011,
	0x000090A4,
	0x0200D004,
	0x0000D00C,
	0x0080C044,
	0x0020C046,
	0xFFC0C107,
	0x0000CA02,
	0x02008000,
	0x00008008,
	0x00C08440,
	0x00008411,
	0x000080A4,
	0x0200E004,
	0x0000C00C,
	0x00E0C004,
};

Olympus_WFandDecimationData_t CustomMeasWFandFilterData =
{
	.Register_DEC_FILT_CFG = (0x1 << 31) | (0x1 << 30) | (0x1FFu << 20) | 0x0001,
	.Register_FILT_ACC_START = (0x0 << 22) | (0x2u << 20) | 0xC0006,
	.Register_ADC_MEAS_CONFIG = 0x0000D830,
	.Register_WF_Config = 0x00001700,
	.Register_WF_Start = (WFStart0 << 0) | (WFStart1 << 8) |
						 (WFStart2 << 16) | (WFStart3 << 24),

	.filterAndWaveformElements = sizeof(CustomMeasFilterAndWaveformData) / sizeof(CustomMeasFilterAndWaveformData[0]),
	.filterAndWaveformData = (uint32_t *)CustomMeasFilterAndWaveformData,

};

/**
 * @}
 */
