#ifndef __BL_INTERFACE_H_INCL__
#define __BL_INTERFACE_H_INCL__

// (c) Cirque, 2014

#include <stdint.h>
#include <stdbool.h>
#include "NV_err.h"
#include "BL_status.h"

typedef void (*BL_ISR_type)( void );

typedef enum
{
    vector_table_in_ROM,
    vector_table_in_RAM
} vector_table_location_type;

typedef struct
{
    void const *addr_physical;
    uint16_t    size_bytes;
} NV_sec_info;

typedef struct
{
    // the boot loader version
    uint16_t version;

    // the number of application sectors
    uint16_t n_app_sectors;

    // the boot loader status
    BL_status stat;

    // return the sector info for a given sector
    //
    //   parameters:
    //      uint16_t      - the sector number
    //      NV_sec_info * - pointer to the sector info
    //
    NV_err (*NV_get_sec_info)(uint16_t, NV_sec_info*);

    // erase the specified sector
    //
    //   parameters:
    //      uint16_t - the sector number
    //
    NV_err (*NV_sector_erase)(uint16_t);

    // write to the specified sector
    // 
    //   parameters:
    //      uint16_t     - the specfied sector
    //      uint16_t     - the offset within the sector (must be 2 or 4 byte aligned)
    //      void const * - pointer to data to write
    //      uint16_t     - number of bytes to write (must be even) 
    //
    NV_err (*NV_sector_write)(uint16_t, uint16_t, void const *, uint16_t);

    // this function will give control to the bootloader
    //   warning: this function does NOT return
    //
    void (*enter_bootloader)( void );

    // this function will relocate the vector table
    //    if the target does not support vector table
    //    relocation, this pointer will be null and
    //    ISR_register (see below) must be used instead.
    //
    //   parameters:
    //      vector_table_location_type - vector_table_in_ROM or vector_table_in_RAM
    //      uint32_t - the address of the table
    //
    int (*relocate_vector_table)( vector_table_location_type, uint32_t );

    // this function will register an ISR callback function
    // note: this function should NOT save and restore the
    // interrupt context as that is handled in the boot-loader
    // 
    //   parameters:
    //      int         - the vector number
    //      BL_type_ISR - a function pointer to the ISR
    //
    void (*ISR_register)( int, BL_ISR_type );

    // this function will reset the processor
    void (*reset)( void );

    // this function calculates the Fletcher32 checksum
    uint32_t (*chksum32)(void const *, uint32_t);

} BL_interface;


typedef void(*BL_GetInterface_fn)(BL_interface *);

#if (SECURE_BL_MODE == 1)
extern uint8_t BL_LastErr;
#else
/** 
 * This function, typically called by the application layer, 
 * gets the appropriate functions pointers to call into the 
 * boot loader code. 
 * 
 * @param none
 */
bool BL_connect( void );

/** 
 * This function, typically called by the application layer, 
 * returns the current struct with the appropriate functions
 * pointers to call into the boot loader code.
 * 
 * @return Pointer to a struct of type BL_interface
 */
BL_interface* BL_GetInterface(void);
#endif // (SECURE_BL_MODE == 1)

#endif // __BL_INTERFACE_H_INCL__

