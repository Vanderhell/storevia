# ESP32-S3 device results

- Primitive: `rm_opt_budget_remaining_u32` (ACCEPTED and production-integrated), return `max(budget-consumed,0)` with unsigned uint32 inputs.
- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Tested production source. Firmware flash 278,367 bytes; globals 21,436 bytes.
- Three runs of 10,049 pairs each (30,147 total) matched the independent Python integer oracle. Every pair from seven boundary values (including 0, 1, 2^31, and UINT32_MAX) was covered, plus 30,000 seeded full-u32 pairs testing below/equal/above-budget cases.
- Mean latency was 0.0188, 0.0192, and 0.0187 us/call. Maximum observed was 72, 1,047, and 5 cycles; interrupt/measurement noise dominates these tiny timings, so they are not WCET bounds.
- Compile, upload/hash verification, and device comparisons passed. Saturation at zero is explicit; callers needing wraparound subtraction must use a different operation.
