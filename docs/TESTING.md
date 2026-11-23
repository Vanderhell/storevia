# Storevia Testing

## Reproduce the strict C99 host checks

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DBUILD_ARCHIVED_MODULE_TESTS=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

The same commands with a separate `build-release` directory and
`-DCMAKE_BUILD_TYPE=Release` run the Release configuration. Test targets keep
assertions active in Release (`-UNDEBUG` or `/UNDEBUG`).

## Direct API test map

| Public API | Direct root test | Cases |
|---|---|---|
| `pc_dma_chunk_count_u32` | `tests/2301_dma-chunk-count-u32_differential.c` | Empty transfer, zero chunk rejection, edge values, 1,000,000 seeded cases and quotient invariants |
| `pc_dma_last_chunk_u32` | `tests/2302_dma-last-chunk-u32_differential.c` | Empty/invalid inputs, exact multiples, partial chunks, 1,000,000 seeded cases |
| `pc_dma_descriptor_span_u32` | `tests/2309_dma-descriptor-span-u32_differential.c` | Descriptor bounds, final partial chunk, output-pointer alias rejection, 1,000,000 seeded cases |
| `pc_opt_stagnation_count_u32` | `tests/4436_opt-stagnation-count-u32_test_stagnation_count.c` | Reset/increment transitions, saturation, NULL and 1,000,000 deterministic updates |
| `pc_eeprom_min_wear_slot_u32` | `tests/4727_eeprom-min-wear-slot-u32_test.c` | Empty/single/multiple values, ties, extrema, NULL and 100,000 seeded arrays |
| `pc_eeprom_max_wear_slot_u32` | `tests/4728_eeprom-max-wear-slot-u32_test.c` | Empty/single/multiple values, ties, extrema, NULL and 100,000 seeded arrays |
| `pc_pool_block_index_u32` | `tests/4801_pool-block-index-u32_test_c.c` | Alignment, zero parameters, out-of-range indices and 100,000 seeded cases |

In addition, the same seven original module test programs are registered as
separate `module_*` CTest entries when `BUILD_ARCHIVED_MODULE_TESTS=ON`. They
are retained as provenance and duplicate basic/differential coverage; the
seven root tests above are the canonical direct API tests.

## Current host execution (2026-11-23)

- GCC 16.1.0 strict C99, Debug: **14/14 CTest entries PASS**.
- GCC 16.1.0 strict C99, Release: **14/14 PASS**.
- Clang 22.1.8 strict C99, Debug: **14/14 PASS**.
- Clang 22.1.8 strict C99, Release: **14/14 PASS**.
- MSVC 19.44 / Visual Studio 2022, Debug: **14/14 PASS**.
- MSVC 19.44 / Visual Studio 2022, Release: **14/14 PASS**.
- GCC 13.3.0 on Ubuntu 24.04 via WSL, ASan: **14/14 PASS**.
- GCC 13.3.0 on Ubuntu 24.04 via WSL, UBSan: **14/14 PASS**.
- The seven implementation translation units also compiled with strict GCC and Clang through `storevia_module_sources`.

The complete Collection II host matrix now passes: GCC and Clang Debug/Release
were run across all 17 projects; MSVC Debug/Release and GCC ASan/UBSan were
verified by a combination of local runs and the corresponding private
repository GitHub Actions jobs. Storevia's rows above were executed locally.

## ESP32-S3

- Historical COM36 ESP32-S3 result: `STOREVIA_ALL7_PASS`, seven root CTest
  programs passed on 2026-11-19. The seven root programs map one-to-one to the
  APIs in the table above.
- That hardware firmware predates the additional 100,000-case EEPROM tests
  added on 2026-11-23; those added cases have host-only verification so far.
- Current device inventory on 2026-11-23 found only COM1; COM36 was not
  connected. Current expanded test firmware was therefore **NOT RUN** on HW.
- Historical binary and whole-sketch static RAM are recorded in
  `../../validation/esp32-results.csv`; they are test-firmware metrics, not
  isolated library footprint. Per-API cycles and stack usage are NOT MEASURED.
