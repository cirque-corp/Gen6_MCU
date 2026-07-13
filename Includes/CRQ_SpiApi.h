/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CIRQUE_SPI_API_H__
/** @cond GUARD_MACRO */
#define __CIRQUE_SPI_API_H__ /**< Guard macro */
/** @endcond */

#include <stdint.h>

/** 
 *  @example CRQ_SpiApi.c An example of the SPI API implemented using a SPI driver.
 *  Source for the SPI driver was not included since this is merely an example of how
 *  the API could be implemented.
 */

 /** SPI context handle representing SPI HW and chip select line */
typedef void * CRQ_SpiHandle_t;

/** API status */
typedef enum {
    CRQ_SpiOK,
    CRQ_SpiErr_Parameter,
} CRQ_SpiStatus_t;

/** Sends and/or Receives data over the given Spi bus
 *  @param spiHandle Handle value of initialized SPI HW and associated Chip-Select line.
 *  @param dataLength Size of data in number of bytes.
 *  @param outboundData Pointer to data buffer containing output data. NULL if unused. Can be the same pointer as inboundData.
 *  @param inboundData Pointer to data buffer to receive input data. NULL if unused. Can be the same pointer as outboundData.
 */
typedef CRQ_SpiStatus_t (*CRQ_SpiApi_ExchangeBytes) (CRQ_SpiHandle_t spiHandle,
									  uint16_t dataLength,
                                      const uint8_t *outboundData,
                                      uint8_t *inboundData
                                      );

/** Project-defined API function */
extern CRQ_SpiApi_ExchangeBytes Cirque_SpiExchangeBytes;

#endif  //__CIRQUE_SPI_API_H__


#ifdef __cplusplus
}
#endif
