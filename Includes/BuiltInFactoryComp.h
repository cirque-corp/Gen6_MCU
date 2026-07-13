/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __BUILT_IN_FACTORY_COMP_H__
/** @cond GUARD_MACRO */
#define __BUILT_IN_FACTORY_COMP_H__  /**< Guard macro */
/** @endcond */

#include <stdint.h>

#if (ALL_IN_ONE_COMPILE == 1)
    #include "ProjectConfig.h"
#else
    #if (REAL_HW == 0) // Define for testing
        #define DIMENSION_IMAGE_X 24 /**< Number of drives to use for virtual setups */
        #define DIMENSION_IMAGE_Y 16 /**< Number of senses to use for virtual setups */
    #else
        //#error BuiltInFactoryComp requires project-specific values and needs to be built with ALL_IN_ONE_COMPILE set.
    /** Disable Default Factory Comp if we don't have DRIVE and SENSE count information */
		#define DEFAULT_FACTORY_COMP 0
    #endif
#endif

#if !defined(DEFAULT_FACTORY_COMP)
#define DEFAULT_FACTORY_COMP 1  /**< Set Default Factory Comp to be on if not otherwise defined */
#endif

#include "Utils.h"
#include "cmsis_os.h"
#include "MeasResultDescriptor.h"

/** The type of FactoryComp */
typedef enum FactoryCompType_t
{
    FactoryComp_None,
    FactoryComp_PersistStore,
    FactoryComp_BuiltIn,
} FactoryCompType_t;

#if (DEFAULT_FACTORY_COMP == 1)
    /** A project-provided array to represent the FactoryComp
     *  that should be recorded to PersistentStorage if there
     *  isn't one there already.
     *  @note To help ensure a correct size and all data is in
     *  the array, define it with no array size and followed by
     *  the compile-time size check macro @ref CHECK_STRUCT_SIZE
     *  e.g. const int16_t Project_BuiltInFactoryCompImage[] = {...};
     *  CHECK_STRUCT_SIZE( Project_BuiltInFactoryCompImage, ( DIMENSION_IMAGE_X * DIMENSION_IMAGE_Y * sizeof( int16_t ) ) );
     */
#if (DEFAULT_FACTORY_COMP_MAKE_REPLACEABLE == 1)
	extern const MeasResultDescriptor_t Project_BuiltInFactoryCompImage;
#else
    extern const int16_t Project_BuiltInFactoryCompImage[DIMENSION_IMAGE_X * DIMENSION_IMAGE_Y];
#endif

    /** Initialize the built-in factory comp. If there is already a
     *  FactoryComp in persistent storage, this will simply return.
     */
    void BuiltInFactoryComp_Init( void );
#endif // (DEFAULT_FACTORY_COMP)

    /** Get a pointer to the currently active Factory Comp
     *  @return NULL if there is no factory comp, otherwise a pointer to a MeasResultDescriptor_t
     *          representing the factory comp.
     */
    const MeasResultDescriptor_t * GetFactoryComp(void);

    /** Set a new Factory Comp value
     * @param desc A pointer to a MeasResultDescriptor
     * @param descSize The number of bytes pointed to by desc
     * @param image A pointer to the image to serve as Factory Comp
     * @param imageSize The number of bytes pointed to by image.
     * @return osOK if successful, otherwise error.
     */
    osStatus SetFactoryComp(const MeasResultDescriptor_t *desc, size_t descSize, const int16_t *image, size_t imageSize);

    /** Deletes Factory Comp from persistent storage, if any.
     * @return osOK if successful, otherwise error.
     */
    osStatus DeleteFactoryComp(void);

    /** Get the source of the active factory comp
     *  @return Active source of FactoryComp image, if any.
     */
    FactoryCompType_t GetFactoryCompType(void);

#endif //__BUILT_IN_FACTORY_COMP_H__
#ifdef __cplusplus
}
#endif
