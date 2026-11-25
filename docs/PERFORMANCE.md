# Performance and memory

Per-API ESP32-S3 cycle measurements: **NOT MEASURED** for the current revision. Isolated library flash, static RAM, and stack usage: **NOT MEASURED**.

Historical complete test firmware size is not presented as Storevia-only footprint. No execution-time or stack bound is claimed based on host runs or a single firmware build.

Future measurements should record the board and CPU clock, exact compiler and optimization flags, representative and boundary inputs, repetition count, benchmark overhead, and minimum/median/maximum cycle counts. Report isolated library bytes separately from runtime and test harness. Treat a stack watermark as an observation, not a proven maximum.
