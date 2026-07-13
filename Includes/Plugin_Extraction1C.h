/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PLUGIN_EXTRACTION_1C_H__
/** @cond GUARD_MACRO */
#define __PLUGIN_EXTRACTION_1C_H__ /**< Guard macro */
/** @endcond */

#include "Plugin.h"
//#include "Config_Extraction1C.h"
#include "Extraction1C/Extraction_1C.h"

/** Information about the extraction 1c. */
#pragma pack(1)
typedef struct Extraction1CInfo
{
    Extraction1C_SourceInfo SourceInfo; /**< Information describing the source */
    Extraction1C_ResultInfo ResultInfo; /**< Information describing the result */

} Extraction1CInfo;
#pragma pack()

/** Function set for single contact extraction plugin */
extern const Plugin_Functions_t Plugin_Extraction1C;

#endif //__PLUGIN_EXTRACTION_1C_H__


#ifdef __cplusplus
}
#endif
