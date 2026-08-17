#ifndef __I2C_MASTER_HW_H__
#define __I2C_MASTER_HW_H__

#include <stdint.h>
#include "CirqueApi.h"

extern uint8_t rxDone;

void SetRxBufferStatus(uint8_t setValue);
uint8_t GetRxBufferStatus();

typedef enum I2cMasterStatus_t
{
	I2cMStatus_Idle = 0x0,

	I2cMStatus_Busy = 0x1,
	I2cMStatus_Busy_Tx = 0x10 | I2cMStatus_Busy,
	I2cMStatus_Busy_TransitionToRx = 0x20 | I2cMStatus_Busy,
	I2cMStatus_Busy_Rx = 0x40 | I2cMStatus_Busy,

	I2cMStatus_Error = 0x2,
} I2cMasterStatus_t;

void I2cMasterHw_Init();
void I2cMasterHw_SetSpeed( uint32_t busSpeedInHz );
Cirque_Status_t I2cMasterHw_Transact( uint8_t slaveAddress,
		uint8_t *writeData, size_t writeLength,
		uint8_t *readData, size_t readLength );
Cirque_Status_t I2cMasterHw_Transact_InternalBuffer( uint8_t slaveAddress,
		uint8_t *writeData, size_t writeLength,
		uint8_t *readData, size_t readLength );
I2cMasterStatus_t I2cMasterHw_GetStatus();

#endif //__I2C_MASTER_HW_H__
