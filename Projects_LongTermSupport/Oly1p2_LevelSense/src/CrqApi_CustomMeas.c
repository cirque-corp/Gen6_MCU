#include "CrqApi_CustomMeas.h"

#define SVN_WORKING_COPY_IS_DIRTY (0x80000000)
#define SVN_BRANCH                (0x40000000)

// Converts the firmware rev bytes into a more useful struct
void CrqApi_CustomMeas_FirmwareRevBytes_To_FirmwareRevInfo(uint8_t * bytes, firmwareRevInfo_t * firmwareRevInfo)
{
    uint32_t temp = (bytes[3] << 24) | (bytes[2] << 16) | (bytes[1] << 8) | (bytes[0] << 0); 

    firmwareRevInfo->RevisionRegister = temp;
    firmwareRevInfo->SvnRevision = temp & ~(SVN_WORKING_COPY_IS_DIRTY | SVN_BRANCH);
    firmwareRevInfo->IsDirty = (temp & SVN_WORKING_COPY_IS_DIRTY) == 0 ? false : true;
    firmwareRevInfo->IsBranch = (temp & SVN_BRANCH) == 0 ? false : true;
}