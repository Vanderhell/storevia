# ESP32-S3 device results: `rm_dma_last_chunk_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The sketch calls the isolated candidate C implementation. An independent Python integer oracle returns `total % chunk`, mapping exact multiples to `chunk`, and rejects empty totals, zero chunks, and null outputs while checking that the output sentinel stays unchanged.
- Each run includes all 65,536 pairs in `[0,255]^2`, all 8×8 combinations of uint32 edge values in both null-output modes, and 30,000 seeded full-width random pairs. Three deterministic seeds/runs were used.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 95,664 | 0 | 0.12355 µs | 1,109 |
| 2 | 95,664 | 0 | 0.12324 µs | 1,109 |
| 3 | 95,664 | 0 | 0.12324 µs | 1,107 |
| Total | 286,992 | 0 | — | — |

All return statuses, last-chunk sizes, and invalid-input sentinels matched. Maximum observed cycles are not a formal WCET guarantee.

## Footprint

Complete Arduino serial harness: 278,419 bytes flash and 21,436 bytes global RAM. It includes Arduino runtime, USB serial, and test protocol and is not candidate-only footprint.

## Purpose and category

Category: DMA/request sizing and packet fragmentation. Returns the length of the final chunk after splitting a nonempty transfer into fixed maximum-size pieces; useful when filling the final DMA descriptor or packet fragment.

## Limitations

Device trials sample the full uint32 input domain rather than exhaust it. Hardware alignment, descriptor capacity, peripheral boundaries, and device-specific zero-transfer semantics remain outside this helper. Measured timing is not WCET.
