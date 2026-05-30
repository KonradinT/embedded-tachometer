# include <cassert>
# include <cstdint>
# include <cstddef> 
# include "speedcalc.h"

namespace Utils {
	bool getBit(const uint8_t* inputByte, size_t index) {
		return (inputByte[0] >> (7 - index)) & 0x01;
	}
}

void Disk::generateSpeed(const uint8_t* inputData, const size_t dataSize, float* speed) {	
	for (size_t i = 0; i < dataSize; i++) {
		bool currentBit = Utils::getBit(inputData, i);
		if (currentBit == Disk::previousBit) {
			Disk::currentRunCounter++;
			Disk::totalBits++;
		}
		else {
			float notchesPerSec = 50000.0f / Disk::currentRunCounter; // bits per sec / bits per notch
			float bitsPerRotation = 64.0f; // hardcoded because there is no index mark yet. 
			float notchesPerRotation = bitsPerRotation / Disk::currentRunCounter; // bits per Rotation / bits per notch 
			*speed = notchesPerSec / notchesPerRotation * 60.0f;

			Disk::currentRunCounter = 1;
			Disk::totalBits++;
		}
	}
}
