# include <cassert>
# include <cstdint>
# include <cstddef> 

namespace Utils {
    	bool getBit(const uint8_t* inputByte, size_t index);
}

class Disk {
	public: 
		void generateSpeed(const uint8_t* inputData, const size_t dataSize, float* speed);
		Disk() : m_bitsCurrentRotation(0), m_bitsPreviousRotation(0), m_currentRPS(0.0f), m_completedRotations(0), m_currentRunCount(0), m_previousRunCount(0), m_previousBit(false) { }
	private: 
		float calculateIndexRPS();
		float calculateStandardTransitionRPS();		

		// Rotation metrics 
		size_t m_bitsCurrentRotation;
		size_t m_bitsPreviousRotation;  
		float  m_currentRPS;

		// Gate: no speed is calculated until completedRotations >= 1
		size_t m_completedRotations;  

		// Run: consecutive identical bits representing a notch
		size_t m_currentRunCount;
		size_t m_previousRunCount;

		// Used to detect transition from 0 to 1 or vice versa
		bool   m_previousBit;
};
