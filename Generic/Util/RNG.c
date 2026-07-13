#include <string.h>

#include "RNG.h"



typedef struct {
	uint32_t jsr;
	uint32_t z;
	uint32_t w;
	uint32_t jcong;
} simple_RNG_state_t;

simple_RNG_state_t RNG_state = {0};

void RNG_set_seed(uint8_t * seed_data, unsigned length)
{
	memset(&RNG_state, 0, sizeof(RNG_state));

	uint8_t * state_buffer = (uint8_t *)&RNG_state;
	for(unsigned ix = 0; ix < length; ix += 1)
	{
		state_buffer[ix % sizeof(RNG_state)] ^= seed_data[ix];
	}
}

// this is an implementation of the KISS generator as described by George Marsaglia in 1999
// it combines 3 simple random number generators to make a generator that is hopefully better
uint32_t RNG_get()
{
	// shift register generator
	RNG_state.jsr ^= (RNG_state.jsr << 17);
	RNG_state.jsr ^= (RNG_state.jsr >> 13);
	RNG_state.jsr ^= (RNG_state.jsr << 5);

	// multiply with carry generator
	RNG_state.z = 36969*(RNG_state.z) + (RNG_state.z >> 16) + (RNG_state.w >= RNG_state.z);
	RNG_state.w = 18000*(RNG_state.w) + (RNG_state.w >> 16) + (RNG_state.z >= RNG_state.w);
	uint32_t mwc_output = RNG_state.z + (RNG_state.w >> 16) + (RNG_state.w << 16);

	// congruential generator
	RNG_state.jcong *= 69069;
	RNG_state.jcong += 1234567;

	// combine the outputs of three generators
	return (mwc_output ^ RNG_state.jcong) + RNG_state.jsr;
}

void RNG_get_buffer(uint8_t * buffer, unsigned length)
{
	uint32_t word = 0;
	uint8_t * word_buffer = (uint8_t*)&word;
	for(unsigned ix = 0; ix < length; ix += 1)
	{
		unsigned ix_inside_word = ix % 4;
		if(ix_inside_word == 0)
		{
			word = RNG_get();
		}
		buffer[ix] = word_buffer[ix_inside_word];
	}
}
