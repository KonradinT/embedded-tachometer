# include <cassert>
# include <cstdint>
# include <cstddef> 
# include "speedcalc.h"

bool getBit(const uint8_t* inputByte, size_t index) {
	return (inputByte[0] >> (7 - index)) & 0x01;
}
