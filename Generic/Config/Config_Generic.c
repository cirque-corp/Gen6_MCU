#include "Config.h"
#include "Utils.h"
#include "CRQ_PersistentStorageApi.h"
#include "PersistentStorage_Config.h"
#include <string.h>

static osStatus ProcessConfigRead(uint32_t addr, const ConfigDataHeader_t *cfgData, uint16_t requestedLength, uint8_t *response, uint16_t *responseLength);
static osStatus ProcessConfigWrite(uint32_t addr, const ConfigDataHeader_t *cfgData, const uint8_t *writeData, uint16_t writeDataLength);

static const ConfigSetHeader_t *ReadOnlySetHeader = NULL;
static ConfigSetHeader_t *ReadWriteRAMSetHeader = NULL;
static const ConfigSetHeader_t *ReadWriteDefaultsSetHeader = NULL;
static uint8_t *SysInfoCmd = NULL;
static RWRamNotifyCallback RWRamWriteNotifyCallback = NULL;
static void* pRWRamWriteNotifyCallbackContext = NULL;

osStatus Config_Initialize( const ConfigSetHeader_t *readOnlySetHeader, ConfigSetHeader_t *GlobalRWSetHeader, const ConfigSetHeader_t *FactorySetHeader, const Config_SysInfo_RO_t *sysInfoRO )
{
    if ((readOnlySetHeader != NULL) &&
        (readOnlySetHeader->signature == CONFIG_READ_ONLY_SET_SIGNATURE))
    {
        ReadOnlySetHeader = readOnlySetHeader;
        ReadWriteRAMSetHeader = GlobalRWSetHeader;
        ReadWriteDefaultsSetHeader = FactorySetHeader;
        if ( sysInfoRO != NULL )
        {
            SysInfoCmd = & ( ( ( Config_SysInfo_NonPersist_t* ) sysInfoRO->configDataHeader.nonPersistData )->command );
        }
        
#if (CONFIG_CAN_PERSIST == 0)
        // Remove saved config in PersistentStorage, if any.
        Cirque_PersistentStorageApi->Set( CONFIG_SIGNATURE, NULL, 0, NULL, 0 );
#endif

#if (CONFIG_CAN_PERSIST == 1)
        if ( !Config_Restore() )
#endif
        {
            Config_RestoreFactorySettings();
        }
        return osOK;
    }

    return osErrorParameter;
}

osStatus Config_Initialize__No_RW_Restore( const ConfigSetHeader_t *readOnlySetHeader, ConfigSetHeader_t *GlobalRWSetHeader, const ConfigSetHeader_t *FactorySetHeader, const Config_SysInfo_RO_t *sysInfoRO )
{
    if ((readOnlySetHeader != NULL) &&
        (readOnlySetHeader->signature == CONFIG_READ_ONLY_SET_SIGNATURE))
    {
        ReadOnlySetHeader = readOnlySetHeader;
        ReadWriteRAMSetHeader = GlobalRWSetHeader;
        ReadWriteDefaultsSetHeader = FactorySetHeader;
        if ( sysInfoRO != NULL )
        {
            SysInfoCmd = & ( ( ( Config_SysInfo_NonPersist_t* ) sysInfoRO->configDataHeader.nonPersistData )->command );
        }
        return osOK;
    }

    return osErrorParameter;
}


const ConfigDataHeader_t * Config_GetDataHeader(uint32_t address)
{
    const ConfigSetHeader_t *setHeader = ReadOnlySetHeader;
    uint32_t                baseAddress = address & 0xFFFFF000;

    if (setHeader != NULL)
    {
        const ConfigDataHeader_t    *configHeader = (ConfigDataHeader_t*)(((uint32_t)setHeader) + sizeof(*setHeader));
        uint32_t                    maxAddress = ((uint32_t)setHeader) + setHeader->length;

        for (;((uint32_t)configHeader) < maxAddress; configHeader = (ConfigDataHeader_t*)((uint32_t)configHeader + configHeader->header.s.length16) )
        {
            if (configHeader->header.s.length16 == 0) break;    // Header is uninitialized. Exit with NULL.

            if (configHeader->header.baseAddress == baseAddress)
            {
                return configHeader;
            }
        }
    }

    return NULL;
}

static bool CopyConfigSettings( const ConfigSetHeader_t *source, ConfigSetHeader_t *destination )
{
    if ( ( source != NULL ) && ( destination != NULL ) )
    {
        memcpy( destination, source, source->length );
        return true;
    }

    return false;
}

