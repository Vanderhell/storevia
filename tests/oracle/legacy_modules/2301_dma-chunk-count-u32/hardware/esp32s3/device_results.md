# ESP32-S3 device results: `rm_dma_chunk_count_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The sketch calls the integrated production C source. A Python arbitrary-precision oracle calculates `n // c + (n % c != 0)` for positive chunk size and checks false status plus unchanged sentinel for zero divisor or null output.
- Each run includes all 65,536 pairs in `[0,255]^2` (with zero divisor included), all 8×8 combinations of uint32 edge values in both null-output modes, and 30,000 seeded full-width random pairs. Three seeds/runs were used.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 95,664 | 0 | 0.12091 µs | 1,107 |
| 2 | 95,664 | 0 | 0.12061 µs | 1,111 |
| 3 | 95,664 | 0 | 0.12090 µs | 1,111 |
| Total | 286,992 | 0 | — | — |

Every status, count, and invalid-input sentinel matched. Maximum observed cycles are measurements, not a formal WCET guarantee.

## Footprint

Complete Arduino serial harness: 278,419 bytes flash and 21,436 bytes global RAM. This includes Arduino runtime, USB serial, and test protocol; it is not the isolated primitive's footprint.

## Purpose and category

Category: checked sizing / transfer planning. Computes the number of fixed-maximum-size chunks needed for a transfer, such as DMA descriptors, packet fragments, or flash-page operations.

## Limitations

Device trials sample the full uint32 domain rather than exhaust it. The helper does not validate DMA alignment, address windows, descriptor limits, or peripheral-specific zero-length semantics. Measured call time includes only the cycle-counter bracket around the function and does not establish WCET.
