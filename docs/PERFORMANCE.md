# Performance measurements

## ESP32-S3 validation build (2026-12-08)

- Target: ESP32-S3 at 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; test checks retained.
- Hardware test programs: 9/9 passed.
- Validation application image: 183,200 bytes, including ESP-IDF runtime and validation harness; this is not isolated Storevia library size.
- Per-operation cycle counts: NOT MEASURED.
- Isolated library flash, static RAM and stack usage: NOT MEASURED.
- Main-task stack configured at 24,576 bytes; this is not measured consumption or a proven bound.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **407 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `8` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `storevia_dma_chunk_count_u32` | 1065564 | 50 | 38 | 1517 |
| `storevia_dma_descriptor_span_u32` | 1004224 | 62 | 46 | 1510 |
| `storevia_dma_last_chunk_u32` | 1065564 | 50 | 42 | 1515 |
| `storevia_eeprom_max_wear_slot_u32` | 100005 | 219 | 42 | 1746 |
| `storevia_eeprom_min_wear_slot_u32` | 100005 | 219 | 43 | 1692 |
| `storevia_opt_budget_remaining_u32` | 1000050 | 34 | 34 | 1470 |
| `storevia_opt_stagnation_count_u32` | 2131080 | 47 | 37 | 1481 |
| `storevia_pool_block_index_u32` | 100003 | 49 | 49 | 1483 |
