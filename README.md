<p align="center"><img src="assets/banner.svg" alt="Storevia — Buffers, DMA, storage and transfer sizing"></p>

# Storevia

**Buffers, DMA, storage and transfer sizing.**

> **Status: imported for review; not release-ready.** Candidate assignment and current verification are provisional; see [Audit](docs/AUDIT.md).

## At a glance

- Public callable names inventoried: **7** ([API reference](docs/API_REFERENCE.md)).
- Candidate packages: **9** (`catalog/modules.csv`). Candidate count is not public API count.
- Root CTest source files: **7**; direct-call inventory **7 enabled / 0 archived-only / 0 not located**.
- C99 static library with public headers under `include/`.
- License: Apache-2.0; copyright notice: Vanderhell.

## Build and test

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

See [API reference](docs/API_REFERENCE.md), [Testing](docs/TESTING.md), [Family guide](docs/FAMILY_GUIDE.md), [Architecture and integration](docs/ARCHITECTURE.md), [Performance](docs/PERFORMANCE.md), and [Audit](docs/AUDIT.md).

## Embedded validation

Historical COM36 ESP32-S3 marker `STOREVIA_ALL7_PASS`: all seven root-test programs (one direct test per API) passed on 2026-11-19. COM36 was disconnected during the expanded 2026-11-23 validation; the added 100,000-case EEPROM tests are not HW-verified. Per-API cycles and isolated library memory are not measured.

## Suggested repository topics

`c99`, `embedded`, `no-os`, `primitivecore`, `vanderhell`, `storevia`

## License

Apache License 2.0; see [LICENSE](LICENSE) and [NOTICE](NOTICE).
