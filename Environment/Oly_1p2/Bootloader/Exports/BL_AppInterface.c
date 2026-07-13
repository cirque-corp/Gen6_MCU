#include "BL_interface.h"

static BL_interface BLI;
extern BL_GetInterface_fn BL_PersistRAM_Interface_Start;

bool BL_connect(void)
{
    if (BL_PersistRAM_Interface_Start)
    {
    	BL_PersistRAM_Interface_Start(&BLI);
        return(true);
    }

    return(false);
}

BL_interface* BL_GetInterface(void)
{
    return(&BLI);
}

