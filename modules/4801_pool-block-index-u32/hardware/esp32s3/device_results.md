# ESP32-S3 device validation

- Device: ESP32-S3, 240 MHz, COM36; Arduino ESP32 core 3.3.10. Firmware compiled to 278,463 bytes program storage with 21,436 bytes reported globals, uploaded and flash-verified.
- Three deterministic sessions × 50,012 calls = 150,036 calls; zero mismatches against an independent Python quotient/remainder contract oracle.
- Coverage per session: exact boundaries and indexes, aligned and misaligned offsets, zero block size/count, final valid and first invalid pool positions, `UINT32_MAX` offsets/sizes/counts, null output, and 50,000 seeded full-width tuples. Output sentinel preservation was checked for every failure.
- Timing at 240 MHz: mixed-case mean 0.14365–0.14421 microseconds/call; worst observed 1,114 cycles (4.64 microseconds). Timer excludes serial transfer.
- Stability: all 150,036 calls completed over three serial sessions without reset, timeout, or mismatch.
- This validates offset-to-index mapping only; it does not access backing pool memory or establish that the caller allocated a pool of the claimed extent. Reproduce with `verify_device.py COM36`.
