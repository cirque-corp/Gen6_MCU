#include "crc16.h"
uint16_t fastCrc16(const void *c_ptr, size_t len)
{
	uint16_t crc = 0xFFFF;
 const uint8_t *c = c_ptr;
 while (len--)
 {
 crc = (crc << 8) ^ crctable[((crc >> 8) ^ *c++)];
 }

 uint16_t output = ((crc & 0xff) << 8) | ((crc & 0xff00) >> 8);
 return  output;
}
