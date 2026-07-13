/*--------------------------------------------------------------------------*\

    Filename       : StickPointerApi.h
    Description    : declaration of StickPointer Api
  ------------------
    Date           : 2020-03-20
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/
#ifndef __STICKPOINTERAPI_H__
#define __STICKPOINTERAPI_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
    #ifdef STICKPOINTERDLL_EXPORTS
        #define STICKPOINTER_API __declspec(dllexport)
    #else
        #define STICKPOINTER_API __declspec(dllimport)
    #endif
#else
    #define STICKPOINTER_API
#endif

#include <stdint.h>
#include <stdbool.h>

enum StickPointerFeedTypes
{
	STICKPOINTER_FEED__RELATIVE = 0,
	STICKPOINTER_FEED__ABSOLUTE = 1,
};

//-------------------------------------------------------------------------------------------------
// U1 stick pointer related structures
// -------------------------------------------------------------------------------------------------

#pragma pack(2)

/** Stick Pointer Axis Data */
typedef struct _SPAxisData_t
{
    int16_t   Rel_data;                         /**< Relative coordinates (filter applied) */
    int16_t   Rel_sum;                          /**< Relative coordinate internal accumulation counter */
    int32_t   SP_Acl_Remainder;                 /**< SP Acceleration remainder value */
    int16_t   SPtoWheel;                        /**< Stick pointer to wheel settings */

} SPAxisData_t;

/** Stick Pointer config */
typedef struct _StickPointerConfig_t
{
	uint32_t Device_Ctrl_Flag;                /**< Global device control flags */
    uint8_t SP_NumScanPerFrame;               /**< Number of SP scans per frame */ // <--- RAM Copy Start
    uint8_t Image_Filter;                     /**< Image filter */
    uint8_t SP_Config;                        /**< Stick Pointer Configration */
    uint8_t SP_Noise_Th;                      /**< SP noise abnormal data removal threshold */
    uint8_t SP_Noise_delta_Th;                /**< SP noise judgment variable threshold (cumulative value of the difference of the four data)<--Maximum value required for review (provisional) */
    uint8_t SP_Cusor_Curve_Type;              /**< Type of the sp cusor curve */
    uint8_t SP_Accel_Ratio;                   /**< The sp accel ratio */
    uint8_t SP_Filter_Ctrl;                   /**< The sp filter control */
    uint8_t SP_Calib_Ctrl;                    /**< The sp calib control */
    uint8_t SP_Output_TH_Normal;              /**< SP output threshold normal */
    uint8_t SP_Output_TH_Overload;            /**< SP output threshold overload*/
    uint8_t SP_Move_TH_XY;                    /**< Move threshold XY */
    uint8_t SP_Move_TH_Z;                     /**< Move threshold Z */
    uint8_t SP_Stability;                     /**< Stability */
    uint8_t SP_Brake_TH;                      /**< Brake threshold */
    uint8_t SP_Cursor_STOP_TH;                /**< Cursor stop threshold */
    uint8_t SP_Naderu_Move_TH_XY;             /**< Light touch move threshold XY */
    uint8_t SP_Tap_Ctrl;                      /**< Tap control */
    uint8_t SP_Output_TH_Z;                   /**< Output threshold Z */
    uint8_t SP_tap_p_Low;                     /**< Tap low */
    uint8_t SP_tapdlt_p_Low;                  /**< tap delta low */
    uint8_t SP_tapoktm_Low;                   /**< tapoktm low*/
    uint8_t SP_w_acttm_Low;                   /**< acttm low */
    uint8_t SP_taptm_p_Low;                   /**< taptm low */
    uint8_t SP_tap_p_Normal;                  /**< tap normal */
    uint8_t SP_tapdlt_p_Normal;               /**< tap delta normal */
    uint8_t SP_tapoktm_Normal;                /**< tapoktm normal */
    uint8_t SP_w_acttm_Normal;                /**< acttm normal */
    uint8_t SP_taptm_p_Normal;                /**< taptm normal */
    uint8_t SP_tap_p_High;                    /**< tap High */
    uint8_t SP_tapdlt_p_High;                 /**< tap delta high */
    uint8_t SP_tapoktm_High;                  /**< tapoktm high */
    uint8_t SP_w_acttm_High;                  /**< acttm high */
    uint8_t SP_taptm_p_High;                  /**< taptm high */
    uint8_t SP_Press_Ctrl;                    /**< Press Control */
    uint8_t SP_press_wait;                    /**< Press Wait */
    uint8_t SP_OverLoad_Vector;               /**< Overload vector */
    uint8_t SP_z_on;                          /**< Z On */
    uint8_t SP_Jitter_Window;                 /**< Jitter window */
    uint8_t SP_Zch_Output_Err_TH;             /**< Z channel output error threshold */
    uint8_t SP_BkGnd_Calib_Time;              /**< background calibration time */
    uint8_t SP_Output_TH_Noisy;               /**< Output threshold noisy */ // <--- RAM Copy end
    uint8_t SP_X_Abs_Scaler;                  /**< scaler applied to X abs value (abs X * SP_X_Abs_Scaler / 128) */
    uint8_t SP_Y_Abs_Scaler;                  /**< scaler applied to Y abs value (abs Y * SP_Y_Abs_Scaler / 128) */
    uint8_t SP_Z_Abs_Scaler;                  /**< scaler applied to Z abs value (abs Z * SP_Z_Abs_Scaler / 128) */
    uint8_t SP_RawAbs_Send_Threshold;		  /**< threshold for sending raw ABS data to driver (compared to SPAbs Z value */
    uint8_t SP_ZIdle_Value;					  /**< the number of ZIdle pacets sent to the driver */

    uint8_t reserved[1];                      /**< 32-bit alignment */
} StickPointerConfig_t;

