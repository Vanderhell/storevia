# Functional guide

Storevia contains small deterministic helpers for storage and transfer bookkeeping:

- **DMA chunking:** count chunks, describe one descriptor, and calculate the final chunk size.
- **EEPROM wear selection:** choose a minimum- or maximum-wear slot with deterministic tie behavior.
- **Memory pool indexing:** convert a byte offset to a block index under the documented alignment and capacity rules.
- **Optimization state:** maintain a caller-owned stagnation counter.
- **Budget arithmetic:** return unused unsigned work budget with saturation at zero.

Each operation is independently includable through its public header. Use [API Reference](API_REFERENCE.md) and the header contract for supported domains and errors.
