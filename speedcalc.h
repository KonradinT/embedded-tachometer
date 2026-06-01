# include <cassert>
# include <cstdint>
# include <cstddef> 

namespace Utils {
    	bool getBit(const uint8_t* inputByte, size_t index);
}

class Disk {
	public: 
		void generateSpeed(const uint8_t* inputData, const size_t dataSize, float* speed);
		void setCurrentRPM(const float speed);
		void setRotationsCompleted(const size_t rotations); 
	private: 
		size_t currentRunCounter;
		size_t previousRunCounter;
		bool previousBit;
		size_t bitsThisRotation;
		size_t bitsLastRotation;
		float currentRPM;
		size_t rotationsCompleted;
};
