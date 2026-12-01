# Testing

## Run the test suite

```sh
cmake -S . -B build -DSTOREVIA_BUILD_TESTS=ON -DSTOREVIA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory with CMAKE_BUILD_TYPE=Release. Test checks remain active in both configurations. CMake also checks each public header and aggregate C++ inclusion.

## Recorded results

| Compiler | Debug | Release |
|---|---:|---:|
| GCC 16.1.0 | 24/24 PASS | 24/24 PASS |
| MSVC 19.42.34444 | 24/24 PASS | 24/24 PASS |
| ClangCL 19.1.5 | 24/24 PASS | 24/24 PASS |

The tests directly cover all 8 public APIs. The remaining-budget differential test checks one million fixed-seed inputs and boundary cases against an independent widened reference. The installed CMake package consumer passed 1/1.

ASan and UBSan: NOT RUN. ESP32-S3 API validation: HW NOT VERIFIED. Per-API cycles and isolated flash, static RAM, and stack: NOT MEASURED. Finite tests are not exhaustive proof.