/** Stick Pointer Data */
typedef struct _StickPointerData_t
{
    //------------------------------------------------------------------
    // flags
    //------------------------------------------------------------------
    uint32_t  gp_f;                           /**< Global Glide Pointer state flags */
    uint32_t  sp_f;                           /**< Global Stick Pointer state flags */
    //uint32_t  Device_Ctrl_Flag;               /**< Global device control flags */

    uint32_t  SP_SUM2[3];                     /**< SP sensing ADC data moving average 2 times(X,Y,Z)                          */
    uint32_t  SP_SUM4[3];                     /**< SP sensing ADC data moving average 4 times(X,Y,Z)                          */
    uint32_t  SP_SUM8[3];                     /**< SP sensing ADC data moving average 8 times(X,Y,Z)                          */
    uint32_t  SP_SUM16[3];                    /**< SP sensing ADC data moving average 16 times(X,Y,Z)                         */
    uint32_t  SP_SUM32[3];                    /**< SP sensing ADC data moving average 32 times(X,Y,Z)                         */

    uint32_t  SP_Noise[3];                    /**< SP noise determination variation value (X, Y, Z) the moving average of the integrated value of the difference between the four pieces of data (3 times) */

    uint32_t  SP_AVG2[3];                     /**< Cumulative value for two SP sensing ADC data(X,Y,Z)                        */
    uint32_t  SP_AVG4[3];                     /**< Cumulative value for four SP sensing ADC data(X,Y,Z)                       */
    uint32_t  SP_AVG32[3];                    /**< Cumulative value for 32 SP sensor sensing ADC data(X,Y,Z)                  */

    uint32_t  SP_Vector_SUM4;                 /**< Moving average of SP vector data SUM4                                      */

    //------------------------------------------------------------------
    // Measurement result registers 
    //------------------------------------------------------------------
    uint16_t sp_XMeasValue;                      /**< X Measurement value */
    uint16_t sp_YMeasValue;                      /**< Y Measurement value */
    uint16_t sp_ZMeasValue;                      /**< Z Measurement value */



    /*=================================================================*/
    /*   SP sensor sensing 											   */
    /*=================================================================*/
    uint16_t  SP_REF[3];                      /**< SP data output reference value(X,Y,Z)                                      */
    uint16_t  SP_PREREF[3];                   /**< SP operation existence determination reference value(X,Y,Z)                */
    uint16_t  SP_Raw[4][3];                   /**< SP sensing RAW data (360 times the integral data [1,2,3,4] [x, y, z])      */

    uint16_t  SP_AVG[3];                      /**< SP sensing RAW data 360 times integral data 4 pieces of average value(X,Y,Z)   */
    
    
    uint16_t  SP_FIFO[32][3];                 /**< SP Sensing FIFO buffer for 32 pieces (X, Y, Z) of ADC data                 */
    uint8_t   SP_FIFO32_Counter;              /**< SP Sensing ADC data 32 FIFO buffer counter */
    int16_t   SP_ABS[3];                      /**< SP_ABS data(X,Y,Z)                                                         */
    int16_t   SP_ABS_ORG[3];                  /**< SP_ABS reference data(X,Y,Z)                                               */

    uint8_t   SP_Scan_Counter;                /**< SP scan repetition counter */
    uint16_t  SP_Stability_Counter;           /**< SP operation no continuation counter(forSP)                        Max. 655s＝256*256*10ms */
    uint8_t   SP_Zch_Err_Counter;             /**< SP_Zch Abnormal output continuous detection number */
    uint8_t   SP_Initialize_Counter;          /**< SP reference value initialization waiting counter(forSP) */
    uint16_t  SP_Noise_Continue_Counter;      /**< SP noise filter duration(for SP)  3 seconds = 300*10ms */
    uint16_t  SP_Vector_data;                 /**< Vector data of SP_ABS data                                                 14bit */
    
   
    int16_t   SP_Vector_Change;               /**< SP vector data amount of change                                            14bit */
    int16_t   SP_Output_Vector;               /**< SP output vector quantity                                                  14bit */

    /*=================================================================*/
    /*   SP tap processing											   */
    /*=================================================================*/
    uint8_t   SP_tap_job_no;                  /**< SP tap job number */
    uint8_t   SP_taptm;                       /**< SP tap valid time counter */
    uint16_t  SP_tapdt;                       /**< SP tap active state peak data */
    uint8_t   SP_tapdelta;                    /**< SP tap effective state variation peak data */
    uint8_t   SP_t_peak_tm;                   /**< Time until the SP tap peak */
    uint8_t   SP_tapwait;                     /**< SP tap the end of the operation stabilization wait time */
    uint8_t   SP_Tap_Out;                     /**< SP tap output bit(b0=SWL, b1=SWR, b2-b7=0) */

    /*=================================================================*/
    /*   SP Press Processing										   */
    /*=================================================================*/
    uint8_t   SP_press_wait_Counter;          /**< SP press for the end of the operation stability confirmation counter */
    uint8_t   SP_over_load_Counter;           /**< SP excessive load time measurement counter */

    /*=================================================================*/
    /*   SP Tap & Press integration process							   */
    /*=================================================================*/
    uint8_t   SP_zsw_wait_cnt;                /**< SP processing wait counter */

    //------------------------------------------------------------------
    // misc required
    //------------------------------------------------------------------
    uint8_t   Power_Mode;                     /**< The power mode */
    uint16_t  Big_Noise_Timer;                /**< Large noise detection timer */
    uint16_t  Middle_Noise_Timer;             /**< Medium noise detection timer */
    int8_t    scroll_count_V;                 /**< Scroll code (vertical direction) */
    int8_t    scroll_count_H;                 /**< Scroll code (horizontal direction) */
    uint16_t  Pointer_Cancel_Timer;           /**< Pointer movement cancel timer */

    //------------------------------------------------------------------
    // per axis data
    //------------------------------------------------------------------
    SPAxisData_t _Xdir;                          /**< stick pointer per axis data for X */
    SPAxisData_t _Ydir;                          /**< stick pointer per axis data for Y */

    //------------------------------------------------------------------
    // pointer to instance specific measurement info
    //------------------------------------------------------------------
    void* _pMeasInfo;                            /**< Pointer to measurement info structure */

    //------------------------------------------------------------------
    // Meas results buffer
    //------------------------------------------------------------------
    int16_t _sp_MeasValues[16];                  /**< Raw measurement arrays */

    uint16_t SP_LastButtons;					 /**< Last stick buttons */
    uint8_t SP_ZIdleCount;						 /**< z idle count */

} StickPointerData_t;

