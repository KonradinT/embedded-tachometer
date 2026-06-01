#include <cassert>
#include <cstdint>
#include <cstddef>
#include <iostream>
#include <math.h>
#include "speedcalc.h"

float epsilon = 0.001f;

/* Test Case 1
 * Parses byte in bit with using index
 */
void test_getBit() {
	std::cout << "Running: Test Case 1... " << std::flush; 

	const uint8_t inputByte[] = { 0x07 }; 
	const uint8_t expected[] = { 0, 0, 0, 0, 0, 1, 1, 1 };

	for (size_t i = 0; i < 8; i++) {
        	assert(Utils::getBit(inputByte, i) == expected[i]);
    	}

	std::cout << "PASSED! \n";
}

/* Test Case 2
 * Constant speed of the disk, No index mark -> bitsPerRotation hardcoded
 * bitsPerRotation = 64
 * Samplerate = 20kHz
 */
void test_generateSpeed_constantSpeedWithoutIndexMark() {
	std::cout << "Running: Test Case 2... " << std::flush; 

	const uint8_t inputData[] = { 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F };
	const size_t dataSize = sizeof(inputData) / sizeof(inputData[0]);

	float actualSpeed[8 * dataSize];
	for (size_t i = 0; i < 8 * dataSize; i++) {
		actualSpeed[i] = -1.0; 
	}
	
	float expectedSpeed[8 * dataSize];
	for (size_t i = 0; i < 8 * dataSize; i++) {
		expectedSpeed[i] = 46875.0f; // 50000 / 64 * 60 = 46875
	}
	
	Disk obj;
	obj.generateSpeed(inputData, dataSize, &actualSpeed[0]);

	for (size_t i = 0; i < 8 * dataSize; i++) {
		// scale epsilon relative to size of speed
		float diff = std::fabsf(actualSpeed[i] - expectedSpeed[i]);
		if (diff > (epsilon * std::fabsf(expectedSpeed[i]))) {
			std::cerr << "FAILED: \n" 
			  	  << "REQUIRE( actualSpeed["<< i<<"] == expectedSpeed["<<i<<"] ) \n" 
			  	  << "with expansion: \n" 
			  	  << actualSpeed[i] <<" == " << expectedSpeed[i] << "\n"; 
			std::exit(EXIT_FAILURE);
		}	
	}

	std::cout << "PASSED! \n";
}

int main() {
	std::cout << "=== STARTING TEST SUITE === \n";

	test_getBit();
	test_generateSpeed_constantSpeedWithoutIndexMark();	

	std::cout << "=== ALL TESTS PASSED === \n";
	return 0;
}
