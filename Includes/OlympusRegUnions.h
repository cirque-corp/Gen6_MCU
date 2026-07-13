/**
 ******************************************************************************
 * @file    OlympusRegUnions.h
 * @brief   This file contains the declaration of the register unions for
 * 			for Olympus
 *
 * @date    2020-01-15
 * @copyright (C) 2019 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup OlympusRegUnions Olympus Reg Unions
 * @brief Olympus Reg Unions
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif
 
#ifndef ___OLYMPUS_REG_UNIONS_H__
/** @cond GUARD_MACRO */
#define ___OLYMPUS_REG_UNIONS_H__ /**< Guard macro */
/** @endcond */

/**
 * ADCMeasConfig_u
 *
 * @brief An ADC meas configuration union.
 */
typedef union ADCMeasConfig_u
{
	uint32_t uint32val;					/**< The uint32 val */

	struct
	{
		uint32_t all_results : 1;		/**< all results */
		uint32_t vmode_en : 1;			/**< The vmode en */
		uint32_t incr_adc_dis : 1;		/**< The increment ADC dis */
		uint32_t reserved0 : 1;			/**< The reserved 0 */
		uint32_t cc2_vref_low_sel : 4;  /**< The Cc 2 vref low selected */
		uint32_t cc2_vref_mid_sel : 4;  /**< The Cc 2 vref middle selected */
		uint32_t cc2_vref_high_sel : 4; /**< The Cc 2 vref high selected */
		uint32_t ds_sd_en : 1;			/**< The ds SD en */
		uint32_t dft_com_bus_en_g : 1;  /**< The dft com bus en g */
		uint32_t dft_meas_en : 1;		/**< The dft meas en */
		uint32_t dft_out_en_sel : 1;	/**< The dft out en selected */
		uint32_t dft_out_en : 2;		/**< The dft out en */
		uint32_t reserved1 : 2;			/**< The first reserved */
		uint32_t spare : 5;				/**< The spare */
		uint32_t reserved2 : 3;			/**< The second reserved */

	} bits;								/**< The bits */

} ADCMeasConfig_u;

/**
 * WFConfig_u
 *
 * @brief A waveform configuration union.
 */
typedef union WFConfig_u
{
	uint32_t uint32val;					/**< The uint32 val */

	struct
	{
		uint32_t cc2_vref_ramp_cnt : 2; /**< Number of Cc 2 vref ramps */
		uint32_t reserved0 : 6;			/**< The reserved 0 */
		uint32_t phi1_hi_cnt : 4;		/**< Number of phi 1 highers */
		uint32_t phi1_low_cnt : 3;		/**< Number of phi 1 lows */
		uint32_t reserved1 : 1;			/**< The first reserved */
		uint32_t feem : 2;				/**< The feem */
		uint32_t feec : 3;				/**< The feec */
		uint32_t os_mode_sel : 1;		/**< The os mode select */
		uint32_t reserved2 : 10;		/**< The second reserved */

	} bits;								/**< The bits */

} WFConfig_u;

#endif // ___OLYMPUS_REG_UNIONS_H__

#ifdef __cplusplus
}
#endif

/**
 * @}
 */
