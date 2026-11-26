# Testing Storevia

## Strict C99 checks

```sh
cmake -S . -B build -DSTOREVIA_BUILD_TESTS=ON -DSTOREVIA_BUILD_ARCHIVED_MODULE_TESTS=ON -DSTOREVIA_BUILD_MODULE_SOURCE_CHECKS=ON -DSTOREVIA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build -C Debug --output-on-failure
```

Repeat in a separate build directory using `-DCMAKE_BUILD_TYPE=Release`. CMake test targets keep `assert`-based checks active under `NDEBUG`; the new budget test uses explicit checks. The CMake test suite checks each public header separately and includes the aggregate header from C++.

## Current source revision results (2026-11-26)

All compiler results use strict warnings and include all 7 preserved oracle tests, all 8 direct public-operation tests, 8 header checks, and a C++ aggregate-header test (**24 CTest entries**):

| Toolchain | Debug | Release |
|---|---:|---:|
| GCC 16.1.0 | PASS 24/24 | PASS 24/24 |
| MSVC 19.42.34444 | PASS 24/24 | PASS 24/24 |
| ClangCL 19.1.5 | PASS 24/24 | PASS 24/24 |

The preserved module implementation compile target passed in each configuration. The installed `find_package()` C consumer passes 1/1 and calls both a transfer operation and the restored remaining-budget operation.

GCC AddressSanitizer and UndefinedBehaviorSanitizer: **NOT RUN**. A compiler/runtime link probe failed because this Windows GCC package cannot find `-lasan` or `-lubsan`. GitHub Actions run [45861529459](https://github.com/Vanderhell/storevia/actions/runs/45861529459) for commit `a6ea34eb35cb7b974a5478a171303a43371df58e` had all eight jobs fail before steps. GitHub reports an account payment/spending-limit restriction. No remote build or test ran.

## Hardware

Current-revision ESP32-S3 API validation: **HW NOT VERIFIED**. Historical hardware reports are preserved in test archives and do not validate this namespaced source revision. Per-API cycles and isolated flash, static RAM and stack are **NOT MEASURED**.
