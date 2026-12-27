# robotrix
It's like the Matrix, but for robots

# Split into two projects

## Robotrix Link `link/`
Connects the robot code simulation to the server using NetworkTables

## Robotrix Server `server/`
Runs the 3D robot simulation based on inputs passed from the link and forwards outputs back to the links

### 3D Simulation
[MuJoCo](https://mujoco.org)

# Compiling with CMake
```bash
mkdir build
cd build
cmake ..
cmake --build . --parallel
```
## Note about really old CPUs
Run the initial CMake command with the flag `-DAVX=OFF` if your computer doesn't support the AVX instruction set
