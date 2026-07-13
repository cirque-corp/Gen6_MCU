#include "HidHandler_Sha256.h"

#include "Config.h"
#include "Utils.h"
#include <string.h>

typedef void( *FuncStatus_t )( HidHandler_Sha256Status_t );
typedef bool( *FuncData_t )( uint8_t*, uint16_t );
typedef void( *FuncVoid_t )( );


static osStatus SHA256Handler( CRQ_HID_t handle, Sensor_t* sensor, Hid_RequestType_t requestType, CRQ_HidData_t *hidData );

static bool InitRequest( uint8_t* dataPtr, uint16_t dataByteSize );
static void ClearRequest( void );
static void SetReport( HidHandler_Sha256Status_t status );

void SHA256Hash( const uint8_t* targetPtr, const int32_t targetByteSize, uint8_t hashOut[] );
void SHA256HashHmac( const uint8_t* keyPtr, const int32_t keyByteSize, const uint8_t* targetPtr, const int32_t targetByteSize, uint8_t hashOut[] );

static void ComputeSHA256Hash( const uint8_t* keyPtr, const uint8_t* targetPtr, const int32_t targetByteSize, uint8_t hashOut[] );
static void ComputeBlockHash( const uint8_t* targetPtr, uint32_t hashOut[] );


const HidHandler_IdHandlerPair_t HidHandler_Sha256 =
{
    .id = HID_Rep_ID_SHA256,
    .Handler = SHA256Handler,
};


#pragma pack(1)

static struct
{
    uint8_t data[HIDHANDLER_SHA256_SETREPORTDATA_BYTESIZE_MAX];
    uint16_t dataByteSize;

    uint8_t* hmacKeyPtr;
    uint16_t hmacKeyByteSize;
    uint8_t* targetPtr;
    uint16_t targetByteSize;

    bool    isReady;

    const FuncData_t Init;
    const FuncVoid_t Clear;
} 
Request =
{
    .Init = InitRequest,
    .Clear = ClearRequest,
};

struct
{
    HIDHandler_SHA256GetReportData_t data;

    const FuncStatus_t Set;
} 
Report =
{
    .data.byteSize = sizeof( HIDHandler_SHA256GetReportData_t ),
    .data.byteSize_MSB = 0x00,
    .data.id = HID_Rep_ID_SHA256,

    .Set = SetReport,
};

#pragma pack( )


void HIDHandler_SHA256Init(void)
{
    Request.Clear( );
    Report.Set( SHA256_StatusIdle );
}

void HIDHandler_SHA256Run(void)
{
    if ( Request.isReady )
    {
        if ( Request.hmacKeyPtr == NULL || Request.hmacKeyByteSize <= 0 )
        {
            SHA256Hash( Request.targetPtr, Request.targetByteSize, Report.data.hash );
        }
        else
        {
            SHA256HashHmac( Request.hmacKeyPtr, Request.hmacKeyByteSize, Request.targetPtr, Request.targetByteSize, Report.data.hash );
        }

        Request.Clear( );
        Report.Set( SHA256_StatusDone );
    }
}

static osStatus SHA256Handler( CRQ_HID_t handle, Sensor_t* sensor, Hid_RequestType_t requestType, CRQ_HidData_t *hidData )
{
    (void)handle;
    (void)sensor;

    if ( requestType == HID_Req_SetReport )
    {
        if ( Report.data.status == SHA256_StatusBusy )
        {
            return osErrorParameter;
        }

        Report.Set( SHA256_StatusBusy );

        if ( ( hidData == NULL )
             || ( hidData->validCount == 0)
             || ( hidData->data[0] == NULL )
             || ( hidData->lengths[0] <= 0 || hidData->lengths[0] > HIDHANDLER_SHA256_SETREPORTDATA_BYTESIZE_MAX + 1 )
             || ( Request.Init( hidData->data[0], hidData->lengths[0] ) == false ) )
        {
            Request.Clear( );
            Report.Set( SHA256_StatusError );
            return osErrorParameter;
        }
    }
    else if ( requestType == HID_Req_GetReport )
    {
        if ( hidData == NULL )
        {
            return osErrorParameter;
        }

        hidData->validCount = 1;
        hidData->data[0] = (uint8_t*)&Report.data;
        hidData->lengths[0] = (uint16_t)Report.data.byteSize;
    }
    else
    {
        return osErrorParameter;
    }

    return osOK;
}