#if (CONFIG_CAN_PERSIST == 1)
bool Config_Save( void )
{
    if ( ReadWriteRAMSetHeader != NULL )
    {
        CRQ_PersistStatus_t status = Cirque_PersistentStorageApi->Set( CONFIG_SIGNATURE, NULL, 0, ( uint8_t * ) ReadWriteRAMSetHeader, ReadWriteRAMSetHeader->length );
        return ( status == CRQ_PersistOK ) ? true : false;
    }
    
    return false;
}
bool Config_Restore( void )
{
    if ( ReadWriteRAMSetHeader != NULL )
    {
        ConfigSetHeader_t *savedRWData = ( ConfigSetHeader_t* ) Cirque_PersistentStorageApi->Get( CONFIG_SIGNATURE );

        return CopyConfigSettings( savedRWData, ReadWriteRAMSetHeader );
    }
    return false;
}
#endif // DISABLE_CONFIG_SAVE

bool Config_RestoreFactorySettings( void )
{
    if ( ( ReadWriteRAMSetHeader != NULL ) && ( ReadWriteDefaultsSetHeader != NULL ) )
    {
        return CopyConfigSettings( ReadWriteDefaultsSetHeader, ReadWriteRAMSetHeader );
    }
    return false;
}

void Config_ProcessCommands( void )
{
    uint8_t cmd = *SysInfoCmd;

#if (CONFIG_CAN_PERSIST == 1)
    if ( cmd & SysCmd_SaveConfig )
    {
        if ( false == Config_Save() )
        {
            cmd |= SysCmd_Error;
        }
    }
    if ( cmd & SysCmd_RestoreConfig )
    {
        if ( false == Config_Restore() )
        {
            cmd |= SysCmd_Error;
        }
    }
#endif // DISABLE_CONFIG_SAVE
    if ( cmd & SysCmd_RestoreFactoryConfig )
    {
        if ( false == Config_RestoreFactorySettings() )
        {
            cmd |= SysCmd_Error;
        }
    }

    cmd &= (uint8_t)(~( SysCmd_SaveConfig | SysCmd_RestoreConfig | SysCmd_RestoreFactoryConfig ));

    *SysInfoCmd = cmd;
}

osStatus Config_ExtAccessTopLevelHandler(
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    uint8_t             *data,
    uint16_t            size,
    CRQ_HidData_t       *responseData
    )
{
    uint32_t                    addr;
    ExtAccessHeader_t           *header = (ExtAccessHeader_t*)data;
    const ConfigDataHeader_t    *cfgData;
    uint16_t                    requestedLength;
    uint8_t const               *dataPtr;
    (void)sensor;


    if (((requestType != HID_Req_GetReport) && (requestType != HID_Req_SetReport)) ||
        (header == NULL) ||
        (size < sizeof(*header)) ||
        ((requestType == HID_Req_GetReport) && ((responseData == NULL) || (responseData->validCount == 0)))
        )
    {
        return osErrorParameter;
    }

    LE_get_u32((uint8_t*)&header->address, &addr);
    dataPtr = LE_get_u16((uint8_t*)&header->length, &requestedLength);

    cfgData = Config_GetDataHeader(addr);
    if (cfgData != NULL)
    {
        if (requestType == HID_Req_GetReport)
        {
            return ProcessConfigRead(addr, cfgData, requestedLength, responseData->data[0], &responseData->lengths[0]);
        }
        else
        {
            return ProcessConfigWrite(addr, cfgData, dataPtr, requestedLength);
        }
    }

    return osErrorValue;
}

