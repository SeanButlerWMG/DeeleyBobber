# DeeleyBobber

A starter project for physics programming in C++. It opens a 3D window using
[threepp](https://github.com/markaren/threepp) (a C++ port of three.js), so you
can spend your time on the physics instead of on graphics setup.

## What you need

- Windows with **Visual Studio 2026** (install the *Desktop development with C++* workload)
- Or **VS Code** with the *C/C++* and *CMake Tools* extensions, plus Visual Studio 2026 for the compiler

threepp is already included in `external/threepp`, so there is nothing else to download.

## Build and run

From a terminal in this folder:

```
cmake --preset vs2026
cmake --build --preset debug --target DeeleyBobber
build\vs2026\Debug\DeeleyBobber.exe
```

The first build takes a few minutes because it compiles threepp. After that, builds are quick.
In VS Code, pick the `vs2026` preset when CMake Tools asks, then press **F7** to build.

You should see an orange cube spinning above a grid. Drag with the mouse to orbit and scroll to zoom.

## Where to start

Everything happens in [src/main.cpp](src/main.cpp). The important part is the loop:

```cpp
canvas.animate([&] {
    const float dt = clock.getDelta();   // seconds since the last frame
    // update your physics here, using dt
    renderer.render(*scene, *camera);
});
```

This loop runs once per frame. `dt` is the time step: multiply rates by `dt` so
motion runs at the same speed however fast the computer is.

## First exercises

1. **Falling cube:** give the cube a velocity, add gravity (`-9.81` m/s² in y) every frame, and update its position.
2. **Bounce:** when the cube reaches the floor (y = 0.5), flip its vertical velocity. Then lose a little energy on each bounce.
3. **Many bodies:** put your position/velocity data in a `struct`, keep a `std::vector` of them, and draw a sphere for each.
4. **Integrators:** compare Euler and semi-implicit Euler with a spring. Which one gains energy?
