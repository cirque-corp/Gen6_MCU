/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONFIG_QUICK_MEAS_VIEW_H__
/** @cond GUARD_MACRO */
#define __CONFIG_QUICK_MEAS_VIEW_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>
#include <stdbool.h>
#include "Config.h"

/** Schema value */
#define CONFIG_QUICK_MEAS_VIEW_SCHEMA_VALUE    (2)

/** Configuration header init helper
    The value of the nonPersist structure used here is hard-coded as
    the project-provided @ref QMVDataControl structure. */
#define CONFIG_QUICK_MEAS_VIEW_INIT_HEADER() .configDataHeader = {INIT_CFG_DATA_HEADER_RO_NON_PERSIST(CfgId_QuickMeasView, 0, sizeof(Config_QuickMeasView_RO_t), CONFIG_QUICK_MEAS_VIEW_SCHEMA_VALUE, QMVDataControl)}

///** indeces for various QMV output streams */
// Ortho2D
#define QMV_preDemux            (0)    /**< Full image before processed by demux stage */
#define QMV_postDemux           (1)    /**< Full image after demux */
#define QMV_postComp            (2)    /**< Full image after compensation applied */
#define QMV_comp                (3)    /**< Full image when compensation matrix taken */
#define QMV_factoryComp         (4)    /**< Full image when compensation is saved as factory comp */
#define QMV_preContactFinding   (5)    /**< Full image before starting contact search */
#define QMV_noise               (6)    /**< Full image when noisy */
#define QMV_contacts            (7)    /**< Discovered contacts */
								
// Pad Prox						
#define QMV_PadProxMeas         (8)    /**< Raw proximity measurements */
#define QMV_PadProxCal          (9)    /**< Proximity calibration values */
#define QMV_PadProxProcessed    (10)   /**< Ordered, calibrated measurements */
								
// Grip Prox					
#define QMV_GripProxMeas        (11)   /**< Raw proximity measurements */
#define QMV_GripProxCal         (12)   /**< Proximity calibration values */
#define QMV_GripProxProcessed   (13)   /**< Ordered, calibrated measurements */
								
// Other						
#define QMV_security            (14)   /**< Security data */
#define QMV_IMUData             (15)   /**< Data from IMU */
#define QMV_NFCData             (16)   /**< Data from NFC */
#define QMV_CongruenceData      (17)   /**< Data from Congruence */
#define QMV_AnyMeasData         (18)   /**< Data from AnyMeas */
#define QMV_CompEvalData		(19)   /**< Eval Data from Comp */
#define QMV_TextData			(20)   /**< Text based data */
#define QMV_ProjectSpecific		(21)   /**< Project specific data */
#define QMV_StickPointer		(22)   /**< stick pointer data */
#define QMV_EMIRejection		(23)   /**< EMI rejection data */

// Unused
#define QMV_BatteryGuardian		(24)   /**< Battery Guardian data*/
#define QMV_RadiCal				(25)   /**< RadiCal */
#define QMV_AxisSwap			(26)   /**< AxisSwap */
#define QMV_ObjectDetect		(27)   /**< Object Detect */
#define QMV_Extraction1C		(28)   /**< Extraction 1C */
#define QMV_Profiling			(29)   /**< Profiling */
#define QMV_NoiseEval			(30)   /**< Noise Eval */
#define QMV_FilterEval			(31)   /**< Filter Eval */
#define QMV_SenseAI				(32)   /**< SenseAI */
#define QMV_RLEPostCal			(33)   /**< RLE PostCal */
#define QMV_GridData			(34)   /**< Grid Data */

#define QMV_ENABLE_BIT (0x80)		   /**< QMV enable bit */
#define QMV_ENABLED	(QMV_ENABLE_BIT)   /**< QMV enable bit enabled value */
#define QMV_DISABLED (0)			   /**< QMV enable bit disabled value */

#define QMV_TRANSPORT_BITS_MASK		(0x03) /**< mask of the QMV transport bits */
#define QMV_TRANSPORT_UARTSERIAL    (0x00) /**< bit for the QMV transport UARTSERIAL */
#define QMV_TRANSPORT_I2CSERIAL		(0x01) /**< bit for the QMV transport I2CSERIAL */
#define QMV_TRANSPORT_UNDEFINED1	(0x02) /**< bit for the QMV transport UNDEFINED1 */
#define QMV_TRANSPORT_UNDEFINED2	(0x03) /**< bit for the QMV transport UNDEFINED2 */

#define QMV_IS_ENABLED(x)	((((uint8_t*)&QMVDataControl)[x] & QMV_ENABLE_BIT) != 0)  /**< Check if a QMV stream is enabled. As argument, use the above QMV_<stream name> macros */
#define QMV_SET_ENABLE(x)	(((uint8_t*)&QMVDataControl)[x] |= QMV_ENABLE_BIT)      /**< Enable a QMV stream. As argument, use the above QMV_<stream name> macros */
#define QMV_CLEAR_ENABLE(x) (((uint8_t*)&QMVDataControl)[x] &= ~QMV_ENABLE_BIT)  /**< Disable a QMV stream. As argument, use the above QMV_<stream name> macros */

