# Storevia API reference

Storevia exports **8 C99 functions** in the `storevia_` namespace. This reference records each function's representation, accepted inputs, failure behavior and direct test. Inputs and outputs are caller-owned. There is no required heap or operating-system service.

## DMA and transfer calculations

### `storevia_dma_chunk_count_u32`

- Header: [`dma_chunk_count_u32.h`](../include/storevia/dma_chunk_count_u32.h)
- Signature: `bool storevia_dma_chunk_count_u32(uint32_t total_bytes, uint32_t chunk_size, uint32_t *out_count);`
- Returns the ceiling of `total_bytes / chunk_size`; zero total is valid and produces zero. `chunk_size` and output pointer must be nonzero/non-NULL. On failure, output is unchanged.
- Test: [`dma_chunk_count_u32_differential.c`](../tests/dma_chunk_count_u32_differential.c), including boundary cases and one million seeded comparisons against a widened quotient reference.

### `storevia_dma_last_chunk_u32`

- Header: [`dma_last_chunk_u32.h`](../include/storevia/dma_last_chunk_u32.h)
- Signature: `bool storevia_dma_last_chunk_u32(uint32_t total_bytes, uint32_t chunk_size, uint32_t *out_last_bytes);`
- Requires positive total and chunk sizes and a non-NULL output. Returns the remainder, or the full chunk size when division is exact. On failure, output is unchanged.
- Test: [`dma_last_chunk_u32_differential.c`](../tests/dma_last_chunk_u32_differential.c), including boundaries, invalid inputs, output preservation and one million deterministic cases.

### `storevia_dma_descriptor_span_u32`

- Header: [`dma_descriptor_span_u32.h`](../include/storevia/dma_descriptor_span_u32.h)
- Signature: `bool storevia_dma_descriptor_span_u32(uint32_t total_bytes, uint32_t max_chunk_bytes, uint32_t descriptor_index, uint32_t *out_offset, uint32_t *out_length);`
- Requires positive total and maximum chunk sizes. Index must be below the ceiling chunk count. Both outputs must be non-NULL, distinct, and refer to non-overlapping `uint32_t` objects. Returns the descriptor's byte offset and length; the final descriptor may be shorter. Failure preserves both outputs.
- Test: [`dma_descriptor_span_u32_differential.c`](../tests/dma_descriptor_span_u32_differential.c), with a widened exact reference, boundaries, invalid indices, alias rejection, failure preservation and one million seeded cases.

## Storage and optimization state

### `storevia_eeprom_min_wear_slot_u32`

- Header: [`eeprom_min_wear_slot_u32.h`](../include/storevia/eeprom_min_wear_slot_u32.h)
- Signature: `bool storevia_eeprom_min_wear_slot_u32(const uint32_t *values, size_t count, size_t *index);`
- Requires a readable array with `count > 0` and a non-NULL output index that does not overlap the array. Selects the first minimum; failure preserves the output.
- Test: [`eeprom_min_wear_slot_u32_test.c`](../tests/eeprom_min_wear_slot_u32_test.c), with extrema, ties, invalid parameters and 100,000 deterministic array/reference comparisons.

### `storevia_eeprom_max_wear_slot_u32`

- Header: [`eeprom_max_wear_slot_u32.h`](../include/storevia/eeprom_max_wear_slot_u32.h)
- Signature: `bool storevia_eeprom_max_wear_slot_u32(const uint32_t *values, size_t count, size_t *index);`
- Requires a readable array with `count > 0` and a non-NULL output index that does not overlap the array. Selects the first maximum; failure preserves the output.
- Test: [`eeprom_max_wear_slot_u32_test.c`](../tests/eeprom_max_wear_slot_u32_test.c), with extrema, ties, invalid parameters and 100,000 deterministic array/reference comparisons.

### `storevia_opt_stagnation_count_u32`

- Header: [`opt_stagnation_count_u32.h`](../include/storevia/opt_stagnation_count_u32.h)
- Signature: `bool storevia_opt_stagnation_count_u32(uint32_t *count, bool improved);`
- Requires a non-NULL caller-owned counter. Improvement resets it to zero; otherwise it increments with saturation at `UINT32_MAX`. Failure leaves the state unchanged.
- Test: [`opt_stagnation_count_u32_test.c`](../tests/opt_stagnation_count_u32_test.c), including transitions, saturation, NULL handling and one million deterministic updates.

### `storevia_pool_block_index_u32`

- Header: [`pool_block_index_u32.h`](../include/storevia/pool_block_index_u32.h)
- Signature: `bool storevia_pool_block_index_u32(uint32_t offset_bytes, uint32_t block_size_bytes, uint32_t block_count, uint32_t *index);`
- Block size and count must be positive. Offset must be an exact block boundary and its quotient must be less than block count. Requires non-NULL output; failure preserves it.
- Test: [`pool_block_index_u32_test.c`](../tests/pool_block_index_u32_test.c), including 100,000 deterministic cases, boundaries and output preservation.

### `storevia_opt_budget_remaining_u32`

- Header: [`opt_budget_remaining_u32.h`](../include/storevia/opt_budget_remaining_u32.h)
- Signature: `uint32_t storevia_opt_budget_remaining_u32(uint32_t budget, uint32_t consumed);`
- For all `uint32_t` input pairs, returns `budget - consumed` when `consumed < budget`, and zero otherwise. This is saturating budget arithmetic, not modular subtraction.
- Test: [`opt_budget_remaining_u32_differential.c`](../tests/opt_budget_remaining_u32_differential.c), all pairwise combinations of selected boundaries and one million seeded cases against a `uint64_t` reference.

## Hardware evidence

Current-revision ESP32-S3 API validation is **HW NOT VERIFIED**. Earlier project and budget-operation hardware reports are historical only. Per-API cycles and isolated flash, static RAM and stack measurements are **NOT MEASURED**. See [Testing](TESTING.md) and [Performance](PERFORMANCE.md).