static bool InitRequest( uint8_t* dataPtr, uint16_t dataByteSize )
{
    HIDHandler_SHA256SetReportData_t* dataStructPtr = (HIDHandler_SHA256SetReportData_t*)dataPtr;

    bool requestDataEmpty = true;
    for ( uint8_t i = 0; i < dataByteSize - 1; i++ )
    {
        Request.data[i] = dataStructPtr->data[i];
        requestDataEmpty = requestDataEmpty && ( Request.data[i] == 0 );
    }
    Request.dataByteSize = requestDataEmpty ? 0 : dataByteSize - 1;

    switch ( dataStructPtr->target )
    {
        case SHA256_TargetData:

            if ( Request.dataByteSize <= 0 )
            {
                return false;
            }

            Request.targetPtr = Request.data;
            Request.targetByteSize = Request.dataByteSize;
            break;

        case SHA256_TargetBootLoader:

            if ( Request.dataByteSize > 0 )
            {
                Request.hmacKeyPtr = Request.data;
                Request.hmacKeyByteSize = Request.dataByteSize;
            }

            Request.targetPtr = (uint8_t*)CirqueSettings.bootloaderStartAddress;
            Request.targetByteSize = (uint16_t)CirqueSettings.bootloaderByteSize;
            break;

        case SHA256_TargetFirmware:

            if ( Request.dataByteSize > 0 )
            {
                Request.hmacKeyPtr = Request.data;
                Request.hmacKeyByteSize = Request.dataByteSize;
            }

            Request.targetPtr = (uint8_t*)CirqueSettings.firmwareStartAddress;
            Request.targetByteSize = (uint16_t)CirqueSettings.firmwareByteSize;
            break;

        case SHA256_TargetBootLoaderFirmware:

            if ( Request.dataByteSize > 0 )
            {
                Request.hmacKeyPtr = Request.data;
                Request.hmacKeyByteSize = Request.dataByteSize;
            }

            Request.targetPtr = (uint8_t*)CirqueSettings.bootloaderStartAddress;
            Request.targetByteSize = (uint16_t)(CirqueSettings.bootloaderByteSize + CirqueSettings.bootloaderHeaderByteSize + CirqueSettings.firmwareByteSize);
            break;

        case SHA256_TargetAddressByteSize:

            if ( Request.dataByteSize <= 0 )
            {
                return false;
            }

            Request.targetPtr = (uint8_t*)Endian_FromLittle( dataStructPtr->address );
            Request.targetByteSize = (uint16_t)Endian_FromLittle( dataStructPtr->byteSize );

            if ( ( (uint32_t)Request.targetPtr < CirqueSettings.bootloaderStartAddress )
                 || ( ( (uint32_t)Request.targetPtr + Request.targetByteSize ) > CirqueSettings.flashByteSizeMax ) )
            {
                return false;
            }

            break;

        default:

            return false;
    }

    Request.isReady = true;
    return true;
}

static void ClearRequest(void)
{
    Request.dataByteSize = 0;
    Request.hmacKeyPtr = NULL;
    Request.hmacKeyByteSize = 0;
    Request.targetPtr = NULL;
    Request.targetByteSize = 0;
    Request.isReady = false;
}

static void SetReport( HidHandler_Sha256Status_t status )
{
    Report.data.status = status;

    if ( Report.data.status != SHA256_StatusDone )
    {
        memset( Report.data.hash, 0, sizeof( Report.data.hash ) );
    }
}

// Adapted from the Weigt C implementation
// see http://eigenmath.sourceforge.net/SHA256_Hash.c
//
// This implementation complies with fips-180-4 specification
// see http://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.180-4.pdf

#define HASH_BYTESIZE      HIDHANDLER_SHA256_HASH_BYTESIZE
#define HASH_WORDSIZE      HIDHANDLER_SHA256_HASH_BYTESIZE / sizeof( uint32_t )

#define BLOCK_BYTESIZE     64
#define KEY_BYTESIZE_MAX   64

void SHA256Hash( const uint8_t* targetPtr, const int32_t targetByteSize, uint8_t hashOut[] )
{
    ComputeSHA256Hash( NULL, targetPtr, targetByteSize, hashOut );
}

void SHA256HashHmac( const uint8_t* keyPtr, const int32_t keyByteSize, const uint8_t* targetPtr, const int32_t targetByteSize, uint8_t hashOut[] )
{
    uint8_t paddedKey[KEY_BYTESIZE_MAX];

    // keys longer than 64 are hashed

    if ( keyByteSize > KEY_BYTESIZE_MAX )
    {
        ComputeSHA256Hash( NULL, keyPtr, keyByteSize, paddedKey );
        memset( paddedKey + HASH_BYTESIZE, 0, KEY_BYTESIZE_MAX - HASH_BYTESIZE );
    }
    else
    {
        memcpy( paddedKey, keyPtr, (uint32_t)keyByteSize );
        memset( paddedKey + keyByteSize, 0, (uint32_t)(KEY_BYTESIZE_MAX - keyByteSize) );
    }

    // xor ipad

    for ( uint32_t i = 0; i < KEY_BYTESIZE_MAX; i++ )
    {
        paddedKey[i] ^= 0x36;
    }

    // hash
    uint8_t hash[HASH_BYTESIZE];

    ComputeSHA256Hash( paddedKey, targetPtr, targetByteSize, hash );

    // xor opad

    for ( uint32_t i = 0; i < KEY_BYTESIZE_MAX; i++ )
    {
        paddedKey[i] ^= 0x36 ^ 0x5c;
    }

    // hash

    ComputeSHA256Hash( paddedKey, hash, HASH_BYTESIZE, hashOut );
}