#define QMV_INFO(x)			(((uint8_t*)&QMVDataControl)[x]) /**< macro to get QMVInfo from QMVDataControl array */
#define QMV_TRANSPORT(x)	(((uint8_t*)&QMVDataControl)[x] & QMV_TRANSPORT_BITS_MASK) /**< macro to get the QMV transport from QMVDataControl array */

#pragma pack(1)
/** Quick Meas View Data Control
 *  This structure is checked at run time and determines what data is streamed out.
 *  It is not persisted.
 */
typedef struct
{
	// Ortho2D
	uint8_t preDemux;   /**< The pre demux */
	uint8_t postDemux;  /**< The post demux */
	uint8_t postComp;   /**< The post component */
	uint8_t comp;   /**< The component */
	uint8_t factoryComp;	/**< The factory component */
	uint8_t preContactFinding;  /**< The pre contact finding */
	uint8_t noise;  /**< The noise */
	uint8_t contacts;   /**< The contacts */

	// Pad Prox
	uint8_t PadProxMeas;	/**< The pad prox meas */
	uint8_t PadProxCal; /**< The pad prox calibration */
	uint8_t PadProxProcessed;   /**< The pad prox processed */

	// Grip Prox
	uint8_t GripProxMeas;   /**< The grip prox meas */
	uint8_t GripProxCal;	/**< The grip prox calibration */
	uint8_t GripProxProcessed;  /**< The grip prox processed */

	// Other
	uint8_t security;   /**< The security */
	uint8_t IMUData;	/**< Information describing the imu */
	uint8_t NFCData;	/**< Information describing the nfc */
	uint8_t CongruenceData; /**< Information describing the congruence */
	uint8_t AnyMeasData;	/**< Information describing any meas */
	uint8_t CompEvalData;   /**< Information describing the comp eval */
	uint8_t TextData;   /**< Information describing the text */
	uint8_t ProjectSpecificData;	/**< Information describing the project specific data*/
	uint8_t stickPointerData;	/**< Information describing the stick pointer data*/
	uint8_t EMIRejectionData;	/**< Information describing the EMI rejection data*/
	uint8_t BatteryGuardianData;	/**< Battery Guardian data*/
	uint8_t RadiCalData;	/**< RadiCal */
	uint8_t AxisSwapData;	/**< Axis Swap */
	uint8_t ObjectDetectData;	/**< Object Detect */
	uint8_t Extraction1CData;	/**< Extraction 1C */
	uint8_t ProfilingData;	/**< Profiling */
	uint8_t NoiseEvalData;	/**< Noise Eval */
	uint8_t FilterEvalData;	/**< Filter Eval */
	uint8_t SenseAIData;	/**< SenseAI */
	uint8_t RLEPostCal;		/**< RLE Post Cal*/
	uint8_t XYFGridData;	/**< XYF Grid Data */
	
	// Unused
	uint8_t Unused35;	/**< Unused channel */
	uint8_t Unused36;	/**< Unused channel */
	uint8_t Unused37;	/**< Unused channel */
	uint8_t Unused38;	/**< Unused channel */
	uint8_t Unused39;	/**< Unused channel */
	uint8_t Unused40;	/**< Unused channel */
	uint8_t Unused41;	/**< Unused channel */
	uint8_t Unused42;	/**< Unused channel */
	uint8_t Unused43;	/**< Unused channel */
	uint8_t Unused44;	/**< Unused channel */
	uint8_t Unused45;	/**< Unused channel */
	uint8_t Unused46;	/**< Unused channel */
	uint8_t Unused47;	/**< Unused channel */
	uint8_t Unused48;	/**< Unused channel */
	uint8_t Unused49;	/**< Unused channel */
	uint8_t Unused50;	/**< Unused channel */
	uint8_t Unused51;	/**< Unused channel */
	uint8_t Unused52;	/**< Unused channel */
	uint8_t Unused53;	/**< Unused channel */
	uint8_t Unused54;	/**< Unused channel */
	uint8_t Unused55;	/**< Unused channel */
	uint8_t Unused56;	/**< Unused channel */
	uint8_t Unused57;	/**< Unused channel */
	uint8_t Unused58;	/**< Unused channel */
	uint8_t Unused59;	/**< Unused channel */
	uint8_t Unused60;	/**< Unused channel */
	uint8_t Unused61;	/**< Unused channel */
	uint8_t Unused62;	/**< Unused channel */
	uint8_t Unused63;	/**< Unused channel */

} Config_QuickMeasView_NonPersist_t;

/** Const data pertaining to a set of Quick Meas View settings */
typedef struct {
    ConfigDataHeader_t  configDataHeader;   /**< Header */
} Config_QuickMeasView_RO_t;
#pragma pack()
#include "Utils.h"
CHECK_STRUCT_ALIGNMENT(Config_QuickMeasView_RO_t, 4); /**< config must be aligned to 32-bit boundary */
CHECK_STRUCT_ALIGNMENT(Config_QuickMeasView_NonPersist_t, 4); /**< config must be aligned to 32-bit boundary */



/** Project-defined structure to control the output of Quick Meas View data */
extern Config_QuickMeasView_NonPersist_t  QMVDataControl;

#endif //__CONFIG_QUICK_MEAS_VIEW_H__


#ifdef __cplusplus
}
#endif
