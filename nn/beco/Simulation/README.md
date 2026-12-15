# beco Simulation Environment (beco_simulator)

Host simulation project for the BECO coprocessor. The main entry point is
`tests/test.c`, which calls `beco_test()` to run the BECO operator
(beec_dsp / beec_nn) functional cases and compares the results with a
reference implementation.

## Build environment

| Environment | Backend                    | Description                                                                 |
| ----------- | -------------------------- | --------------------------------------------------------------------------- |
| Linux + GCC | Verilated hardware model   | Defines `BECO` and links `beco-sim-core` (Verilator model) -> runs the HW kernels |
| Windows + GCC (MinGW) | Verilated hardware model   | Defines `BECO` for any GCC, same behavior as Linux + gcc                     |
| Windows + MSVC | Pure-loop (software) backend | `BECO` is not defined; operators use their pure-software implementations, and `libbeco` only compiles `xor_rand64.c` |

> Note: On the MSVC backend the hardware operators fall back to pure-loop
> implementations. Operators that were split into several hardware-alignment
> special cases (e.g. `beco_mat_mult` with `_fastest/_arows_opt/...`) collapse
> into a single naive implementation.

## Linux + gcc

```bash
cd nn/beco/Simulation
mkdir build
cd build
cmake ..
make -j16
./beco_simulator
```

## Windows + gcc (MinGW)

```bash
cd nn/beco/Simulation
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
mingw32-make.exe -j16
.\beco_simulator.exe
```

## Windows + MSVC

```bat
cd nn/beco/Simulation
mkdir build
cd build
cmake ..
```

Then:

1. Open the generated Visual Studio project (`ALL_BUILD.vcxproj`).
2. In Solution Explorer, right-click **beco_simulator** -> **Set as StartUp
   Project**.
3. Run.

