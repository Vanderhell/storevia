# Storevia Performance and Memory

## Historical ESP32-S3 project build

The historical COM36 test firmware reported a binary size of **314,288 bytes**
and static RAM of **22,200 bytes** on 2026-11-19. The static RAM value is
whole-sketch accounting and includes the test harness and Arduino/ESP32
runtime. Neither value isolates Storevia.

The recorded hardware run used an ESP32-S3 revision 0.2 configured at 240 MHz,
16 MB flash and 8 MB PSRAM. The current board is disconnected, so there is no
new firmware measurement for the expanded tests.

## Not measured

- Per-API cycle counts or latency distributions.
- Isolated library flash contribution.
- Isolated static RAM contribution.
- Measured stack high-water or a proven stack bound.

Do not quote whole-firmware size as library footprint. No timing, RAM, flash,
or stack guarantee is made from the available evidence.
