# Generate the phase visual

This program compiles the actual `SimpleStepperLib.cpp` against the fake Arduino GPIO layer in `extras/test/Arduino.h`. It captures the four output pins after each `CW()` call and renders their states as SVG. It simulates digital output sequences, not motor torque, timing, inertia, or electrical behavior.

Run from the repository root with CMake and a C++11 compiler:

```sh
cmake -S tools/simulator -B build-visuals
cmake --build build-visuals --config Release
./build-visuals/stepper_visuals docs/images/sequences.svg
```

With Visual Studio, use `build-visuals/Release/stepper_visuals.exe` for the final command. The wiring diagram is maintained separately as `docs/images/wiring.svg`.
