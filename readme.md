# Motor Control and Motion Test

C++17/Qt application for generating motion trajectories, running motor-control tests, and recording motion and mouse measurements.

## What it does
- Configures motion-test parameters such as speed, acceleration, and trajectory type.
- Runs single or continuous tests and records motion/mouse data.
- Includes a helper that launches a Python plotting script after a test.

## Project structure
- CMakeLists.txt: Qt Widgets and C++17 build configuration.
- src/main.cpp: motion-control workflow, data capture, and plotting handoff.
- include/Motion_Setting.h: motion and test parameter definitions.
- include/: mouse and IMC driver declarations.
- dlls/IMC3Driver.lib: linked device library.

## Build on Windows
Requirements: CMake, a C++17 MinGW toolchain, Qt Widgets (Qt 5 or 6), and the compatible IMC3 driver library.

~~~sh
cmake -S . -B build-new -G "MinGW Makefiles"
cmake --build build-new
~~~

Before using the plotting helper, update its script path in src/main.cpp; it currently points to a local D: drive path.