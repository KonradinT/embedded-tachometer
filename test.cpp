#include <cassert>
#include <cstdint>
#include <cstddef>
#include <iostream>
#include <math.h>
#include "speedcalc.h"

float epsilon = 0.001f;

/* Test Case 1: Bit Parsing
 */
void testBitParsing() {
	std::cout << "Running: Test Case 1... " << std::flush; 

	const uint8_t inputByte[] = { 0x07 }; 
	const uint8_t expected[] = { 0, 0, 0, 0, 0, 1, 1, 1 };

	for (size_t i = 0; i < 8; i++) {
        	assert(Utils::getBit(inputByte, i) == expected[i]);
    	}

	std::cout << "PASSED! \n";
}

/* Test Case 2: Steady State Transition
 * Assumed: Constant speed of the disk, No index mark
 */

void testSteadyStateTransition() {
	std::cout << "Running: Test Case 2... " << std::flush; 

	const uint8_t inputData[] = { 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, };
	const size_t dataSize = sizeof(inputData) / sizeof(inputData[0]);
	float actualSpeed = 0.0f; 
	// BitsPerRotation = 64;
	// Samplerate = 50kHz
	const float expectedSpeed = 46875.0f; // 50000 / 64 * 60
	
	Disk obj;
	obj.generateSpeed(inputData, dataSize, &actualSpeed);

	if (std::fabsf(actualSpeed - expectedSpeed) > epsilon) {
		std::cerr << "FAILED: \n" << "REQUIRE( actualSpeed == expectedSpeed ) \n" << "with expansion: \n" << "	" << actualSpeed <<" == " << expectedSpeed << "\n";
	}
	assert(fabsf(actualSpeed - expectedSpeed) < epsilon);


	std::cout << "PASSED! \n";
}

int main() {
	std::cout << "=== STARTING TEST SUITE === \n";

	testBitParsing();
	testSteadyStateTransition();

	std::cout << "=== ALL TESTS PASSED === \n";
	return 0;
}
