# Simple Embedded Tachometer

An embedded system application that measures and calculates the rotational speed of a spinning disk. It processes a digital data stream from a sensor in real-time.

## How it works

* **The Disk:** The disk features a pattern of alternating black and white notches. To establish a fixed position index for measuring a full rotation, one specific black notch is designed to be significantly wider than the others, followed by a narrower white notch.
* **The Sensor:** As the disk spins, the sensor reads the surface and converts it into digital bits:
    * `1` means white surface
    * `0` means black surface
* **Sampling Rate:** The data is recorded at a rate of 50kHz. This means every incoming bit represents exactly $20\ \mu\text{s}$ ($1 / 50,000\text{ seconds}$) of actual wall time.

## Goal

The program receives an array of bytes containing raw sensor bits. The goal is to unpack these bytes bit by bit, analyze the durations of the black and white segments, isolate the unique wide/narrow index mark, and calculate the current speed in RPM (revolutions per minute) for every single sample point.

# Design and Implementation

The application is split into two main parts: unpacking the raw bits (parsing) and tracking a state machine (speed calculation).

## 1. Bit Parsing

### Bit Direction
When reading bits out of a byte, I chose to read from the most significant bit (MSB) down to the least significant bit (LSB). This ensures that the oldest chronological sample lands in the highest bit position ($2^7$) and the newest sample in the lowest ($2^0$).

### Implementation via Utils::getBit
To read a byte from left to right based on a loop `index` (from 0 to 7), a bit-shift operator `>>` combined with a bitwise AND operator `&` is used inside the `Utils` namespace: 

```cpp
bool getBit(const uint8_t* inputByte, size_t index) {
    return (inputByte[0] >> (7 - index)) & 0x01; 
}
```

## 2. State Machine and Speed Calculation

The algorithm needs to remember the counts of identical bits between different function calls to ensure continuity across data streams. Local variables inside a processing loop won't work here. To solve this, the state is managed via member variables inside a persistent `Disk` class.

### Core State Variables
To track the rotation speed accurately, these variables are used in the state machine:
* **Rotation Metrics:**
    * `m_bitsCurrentRotation`
    * `m_bitsPreviousRotation`
    * `m_currentRPM`
* **Gate Control:**
    * `m_completedRotations`: Acts as a gate as no speed is calculated until `completedRotations >= 1`.
* **Run Counters:**
    * `m_currentRunCount`: Counts how many consecutive bits the current color/state has lasted.
    * `m_previousRunCount`: Stores the completed notch length for index mark identification.
* **Transition Detection:**
    * `m_previousBit`: Stores the state of the last processed bit so I can detect transitions from `0` to `1` or vice versa.

### Logic Steps

1. **Transition Detection:** For every incoming bit, compare it to the previous bit. If they are identical, increment `m_currentRunCount`. If they differ, a transition from black to white or vice versa occurred.
2. **Notch Verification:** When a transition happens, the width of the completed notch is verified by looking at `m_currentRunCount`.
3. **Index Identification:** The index mark is checked only on a white-to-black transition. The algorithm compares the historical black notch (`m_previousRunCount`) against the newly finished white notch (`m_currentRunCount`). If the black notch is more than twice the size of the white notch, the index mark is found:
```cpp
isIndexMark = (m_previousRunCount > 2.0f * m_currentRunCount) && (currentBit == 0) && (m_p
```
4. **Speed Calculation:** A full rotation is the total number of bits ($N$) counted between two index marks. Using the 50kHz timebase, the velocity is calculated via:

$$\text{Speed (RPM)} = \frac{50000}{N} \times 60$$

# Algorithmic Limitations

* **Initialization Blind Spot:** The algorithm is structurally incapable of calculating speed for the first full rotation. Because calculating speed requires measuring an interval between two distinct index marks, the output buffer defaults to `0.0f` until `m_completedRotations >= 1`.
* **Response Delay:** Velocity calculations are retrospective. When the disk changes its speed during a rotation, the algorithm still relies on `bitsPreviousRotation` and can only reflect the new speed when the rotation is completed. This introduces a delay.
* **High-Speed Accuracy Limits:** At very high speeds, a full rotation might only take a few bits. Because the system can only count whole bits (every $20\ \mu\text{s}$), tiny noise resulting in one bit less or more significantly influences the speed calculation.

# Verification and Testing

The algorithm is validated using a test suite that models physical disk behavior:

* `test_getBit`: Verifies correctness of bit parsing.
* `test_generateSpeed_constantSpeedWithIndexMark`
* `test_generateSpeed_varyingSpeedAcceleration`
* `test_generateSpeed_varyingSpeedDeceleration`

# Build and Run

## Dependencies
* Compiler: Any standard C++ compiler supporting C++11 or newer.
* Libraries: Only standard C++ headers (`<cstdint>` for fixed-width integers and `<cstddef>` for size tracking). It requires no external third-party testing frameworks.

## Makefile Targets
* `make`: Compiles the main production code.
* `make test`: Compiles both production code and test suite, links them together and runs the test.
* `make clean`: Deletes all compiled object files and executables.
