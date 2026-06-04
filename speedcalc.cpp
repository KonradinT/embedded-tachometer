#include <cassert>
#include <cstdint>
#include <cstddef> 
#include "speedcalc.h"

namespace Utils {
	bool getBit(const uint8_t* inputByte, size_t index) { 
		return (inputByte[0] >> (7 - index)) & 0x01; 
	}
}

void Disk::generateSpeed(const uint8_t* inputData, const size_t dataSize, float* speedOutBuffer) {
	m_previousBit = Utils::getBit(&inputData[0], 0);

	for (size_t i = 0; i < dataSize; i++) {

		const uint8_t inputByte = inputData[i];
		for (size_t j = 0; j < 8; j++) {

			bool currentBit = Utils::getBit(&inputByte, j);
			if (currentBit == m_previousBit) {
				// speed doesn't change when no transition happens
				speedOutBuffer[i*8+j] = m_currentRPM;
				
				m_currentRunCount++;
				m_bitsCurrentRotation++;
				m_previousBit = currentBit;
				continue;
			}
				
			/* Transition occured, but it's not the index mark.
			 * When no full rotation (index -> index) has yet been identified, 
			 * then currentRPM == 0 and should remain 0. 
			 * Otherwise, calculate currentRPM.
			 * Index identification: 
			 * At the end of the small white notch when transitioning to black of the new rotation.
			 * > 2.0 instead of == 3.0 was chosen for robustness
			 */
			if ( !((m_previousRunCount > 2.0 * m_currentRunCount) && (currentBit == 0) && (m_previousBit == 1)) ) {
				if (m_currentRPM != 0) {
					m_currentRPM = 20000.0/m_bitsPreviousRotation * 60;
				}
				speedOutBuffer[i*8+j] = m_currentRPM;
				
				m_previousRunCount = m_currentRunCount;
				m_currentRunCount = 1;
				m_bitsCurrentRotation++;
				m_previousBit = currentBit;
				continue;
			}

			/* Transition occured and it's the index mark.
			 * When at least one full rotation has been identified, calculate:
			 * speed = inverse of time per rotation
			 * time per bit (sample) = 1 / 20000
			 * time per rotation = bitsPerRotation * time per bit
			 */
			if (m_completedRotations >= 1) {
				(m_currentRPM = 20000.0/m_bitsCurrentRotation * 60);
			} 
			else {
				(m_currentRPM = 0.0);
			}
			speedOutBuffer[i*8+j] = m_currentRPM;

			m_bitsPreviousRotation = m_bitsCurrentRotation; 
                	m_bitsCurrentRotation = 1;
			m_completedRotations++;
			m_previousRunCount = m_currentRunCount;
      			m_currentRunCount = 1; 
        		m_previousBit = currentBit; 
		}
	}
}
