# include <cassert>
# include <cstdint>
# include <cstddef> 

namespace Utils {
    	bool getBit(const uint8_t* inputByte, size_t index);
}

class Disk {
	public: 
		void generateSpeed(const uint8_t* inputData, const size_t dataSize, float* speed);
	private: 
		size_t currentRunCounter;
		bool previousBit;
		size_t totalBits;
};
