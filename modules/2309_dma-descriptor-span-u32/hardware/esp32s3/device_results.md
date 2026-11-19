# ESP32-S3 device results: `rm_dma_descriptor_span_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The sketch calls the isolated candidate implementation. The independent Python arbitrary-precision oracle computes the ceiling descriptor count, validates the requested index, and checks exact offset/length. Modes test null offset, null length, aliased outputs, and normal outputs; failures must preserve both sentinels.
- Each run includes 32,768 positive values across total/maximum pairs 1–32 and descriptor indices 0–31; 2,048 directed uint32 edge, pointer-mode and invalid-index combinations; plus 30,000 seeded full-width tuples.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 64,816 | 0 | 0.13884 µs | 1,115 |
| 2 | 64,816 | 0 | 0.13855 µs | 1,118 |
| 3 | 64,816 | 0 | 0.13884 µs | 1,120 |
| Total | 194,448 | 0 | — | — |

Statuses, offsets, lengths, and failure sentinels all matched. Maximum observed cycles are not a formal WCET guarantee.

## Footprint

Complete Arduino serial harness: 278,519 bytes flash and 21,436 bytes global RAM, including Arduino runtime and test transport; not candidate-only footprint.

## Purpose and category

Category: DMA descriptor planning / transfer partitioning. Maps a valid descriptor index into a relative offset and byte length, shortening only the final descriptor when the transfer is not an exact multiple.

## Limitations

Device trials sample uint32 inputs rather than exhaust them. The result is transfer-relative and does not check base-address overflow, actual buffer capacity, alignment, hardware address windows, or descriptor ownership. Timing does not establish WCET.
