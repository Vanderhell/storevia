# Audit summary

## Public API

- 8 callable C99 functions are declared under include/storevia/.
- Each API has a direct test.
- CMake exports the static target Storevia::Storevia and supports package installation.

## Host validation

GCC 16.1.0, MSVC 19.42.34444, and ClangCL 19.1.5 each passed 24/24 CTest entries in Debug and Release. The installed CMake package consumer passed 1/1. The remaining-budget operation has a million-case differential test and boundary coverage.

## Remaining limits

ASan and UBSan: NOT RUN. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-API timing and isolated flash, static RAM, and stack: NOT MEASURED. Test success is not an exhaustive correctness proof.