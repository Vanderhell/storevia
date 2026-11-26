<p align="center"><img src="assets/banner.svg" alt="Storevia"></p>

# Storevia

Storevia is a small C99 library for deterministic storage and transfer bookkeeping in embedded and systems software. It provides DMA chunk calculations, EEPROM wear-slot selection, fixed-pool indexing, caller-owned stagnation state, and saturating remaining-budget arithmetic.

## Capabilities

The library provides eight independently callable operations, each with its own public header and implementation file. The API covers transfer sizing, descriptor spans, wear-slot selection, pool indexing and saturating counter/budget bookkeeping. See the API reference for exact constraints and failure semantics.

- C99 implementation with caller-owned inputs, outputs, and state
- Separate source translation units for selective integration
- No required operating-system service or dynamic allocation

## Build and test

```sh
cmake -S . -B build -DSTOREVIA_BUILD_TESTS=ON -DSTOREVIA_BUILD_ARCHIVED_MODULE_TESTS=ON -DSTOREVIA_BUILD_MODULE_SOURCE_CHECKS=ON -DSTOREVIA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Build the optional usage example by adding `-DSTOREVIA_BUILD_EXAMPLES=ON` during configuration. Its source is [`examples/dma_chunking.c`](examples/dma_chunking.c).

For direct source integration, include the selected header under `include/storevia/` and compile its matching `src/<operation>.c`. For CMake, use `add_subdirectory()` and link `Storevia::Storevia`; after install, use `find_package(Storevia CONFIG REQUIRED)` and the same target.

```c
#include <stdint.h>
#include <storevia/dma_chunk_count_u32.h>

int main(void)
{
    uint32_t count = 0u;
    return storevia_dma_chunk_count_u32(10u, 4u, &count) && count == 3u ? 0 : 1;
}
```

## Validation status

The local GCC 16.1, MSVC 19.42, and ClangCL 19.1 Debug/Release matrix passes 24/24 tests per configuration. ASan/UBSan and exact-commit remote CI have not run. Current ESP32-S3 API-level validation: **HW NOT VERIFIED**. Per-function cycles and isolated flash, static RAM, and stack measurements: **NOT MEASURED**. See [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md).

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)
- [Changelog](CHANGELOG.md)
- [Contributing](CONTRIBUTING.md)
- [Security policy](SECURITY.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
