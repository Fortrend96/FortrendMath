# FortrendMath

A cross-platform educational C++23 mathematics
library for computer graphics and rendering engines.

## Current features

- Three-dimensional points and vectors.
- Basic vector arithmetic.
- Point translation and displacement.
- Type-safe mathematical operations.
- GoogleTest unit tests.

- Three-dimensional cross product.
- Scalar triple product and signed volume.
- Triangle area computation.
- Checked unit normal computation.
- Triangle winding orientation.
- Degenerate geometry handling.
- Scale-aware normal computation.

- Three-dimensional basis representation.
- Local-to-world vector conversion.
- World-to-local conversion for non-singular bases.
- Orthonormal basis validation.
- Modified Gram-Schmidt orthonormalization.
- Near-degenerate basis rejection.
- Explicit failure handling.
- Automated round-trip tests.

- Type-safe affine point operations.
- Point and vector linear interpolation.
- Extrapolation support.
- Barycentric triangle point construction.
- Convex combination weight validation.
- Translation equivariance tests.
- Compile-time point and vector operation checks.

- Manhattan (L1) vector norm.
- Chebyshev (L-infinity) vector norm.
- Manhattan and Chebyshev point distances.
- Norm inequality verification.
- Cauchy-Schwarz inequality tests.
- Metric symmetry and translation invariance tests.

- Numerically stable Euclidean vector length.
- Scale-independent vector normalization.
- Zero and non-finite vector rejection.
- Extreme-scale and subnormal input tests.
- Floating-point precision experiments.
- Large-world coordinate precision tests.

- Degree and radian conversion.
- Angle wrapping.
- Rotation around the Z axis.
- XY heading calculation.
- Spherical orbit coordinates.
- Rotation invariants and orbit radius tests.

- Fixed-size 2x2, 3x3 and 4x4 matrices.
- Row-major matrix storage.
- Matrix element access.
- Identity matrix construction.
- Matrix-matrix multiplication.
- Matrix-vector multiplication.
- Homogeneous coordinate transformation examples.
- Transformation order and identity tests.
- Compile-time matrix arithmetic checks.

- Determinants of 2x2, 3x3 and 4x4 matrices.
- Compile-time determinant evaluation.
- Numerical rank estimation.
- Matrix scale normalization.
- Gaussian elimination with partial pivoting.
- Singular transformation analysis.
- Reflection and orientation checks.
- Tolerance-dependent rank estimation tests.

## Technology stack

- C++23
- CMake
- Conan 2
- GoogleTest

## Build on Windows

Run the following commands in Developer PowerShell
for Visual Studio 2022:

```powershell
conan install . `
    -s:h build_type=Debug `
    -s:h compiler.cppstd=23 `
    -s:h arch=x86_64 `
    -c "tools.cmake.cmaketoolchain:generator=Visual Studio 17 2022" `
    --build=missing

cmake --preset conan-default
cmake --build --preset conan-debug
```

## Run tests

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

## Project structure

- `include/` - Public API.
- `src/` - Library implementation.
- `examples/` - Usage examples.
- `tests/` - Automated tests.

## Current limitations

This is an educational library under development.
The first version implements basic point and vector
arithmetic. Numerical robustness, transformations,
advanced geometry, and performance optimization
will be introduced in subsequent lessons.