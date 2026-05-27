# Simple Embedded Tachometer

An embedded system application that measures and calculates the rotational speed of a spinning disk. It processes a digital data stream from a sensor in real-time.

## How it works (My Understanding)

* **The Disk:** The disk features a pattern of alternating black and white notches. To establish a fixed starting point (position index) for measuring a full rotation, one specific black notch is designed to be significantly wider than the others, followed by a narrower white notch.
* **The Sensor:** As the disk spins, the sensor reads the surface and converts it into digital bits:
    * `1` means white surface
    * `0` means black surface
* **Sampling Rate:** The data is recorded at a rate of 50kHz. This means every incoming bit represents exactly $20\ \mu\text{s}$ ($1 / 50,000\text{ seconds}$) of actual wall time.

## Goal

The program receives an array of bytes containing raw sensor bits. The goal is to unpack these bytes bit by bit, analyze the durations of the black and white segments, isolate the unique wide/narrow index mark, and calculate the current speed in RPM (revolutions per minute) for every single sample point.

# Design and Implementation Plan

The application will be split into two main parts: unpacking the raw bits (parsing) and tracking a state machine (speed calculation).

## 1. Bit Parsing

### Bit Direction
When reading bits out of a byte, I choose to read from the most significant bit (MSB) down to the least significant bit (LSB). This ensures that the oldest chronological sample lands in the highest bit position ($2^7$) and the newest sample in the lowest ($2^0$).

### Implementation Idea
To read a byte from left to right, I will use a bit-shift operator `>>` combined with a bitwise AND operator `&` inside a loop.

#### Example Plan:
If the first bit is `1` (binary `10000000` / `0x80`):
1. Shift right by 7 (`0x80 >> 7`) to get `0x01`.
2. Apply the `0x01` mask.
3. The result is `1`, indicating a white surface at this sample point.

## 2. State Machine and Speed Calculation Strategy

The algorithm needs to remember the counts of identical bits between different function calls to ensure continuity across data streams. Local variables inside a processing loop won't work here. To solve this, I plan to manage the state via member variables inside a persistent `Disk` class.

### Planned Core Variables
To track the rotation speed accurately, I will need at least these variables:
* **Previous Bit:** To store the state of the last processed bit in order to detect transitions.
* **Current Run Counter:** To count how many consecutive bits the current state has lasted.
* **Current Bits in Rotation Counter:** To accumulate the total number of bits that passed since the last detected index mark.

### Planned Logic Steps

1. **Transition Detection:** For every incoming bit, compare it to the previous bit. If they are identical, increment the Current Run Counter. If they differ, a transition from black to white or vice versa occurred.
2. **Notch Verification:** When a transition happens, the width of the completed notch can be determined by evaluating the Current Run Counter.
3. **Index Identification:** I need to implement a mechanism that compares the current notch width with historical widths. Once a significantly wider black notch followed by a narrower white notch is identified, the system recognizes the index mark and resets the bits in rotation counter.
4. **Speed Calculation:** A full rotation is the total number of bits ($N$) counted between two index marks. Using the 50kHz timebase, the velocity will be calculated as:

$$\text{Speed (RPM)} = \frac{50000}{N} \times 60$$

# Build and Run

## Dependencies
* Compiler: Any standard C++ compiler supporting C++11 or newer.
* Libraries: Only standard C++ headers (`<cstdint>` and `<cstddef>`).

## Makefile Targets
* `make`: Compiles the main production code.
* `make test`: Compiles and runs the test suite to verify the logic.
* `make clean`: Deletes all compiled object files and executables.
