# Boid Aquarium — Ubisoft NEXT 2026 (3rd Place)

Ubisoft Toronto NEXT 2026 Submission for the theme 'Simulate a large number of entities', with post-submission performance improvements because I was bored, and a hacked-together web port (via Emscripten <3).

Simulates ~100k+ CPU-driven 3D boids on my M1 MacBook Pro, at 60FPS.

### Try the Web Version: https://polarvoid.itch.io/boid-aquarium [EXPERIMENTAL]

![Thousands of Boids swimming through swaying seaweed](static/boids_swim.gif)

**Boid Aquarium** uses an early version of iris, a framework I'm building based on data-oriented principles, primarily with regard to data ownership, memory allocation, and type safety.

# Memory Architecture
Where possible and convenient, allocations are made via linear/bump arena allocators, and referenced via slices (spans) into contiguous memory. This was done to maximize cache utilization, especially due to the CPU-heavy constraint on account of the Ubisoft API.

Most objects are simple plain-old-data structs that can be constructed and stored in these arenas safely, without requiring additional cleanup.

## Span
In lieu of STL spans due to C++17, a simple `Span<T>` allows passing around references to memory. Its design is loosely based on reference `std::span` from newer C++ versions.

An alias called `ReadOnlySpan<T>` exists for `Span<const T>` to aid clarity.

## ArenaAllocator
This serves as the primary storage method, allowing fast allocations and especially deallocations.
Primary methods include:

| Method                | Return Type       | Description                                                                       |
|-----------------------|-------------------|-----------------------------------------------------------------------------------|
| `PushArray<T>`        | `Span<T>`         | Allocates and zeroes an aligned chunk of memory, returning a Span to the contents |
| `PushArrayNonZero<T>` | `Span<T>`         | Like `PushArray` without zeroing memory                                           |
| `Push<T>`             | `T*`              | Push a single element of type `T`, aligned and zeroed                             |
| `PushNonZero<T>`      | `T*`              | Like `Push` without zeroing memory                                                |
| `GetScopedMarker`     | `TempArenaMarker` | Returns an RAII-based object that resets arena pointer when it goes out of scope  |
| `Pop`                 | void              | Rewind arena pointer by given bytes                                               |

`TempArenaMarker` is an internal class that disallows moves and copies and only allows construction by an `ArenaAllocator` (via friend class).

# Building
## Dependencies

### CMake (4.0+)
Requires CMake (version 4.0+) on all targets.

Ensure a compatible version of CMake is installed and accessible by:
```shell
cmake --version # Should say 'cmake version 4.x.x'
```

### OPTIONAL: Emscripten SDK (web only)
Ensure Emscripten is set up and activated by following setup instructions here: https://github.com/emscripten-core/emsdk

After a version of the SDK has been installed and activated, ensure the tools are available on the PATH via:
```shell
emcc --version
```

> ### NOTE
> This repo includes a vendored SDL3 (via submodule), used for non-Windows targets.

## Step 0: Clone and/or Update
```shell
git clone --recursive https://github.com/alvinphilips/boid-aquarium.git
```
If already checked out, run the following to ensure submodules are up-to-date:
```shell
git pull
git submodule update --init
```

## Step 1: Run CMake
### Using Convenience Scripts (Recommended)
Scripts to generate the project are available via `generate-macos.sh`, `generate-windows.bat`, and `generate-web.(sh/bat)`. These build the project into a subdirectory within the `build` directory.

These set CMAKE_BUILD_TYPE to Release on macos and web builds, and use emcmake automatically on web.

### Manually
First create and navigate to a build directory:
```shell
mkdir build
cd build
```

Run (em)cmake from within the build directory:
```shell
[emcmake] cmake .. -DCMAKE_BUILD_TYPE=Release
```

## Step 2: Compile
### Windows (Visual Studio)
Open the generated Solution file in build/win64 (or similar) and build and run your project from within Visual Studio.

### macOS
On macOS, an additional 'run' target is provided:
```shell
make all

# and then
make run
```

### Web (Emscripten)
Build the project via your configured toolchain or by simply:
```shell
cmake --build .
```

## Step 3: Run (and Profit??)
Simply run your generated executable in case of non-web targets.

To ensure paths to external data are correct, they should be run from the root directory of the project if choosing to use them.

### Test Web Application
To test web builds, Emscripten provides a useful tool to run a local server:
```shell
emrun Game.html
```

Additionally, the default Emscripten-generated Game.html file can be replaced by the one found in `/static` for a minimalist, full-screen experience. This was adapted from a template by [Thomas Hope](https://thope.xyz/2021/itch-io-wasm.html).