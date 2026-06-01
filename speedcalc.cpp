#include <cassert>
#include <cstdint>
#include <cstddef> 
#include <cmath>
#include "speedcalc.h"

namespace Utils {
	bool getBit(const uint8_t* inputByte, size_t index) {
		return (inputByte[0] >> (7 - index)) & 0x01;
	}
}

void Disk::generateSpeed(const uint8_t* inputData, const size_t dataSize, float* speedOutBuffer) {
	// iterate through bytes
	for (size_t i = 0; i < dataSize; i++) {
		const uint8_t inputByte = inputData[i];
		// iterate through bits
		for (size_t j = 0; j < 8; j++) {
			bool currentBit = Utils::getBit(&inputByte, j);
			if (i == 0 && j == 0) Disk::previousBit = currentBit;
			
			if (currentBit == Disk::previousBit) {
				// speed doesn't change when no transition happens
				if (i == 0 && j == 0) speedOutBuffer[0] = nan("");
				else speedOutBuffer[i*8+j] = speedOutBuffer[i*8+j-1];

				Disk::currentRunCounter++;
				Disk::totalBits++;
			}
			else {
				float notchesPerSec = 50000.0f / Disk::currentRunCounter; // bits per sec / bits per notch
				float bitsPerRotation = 64.0f; // hardcoded because there is no index mark yet. 
				float notchesPerRotation = bitsPerRotation / Disk::currentRunCounter; // bits per Rotation / bits per notch 
				speedOutBuffer[i*8+j] = notchesPerSec / notchesPerRotation * 60.0f;

				Disk::currentRunCounter = 1;
				Disk::totalBits++;
			}
		}
	}
}
