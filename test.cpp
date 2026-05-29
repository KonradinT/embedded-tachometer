#include <cassert>
#include <cstdint>
#include <cstddef>
#include <iostream>
#include "speedcalc.h"

/* Test Case 1: Bit Stream Parsing 
 */

void testBitParsing() {
	std::cout << "Running: Test Case 1... " << std::flush; 

	const uint8_t inputByte[] = { 0x07 }; 
	const uint8_t expected[] = { 0, 0, 0, 0, 0, 1, 1, 1 };

	for (size_t i = 0; i < 8; i++) {
        	assert(getBit(inputByte, i) == expected[i]);
    	}

	std::cout << "PASSED!" << std::endl;
}

int main() {
	std::cout << "=== STARTING TEST SUITE ===" << std::endl;

	testBitParsing();

	std::cout << "=== ALL TESTS PASSED ===" << std::endl;
	return 0;
}
