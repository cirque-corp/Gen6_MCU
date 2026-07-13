#ifndef __PLUGIN_LEGACY_XYF_PRIVATE_H__
#define __PLUGIN_LEGACY_XYF_PRIVATE_H__

// GRID_INIT_SIZE is specified within a C file, not from project settings.
#if (GRID_INIT_SIZE == 64)
#define Grid_t uint64_t
#elif (GRID_INIT_SIZE == 32)
#define Grid_t uint32_t
#elif (GRID_INIT_SIZE == 16)
#define Grid_t uint16_t
#elif (GRID_INIT_SIZE == 8)
#define Grid_t uint8_t
#else
#error GRID_INIT_SIZE Must be set to 64, 32, 16, or 8
#endif

#if (XYF_CENTER_PALM_MASK_ON_GRID == 1) || (XYF_UNPLUGGED_SIGNAL_ALGORITHM == 1) || (XYF_COMBINE_SURROUNDED_CONTACTS == 1)
static size_t GridCountBits( Grid_t grid );
#endif

#if (XYF_FDOWN_PARALLEL_LOOP_OPTIMIZATIONS == 1)
static int8_t GridGetLeastSetBit(Grid_t grid);
#endif

#endif //__PLUGIN_LEGACY_XYF_PRIVATE_H__