static void ComputeSHA256Hash( const uint8_t* keyPtr, const uint8_t* targetPtr, const int32_t targetByteSize, uint8_t hashOut[] )
{
    uint8_t block[BLOCK_BYTESIZE];
    uint32_t blockCount = (uint32_t)(targetByteSize / BLOCK_BYTESIZE);
    uint32_t bytesTotal = (uint32_t)targetByteSize;
    uint32_t hash[HASH_WORDSIZE] = { 0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19 };

    if ( keyPtr != NULL )
    {
        bytesTotal += KEY_BYTESIZE_MAX;
        ComputeBlockHash( keyPtr, hash );
    }

    for ( uint32_t i = 0; i < blockCount; i++ )
    {
        ComputeBlockHash( targetPtr, hash );
        targetPtr += BLOCK_BYTESIZE;
    }

    // depending on remainder, hash 1 or 2 more blocks
    uint32_t bytesRemainder = (uint32_t)(targetByteSize % BLOCK_BYTESIZE);

    memset( block, 0, BLOCK_BYTESIZE );
    memcpy( block, targetPtr, bytesRemainder );
    block[bytesRemainder] = 0x80;

    if ( bytesRemainder > 55 )
    {
        ComputeBlockHash( block, hash );
        memset( block, 0, BLOCK_BYTESIZE );
    }

    uint32_t bitsTotal = 8 * bytesTotal;
    ( *(uint32_t*)&block[BLOCK_BYTESIZE - 4] ) = Endian_FromBig( bitsTotal );

    ComputeBlockHash( block, hash );

    for ( uint32_t i = 0; i < HASH_WORDSIZE; i++ )
    {
        ( *(uint32_t*)&hashOut[4 * i] ) = Endian_FromBig( hash[i] );
    }
}

#define Ch(x, y, z) (((x) & (y)) ^ (~(x) & (z)))
#define Maj(x, y, z) (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))

#define ROTR(n, x) (((x) >> (n)) | ((x) << (HASH_BYTESIZE - (n))))

#define Sigma0(x) (ROTR(2, x) ^ ROTR(13, x) ^ ROTR(22, x))
#define Sigma1(x) (ROTR(6, x) ^ ROTR(11, x) ^ ROTR(25, x))

#define sigma0(x) (ROTR(7, x) ^ ROTR(18, x) ^ ((x) >> 3))
#define sigma1(x) (ROTR(17, x) ^ ROTR(19, x) ^ ((x) >> 10))

static void ComputeBlockHash( const uint8_t* targetPtr, uint32_t hashOut[] )
{
    const uint32_t K[BLOCK_BYTESIZE] =
    {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
    };

    uint32_t W[BLOCK_BYTESIZE];

    for ( uint32_t t = 0; t < 16; t++ )
    {
        W[t] = Endian_ToBig( *(uint32_t*)&targetPtr[sizeof( W[0] ) * t] );
    }

    for ( uint32_t t = 16; t < BLOCK_BYTESIZE; t++ )
    {
        W[t] = sigma1( W[t - 2] ) + W[t - 7] + sigma0( W[t - 15] ) + W[t - 16];
    }

    uint32_t a = hashOut[0];
    uint32_t b = hashOut[1];
    uint32_t c = hashOut[2];
    uint32_t d = hashOut[3];
    uint32_t e = hashOut[4];
    uint32_t f = hashOut[5];
    uint32_t g = hashOut[6];
    uint32_t h = hashOut[7];

    for ( uint32_t t = 0; t < BLOCK_BYTESIZE; t++ )
    {
        uint32_t T1 = h + Sigma1( e ) + Ch( e, f, g ) + K[t] + W[t];
        uint32_t T2 = Sigma0( a ) + Maj( a, b, c );
        h = g;
        g = f;
        f = e;
        e = d + T1;
        d = c;
        c = b;
        b = a;
        a = T1 + T2;
    }

    hashOut[0] += a;
    hashOut[1] += b;
    hashOut[2] += c;
    hashOut[3] += d;
    hashOut[4] += e;
    hashOut[5] += f;
    hashOut[6] += g;
    hashOut[7] += h;
}