static osStatus ProcessConfigRead(uint32_t addr, const ConfigDataHeader_t *cfgData, uint16_t requestedLength, uint8_t *response, uint16_t *responseLength)
{
    uint16_t                    offset = (uint16_t)addr & Config_AvailableMemorySpaceMask, availableLength, remainingLength;
    uint8_t                     *dataArray;
    uint8_t                     *dataPtr;
    ExtAccessStandardHeader_t   fullResponseHeader;

    switch (addr & Config_MemorySpaceMask)
    {
    case Config_RWMemorySpace:
        // Determine total length of data available for read-write data: Size of header + Read-write data
        availableLength = (uint16_t)(sizeof(cfgData->header) + cfgData->rwLength);
        dataArray = (uint8_t*)cfgData->rwData;
        break;

    case Config_NonPersistMemorySpace:
        // Determine total length of data available for non-persistent data: Size of header + nonPersist data
        availableLength = (uint16_t)(sizeof(cfgData->header) + cfgData->nonPersistLength);
        dataArray = (uint8_t*)cfgData->nonPersistData;
        break;

    case Config_ROMemorySpace:
        // Determine total length of data available for read-only data: Size of header + Read-only data
        availableLength = (uint16_t)(sizeof(cfgData->header) +
            (cfgData->header.s.length16 - sizeof(*cfgData)));
        dataArray = ((uint8_t*)(cfgData + 1));
        break;

    default:
        *responseLength = 0;
        return osOK;
    }

    // Check if offset is beyond data limit
    if (offset >= availableLength)
    {
        *responseLength = 0;
        return osOK;
    }


    *responseLength = (*responseLength < requestedLength) ? *responseLength : requestedLength;
    *responseLength = (*responseLength < availableLength - offset) ? *responseLength : (uint16_t)(availableLength - offset);

    remainingLength = *responseLength;

    dataPtr = (uint8_t*)&fullResponseHeader;
    dataPtr = LE_set_u32(dataPtr, addr & ~((uint32_t)Config_AvailableMemorySpaceMask));
    dataPtr = LE_set_u16(dataPtr, availableLength);
    dataPtr = LE_set_u16(dataPtr, (uint16_t)(cfgData->header.s.schema));

    dataPtr = response;

    if (offset < sizeof(fullResponseHeader))
    {
        if (remainingLength < sizeof(fullResponseHeader) - offset)
        {
            memcpy(response, ((uint8_t*)&fullResponseHeader) + offset, remainingLength);
            response += remainingLength;
            remainingLength = 0;
        }
        else
        {
            memcpy(response, ((uint8_t*)&fullResponseHeader) + offset, sizeof(fullResponseHeader) - offset);
            response += sizeof(fullResponseHeader) - offset;
            remainingLength -= (uint16_t)(sizeof(fullResponseHeader) - offset);
        }

        // Set offset to the end of the header
        offset = sizeof(fullResponseHeader);
    }


    if (remainingLength != 0)
    {
        // Strip off the size of the header to get the offset into the data array
        offset = (uint16_t)(offset - sizeof(fullResponseHeader));

        memcpy(response, dataArray + offset, remainingLength);
    }

    return osOK;
}

static osStatus ProcessConfigWrite(uint32_t addr, const ConfigDataHeader_t *cfgData, const uint8_t *writeData, uint16_t writeDataLength)
{
    uint16_t    offset = (uint16_t)addr & Config_AvailableMemorySpaceMask;
    uint16_t    configLength;
    uint8_t     *configData;

    // Cannot write to read-only address
    switch (addr & Config_MemorySpaceMask)
    {
    case Config_RWMemorySpace:
        configLength = (uint16_t)cfgData->rwLength;
        configData = cfgData->rwData;
        break;

    case Config_NonPersistMemorySpace:
        configLength = (uint16_t)cfgData->nonPersistLength;
        configData = cfgData->nonPersistData;
        break;

    default:
        return osErrorParameter;
    }

    // Check if address is within the header
    if (offset < sizeof(ExtAccessStandardHeader_t))
    {
        if (writeDataLength >= (sizeof(ExtAccessStandardHeader_t) - offset))
        {
            writeDataLength -= (uint16_t)(sizeof(ExtAccessStandardHeader_t) - offset);
            writeData += sizeof(ExtAccessStandardHeader_t) - offset;
        }
        else
        {
            writeDataLength = 0;
        }
        offset = sizeof(ExtAccessStandardHeader_t);
    }

    // Subtract off the size of the standard header in order to get
    // the data offset into the RW data array.
    offset = (uint16_t)(offset - sizeof(ExtAccessStandardHeader_t));

    if ((writeDataLength > 0) &&
        (offset < configLength))
    {
        // Determine maximum write length
        writeDataLength = ((offset + writeDataLength) > configLength) ? (uint16_t)(configLength - offset) : writeDataLength;

        memcpy((uint8_t*)configData + offset, writeData, writeDataLength);
    }

    // call RW RAM notification callback if valid
    if((addr & Config_MemorySpaceMask) == Config_RWMemorySpace &&
    	RWRamWriteNotifyCallback != NULL)
    {
    	RWRamWriteNotifyCallback(pRWRamWriteNotifyCallbackContext, addr, writeDataLength);
    }

    return osOK;
}

void Config_SetRWRamWriteNotify( RWRamNotifyCallback NotifyCallback, void* pNotifyCallbackContext )
{
	RWRamWriteNotifyCallback = NotifyCallback;
	pRWRamWriteNotifyCallbackContext = pNotifyCallbackContext;
}
