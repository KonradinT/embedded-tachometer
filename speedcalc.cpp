#include <cassert>
#include <cstdint>
#include <cstddef> 
#include "speedcalc.h"

namespace Utils {
	bool getBit(const uint8_t* inputByte, size_t index) { 
		return (inputByte[0] >> (7 - index)) & 0x01; 
	}
}

void Disk::setCurrentRPM(const float speed) {
	this -> currentRPM = speed;
}

void Disk::setRotationsCompleted(const size_t rotations) {
	this -> rotationsCompleted = rotations; 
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
				speedOutBuffer[i*8+j] = Disk::currentRPM;	
			}
			else {
				/* index identification:
				 * at the end of the small white notch when transitioning to black of the new rotation	
				 */
				if ( (Disk::previousRunCounter > 2.0 * Disk::currentRunCounter) && (currentBit == 0) && (Disk::previousBit == 1) ) {
					
					/* When at least two index marks have been registered:
					 * speed = inverse of time per rotation
					 * time per bit (sample) = 1 / 20000
					 * time per rotation = bitsPerRotation * time per bit
					 */
					(Disk::rotationsCompleted >= 1) ? (Disk::currentRPM = 50000.0/Disk::bitsThisRotation * 60) : (Disk::currentRPM = 0.0);	

					Disk::rotationsCompleted++;
					Disk::bitsLastRotation = Disk::bitsThisRotation; 
					Disk::bitsThisRotation = 0;
				}
				else {
					// it is not possible to calculate rpm before an index mark has been registered
					// 0 is initialization value
					if (currentRPM != 0) Disk::currentRPM = 50000.0/Disk::bitsLastRotation * 60;
				}
				
				speedOutBuffer[i*8+j] = Disk::currentRPM;

				Disk::previousRunCounter = Disk::currentRunCounter;
				Disk::currentRunCounter = 0;
			}

			
			Disk::currentRunCounter++;
			Disk::bitsThisRotation++;
			Disk::previousBit = currentBit;
		}
	}
}
