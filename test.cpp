#include <cassert>
#include <cstdint>
#include <cstddef>
#include <iostream>
#include <math.h>
#include "speedcalc.h"

float epsilon = 0.001;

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

void test_generateSpeed_constantSpeedWithIndexMark() {
	std::cout << "Running: Test Case 2... " << std::flush; 
	
	// the second index mark is registered at bit 89
	const uint8_t inputData[] = { 0x0F, 0x03, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x03, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x03 };
	const size_t dataSize = sizeof(inputData) / sizeof(inputData[0]);

	float actualSpeed[8 * dataSize];
	for (size_t i = 0; i < 8 * dataSize; i++) {
		actualSpeed[i] = -1.0; 
	}
	
	float expectedSpeed[8 * dataSize];

	// generateSpeed is blind until the second index mark
	for (size_t i = 0; i < 88; i++) expectedSpeed[i] = 0;
	for (size_t i = 88; i < 8 * dataSize; i++) expectedSpeed[i] =  41666.6666667; // 50000/72 * 60

	Disk obj;
	obj.setCurrentRPM(0.0); 
	obj.setRotationsCompleted(0);
	obj.generateSpeed(inputData, dataSize, &actualSpeed[0]);

	for (size_t i = 0; i < 8 * dataSize; i++) {
		// scale epsilon relative to size of speed
		// for speed = 0.0, diff > epsilon is needed
		float diff = std::fabsf(actualSpeed[i] - expectedSpeed[i]);
		float maxTolerance = std::fmaxf(epsilon, epsilon * std::fabsf(expectedSpeed[i]));
		if (diff > maxTolerance) {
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
	test_generateSpeed_constantSpeedWithIndexMark();

	std::cout << "=== ALL TESTS PASSED === \n";
	return 0;
}
