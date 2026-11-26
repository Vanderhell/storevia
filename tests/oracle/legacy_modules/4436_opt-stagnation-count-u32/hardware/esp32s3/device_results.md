# ESP32-S3 device results

- Target: ESP32-S3 v0.2, 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36.
- Firmware compiled successfully: 278,535 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- A first harness version received each transition in a separate USB API call and did not return within its 120-second host timeout. The harness was changed to receive bounded 256-byte chunks and apply the primitive to each byte individually; the primitive and tested transition sequence were unchanged.
- Three non-null state runs passed: 1,000,000 transitions with a deterministic improvement every 997 steps (final count 8); 100,000 non-improvement transitions from UINT32_MAX-1 (saturated at UINT32_MAX); and four transitions from UINT32_MAX with sequence [0,0,1,0] (final count 1).
- Null-state rejection passed with zero transitions and preserved the local sentinel state 12,345. Total tested transitions: 1,100,004, plus the null-pointer case.
- Measured means at 240 MHz: 292.926 cycles/transition (~1.221 us) for the million-step pattern, 296.741 cycles (~1.236 us) for the 100,000-step run, 193.5 cycles for the four-step run, and 9 cycles for the zero-step call. USB transport and loop overhead are excluded; observed means are not WCET bounds.
- All returned states and status values matched the independent Python integer state model. A separate rerun after the harness change passed all cases.
