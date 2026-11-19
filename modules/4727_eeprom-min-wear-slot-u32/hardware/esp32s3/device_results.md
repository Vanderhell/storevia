# ESP32-S3 device results

- Target: ESP32-S3 revision v0.2, USB Serial/JTAG, CPU configured to 240 MHz.
- Build: Arduino ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc`; compile PASS. Sketch flash image: 278,992 bytes (Arduino reports 278,843 bytes / 21% program storage); global variables: 21,692 bytes, including a fixed 64-element input buffer.
- Upload: PASS on COM36; esptool verified written data.
- Device run: 119,535 valid calls: exhaustive arrays of length 1..6 over values 0..4 (19,530 arrays), unsigned/tie boundaries, and 100,000 seeded full-width arrays of lengths 1..64.
- Oracle: Python exact unsigned lexicographic minimum `(value,index)`, independently enumerated. The minimum index agrees with first-occurrence tie contract. Both order-sensitive device digests matched: `0x698bcd0ba2bbf214` and `0xac339231529cda7f`.
- Timing: mean 480.081 cycles per call; maximum observed 5,405 cycles at 240 MHz. Time scales linearly with count; this sample uses 1..64 entries and does not establish WCET for longer caller-supplied arrays.
- Host suite rerun: 6 passed (3.31 s), including a separate 100,000-array seeded differential test.
- Device limitations: the firmware buffer caps test lengths at 64; null pointer/zero count are tested on host, since the normal device protocol intentionally sends only valid nonempty arrays. No EEPROM was written; only the candidate function was exercised.
