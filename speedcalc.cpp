#include <cassert>
#include <cstdint>
#include <cstddef> 
#include "speedcalc.h"

namespace Utils {
	bool getBit(const uint8_t* inputByte, size_t index) {
		// MSB -> LSB
		return (inputByte[0] >> (7 - index)) & 0x01; 
	}
}

float Disk::calculateIndexRPM() {
	/* When at least one full rotation has been identified, calculate:
	 * speed = inverse of time per rotation
	 * time per bit (sample) = 1 / 20000
	 * time per rotation = bitsPerRotation * time per bit
	 */
	if (m_completedRotations >= 1) {
		return 50000.0f/m_bitsCurrentRotation * 60.0f;
	} 
	else {
		return 0.0f;
	}
}

float Disk::calculateStandardTransitionRPM() {
	/* When no full rotation (index -> index) has yet been identified, 
	 * then currentRPM == 0 and should remain 0. 
	 * Otherwise, calculate currentRPM.
	 */
	if (m_currentRPM != 0) {
		return 50000.0f/m_bitsPreviousRotation * 60.0f;
	}
	else {
		return 0.0f;
	}
}

void Disk::generateSpeed(const uint8_t* inputData, const size_t dataSize, float* speedOutBuffer) {
	m_previousBit = Utils::getBit(&inputData[0], 0);

	for (size_t i = 0; i < dataSize; i++) {

		const uint8_t inputByte = inputData[i];
		for (size_t j = 0; j < 8; j++) {
			
			const size_t bufferIndex = i * 8 + j;
			bool currentBit = Utils::getBit(&inputByte, j);
			if (currentBit == m_previousBit) {
				// speed doesn't change when no transition happens
				speedOutBuffer[bufferIndex] = m_currentRPM;	
				m_currentRunCount++;
				m_bitsCurrentRotation++;	
				continue;
			}
				
			/* Index identification: 
			 * At the end of the small white notch when transitioning to black of the new rotation.
			 * > 2.0 instead of == 3.0 was chosen for robustness
			 */
			const bool isIndexMark = (m_previousRunCount > 2.0f * m_currentRunCount) && (currentBit == 0) && (m_previousBit == 1);
			if (isIndexMark) {	
				m_currentRPM = calculateIndexRPM();
				m_bitsPreviousRotation = m_bitsCurrentRotation; 
				m_bitsCurrentRotation = 1;
       				m_completedRotations++;
			}
			else {
				m_currentRPM = calculateStandardTransitionRPM();
				m_bitsCurrentRotation++; 
			}
			speedOutBuffer[bufferIndex] = m_currentRPM;	
        		m_previousBit = currentBit;
			m_previousRunCount = m_currentRunCount;
        		m_currentRunCount = 1;
		}
	}
}
