/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PLUGIN_FRAME_GRABBER_H__
/** @cond GUARD_MACRO */
#define __PLUGIN_FRAME_GRABBER_H__ /**< Guard macro */
/** @endcond */

#include "Plugin.h"

/** A helper macro to convert the @ref PluginHandle of the @ref Plugin_FrameGrabber plugin to the context structure for that plugin */
#define FRAME_GRABBER__PLUGIN_TO_CONTEXT(pluginHandle) (Plugin_FrameGrabberContext_t*)(pluginHandle)

/** Command bitmasks */
typedef enum {
    FrameGrab_PreDemux      = (1 << 0), /**< Command to retrieve a PreDemux frame. Mutually exclusive with other frame types. */
    FrameGrab_PreComp       = (1 << 1), /**< Command to retrieve a PreComp frame. Mutually exclusive with other frame types. */
    FrameGrab_PostComp      = (1 << 2), /**< Command to retrieve a PostComp frame. Mutually exclusive with other frame types. */
    FrameGrab_TypesMask     = 0x07,     /**< A bit mask covering all frame types */

    FrameGrab_FrameDone     = (1 << 5), /**< Captured frame can be returned to frame pool */
    FrameGrab_FrameReady    = (1 << 6), /**< Signal that a frame is ready to be read. */
    FrameGrab_Persistent    = (1 << 7)  /**< Command to not clear frame request once retrieved. */
} Plugin_FrameGrabberCommands_t;

/** Context structure used by the Frame Grabber plugin */
typedef struct {
    uint8_t command;        /**< Bitmasks representing awaiting commands. Use @ref Plugin_FrameGrabberCommands_t values as bitmasks. */
    uint8_t frameStage;     /**< Tracks which frame is currently being processed. Use the frame types from @ref Plugin_FrameGrabberCommands_t */

    osPoolId                dataPool;   /**< Memory pool to use for getting dataBuffer */
    uint8_t                 *dataBuffer;/**< A buffer to be used by frame grabber to copy into */
} Plugin_FrameGrabberContext_t;

/** Function set for Frame Grabber plugin */
extern const Plugin_Functions_t   Plugin_FrameGrabber;

/** Init function to be used instead of the one in @ref Plugin_FrameGrabber
 *  @param memoryToUse User-allocated memory to use as context structure.
 *  @returns Null for error, success otherwise.
 */
PluginHandle Plugin_FrameGrabber_Init(Plugin_FrameGrabberContext_t *memoryToUse);

/** Process the frame grabber state machine. This should be called when a
 *  frame buffer is most likely to be available to request. Also, this can't
 *  be called in between calls to FrameProcess since it will reset the
 *  @ref Plugin_FrameGrabberContext_t.frameStage member when called.
 *  @param context The context of the FrameGrabber plugin. @note The macro @ref FRAME_GRABBER__PLUGIN_TO_CONTEXT can be used
 *      here to convert from @ref PluginHandle to @ref Plugin_FrameGrabberContext_t
 */
void FrameGrabber_Process(Plugin_FrameGrabberContext_t *context);

#endif //__PLUGIN_FRAME_GRABBER_H__


#ifdef __cplusplus
}
#endif
