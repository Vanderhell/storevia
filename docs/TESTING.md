# Testing Storevia

## Strict C99 checks

```sh
cmake -S . -B build -DSTOREVIA_BUILD_TESTS=ON -DSTOREVIA_BUILD_ARCHIVED_MODULE_TESTS=ON -DSTOREVIA_BUILD_MODULE_SOURCE_CHECKS=ON -DSTOREVIA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build -C Debug --output-on-failure
```

Repeat in a separate directory with `-DCMAKE_BUILD_TYPE=Release`. CMake keeps test checks active under `NDEBUG` using `-UNDEBUG` or `/UNDEBUG`.

## Current revision results

- GCC 16.1.0, strict warnings, Debug and Release: **22/22 CTest PASS** for each configuration.
- GCC preserved module source compile target: **PASS**.
- GCC Release installed-package consumer: **1/1 CTest PASS**.
- Clang/MSVC Debug/Release, GCC AddressSanitizer/UndefinedBehaviorSanitizer, and remote final-commit Actions: **NOT RUN** yet.
- Each of the 7 public APIs has a direct test source listed in [API Reference](API_REFERENCE.md), with deterministic boundary/reference cases. These test files must be executed on this namespaced revision before a PASS is reported.

## Hardware

ESP32-S3 current revision API-level result: **HW NOT VERIFIED**. Historical suite-level results are not treated as this revision's hardware pass. Per-API cycle and isolated-memory metrics remain unmeasured.