/** Stick Pointer Info */
typedef struct _StickPointerInfo_t
{
    StickPointerConfig_t* pSPConfig;            /**< The stick pointer configuration */
    StickPointerData_t* pSPData;                /**< Information describing the stick pointer */

} StickPointerInfo_t;

#pragma pack()

/**
 * API functions in DLL, these are the exported functions that the managed code (C#,etc) imports.
 * In FW, these are the stick pointer interface functions.
 *
 * @param [in,out] pSPInfo If non-null, pointer to the StickPointerInfo.
 *
 * @returns An int.
 */
STICKPOINTER_API int StickPointer_Init(StickPointerInfo_t* pSPInfo);

/**
 * Stick pointer process.
 *
 * @param [in,out] pSPInfo If non-null, pointer to the StickPointerInfo.
 * @param          xMeas   The x axis meas result.
 * @param          yMeas   The y axis meas result.
 * @param          zMeas   The z axis meas result.
 *
 * @returns An int.
 */
STICKPOINTER_API int StickPointer_Process(StickPointerInfo_t* pSPInfo, int16_t xMeas, int16_t yMeas, int16_t zMeas );

/**
 * Stick pointer is being touched.
 *
 * @param [in,out] pSPInfo If non-null, pointer to the StickPointerInfo
 *
 * @returns True if it succeeds, false if it fails.
 */
STICKPOINTER_API bool StickPointer_IsBeingTouched(StickPointerInfo_t* pSPInfo);

/**
 * Stick pointer get deltas.
 *
 * @param [in,out] pSPInfo If non-null, information describing the sp.
 * @param [in,out] pXDelta If non-null, the x coordinate delta.
 * @param [in,out] pYDelta If non-null, the y coordinate delta.
 */
STICKPOINTER_API void StickPointer_GetDeltas(StickPointerInfo_t* pSPInfo, int8_t* pXDelta, int8_t* pYDelta);

/**
 * Stick pointer clear deltas.
 *
 * @param [in,out] pSPInfo If non-null, information describing the sp.
 */
STICKPOINTER_API void StickPointer_ClearDeltas(StickPointerInfo_t* pSPInfo);

/**
 * Stick pointer set feed type.
 *
 * @param [in,out] pSPInfo If non-null, information describing the sp.
 * @param feedType the feed type to set, 0 = rel, 1+ = abs
 */
STICKPOINTER_API void StickPointer_SetFeedType_0Rel1Abs(StickPointerInfo_t* pSPInfo, uint8_t feedType);

#ifdef __cplusplus
}
#endif

#endif //__STICKPOINTERAPI_H__
