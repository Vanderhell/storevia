# ESP32-S3 device results

- Target: ESP32-S3 revision v0.2, USB Serial/JTAG, CPU configured to 240 MHz.
- Build: Arduino ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc`; compile PASS. Sketch flash image: 278,992 bytes (Arduino reports 278,843 bytes / 21% program storage); global variables: 21,692 bytes, including a fixed 64-element input buffer.
- Upload: PASS on COM36; esptool verified written data.
- Device run: 119,535 valid calls: exhaustive arrays of length 1..6 over values 0..4 (19,530 arrays), unsigned/tie boundaries, and 100,000 seeded full-width arrays of lengths 1..64.
- Oracle: Python exact unsigned lexicographic maximum with first-index tie order. Both order-sensitive device digests matched: `0x3b4e7271d12e28bf` and `0xc37310fa4b6b1325`.
- Timing: mean 477.536 cycles per call; maximum observed 5,371 cycles at 240 MHz. Cost scales linearly with count; these measurements cover arrays of length 1..64 only.
- Host suite rerun: 6 passed (3.42 s), including a separate 100,000-array seeded differential test.
- Device limitations: null pointer/zero count are host-tested; device protocol deliberately sends only valid nonempty arrays. No EEPROM writes were performed.
