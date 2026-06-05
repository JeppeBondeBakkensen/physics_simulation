# Physics

Small C++ physics simulations built with CMake and raylib.

## Build

If raylib is already installed on your system:

```sh
cmake --preset debug
cmake --build --preset debug
./build/debug/physics
```

If you want the package-manager style setup, install vcpkg and set
`VCPKG_ROOT`, then use:

```sh
cmake --preset debug-vcpkg
cmake --build --preset debug-vcpkg
./build/debug-vcpkg/physics
```

## Project Layout

```text
CMakeLists.txt      # project and build definition
CMakePresets.json   # saved build configurations
vcpkg.json          # dependency manifest
src/                # simulation source files
include/            # headers, once the project grows
tests/              # tests, once reusable physics code is split out
```
