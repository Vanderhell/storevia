# Storevia API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Public callable APIs in this product: **7**.

## Declarations

### `storevia_dma_chunk_count_u32`

- Header: `include/storevia/dma_chunk_count_u32.h`
- Declaration: `bool storevia_dma_chunk_count_u32(uint32_t total_bytes,uint32_t chunk_size,uint32_t *out_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Purpose: compute the number of chunks required to hold a byte count.
- Contract: `chunk_size != 0` and `out_count != NULL`; `total_bytes == 0` is valid and produces zero. The result is `floor(total_bytes/chunk_size) + (remainder != 0)`. Failure preserves the output.
- Test: `tests/2301_dma-chunk-count-u32_differential.c`; independent widened quotient reference, boundary inputs, invalid parameters and one million seeded cases. The archived duplicate is also registered.
- Hardware: historical suite-level evidence exists for a previous test firmware; it is not current revision API-level validation.

### `storevia_dma_descriptor_span_u32`

- Header: `include/storevia/dma_descriptor_span_u32.h`
- Declaration: `bool storevia_dma_descriptor_span_u32(uint32_t total_bytes,uint32_t max_chunk_bytes,uint32_t descriptor_index,uint32_t *out_offset,uint32_t *out_length);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Purpose: identify the offset and byte length of one descriptor in a chunked transfer.
- Contract: `total_bytes` and `max_chunk_bytes` must be positive; `descriptor_index` must be less than `ceil(total_bytes/max_chunk_bytes)`. Both output pointers must be non-NULL, distinct and non-overlapping. Failure preserves both outputs. The final descriptor length is the remaining byte count, bounded by the maximum chunk size.
- Test: `tests/2309_dma-descriptor-span-u32_differential.c`; widened exact reference, boundaries, invalid indices, output preservation, output alias rejection and one million seeded cases.
- Hardware: historical suite-level evidence exists for a previous test firmware; it is not current revision API-level validation.

### `storevia_dma_last_chunk_u32`

- Header: `include/storevia/dma_last_chunk_u32.h`
- Declaration: `bool storevia_dma_last_chunk_u32(uint32_t total_bytes,uint32_t chunk_size,uint32_t *out_last_bytes);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Purpose: compute the payload length of the last nonempty DMA chunk.
- Contract: `total_bytes`, `chunk_size` and `out_last_bytes` must be nonzero/non-NULL. The result is `total_bytes % chunk_size`, or `chunk_size` when evenly divisible. Failure preserves the output.
- Test: `tests/2302_dma-last-chunk-u32_differential.c`; modulo reference, boundaries, invalid inputs, output preservation and one million seeded cases.
- Hardware: historical suite-level evidence exists for a previous test firmware; it is not current revision API-level validation.

### `storevia_eeprom_max_wear_slot_u32`

- Header: `include/storevia/eeprom_max_wear_slot_u32.h`
- Declaration: `bool storevia_eeprom_max_wear_slot_u32(const uint32_t *values, size_t count, size_t *index);`
- Header description: Return first slot with greatest unsigned wear. index must not overlap values. Requires count>0 and readable values[0..count); failure preserves *index.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Purpose: select the first slot with maximum unsigned wear.
- Contract: `values` must point to `count > 0` readable `uint32_t` values. `index` must be non-NULL and not overlap the input array. Ties select the lowest index. Failure preserves `*index`.
- Test: `tests/4728_eeprom-max-wear-slot-u32_test.c`; extrema, tie behavior, invalid parameters and 100,000 deterministic array/reference comparisons.
- Hardware: historical suite-level evidence exists for a previous test firmware; it is not current revision API-level validation.

### `storevia_eeprom_min_wear_slot_u32`

- Header: `include/storevia/eeprom_min_wear_slot_u32.h`
- Declaration: `bool storevia_eeprom_min_wear_slot_u32(const uint32_t *values, size_t count, size_t *index);`
- Header description: Return the first slot with the smallest unsigned wear count. Requires 1 <= count <= SIZE_MAX and valid readable values[0..count). index must be non-null and not overlap values. Failure leaves *index unchanged.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Purpose: select the first slot with minimum unsigned wear.
- Contract: `values` must point to `count > 0` readable `uint32_t` values. `index` must be non-NULL and not overlap the input array. Ties select the lowest index. Failure preserves `*index`.
- Test: `tests/4727_eeprom-min-wear-slot-u32_test.c`; extrema, tie behavior, invalid parameters and 100,000 deterministic array/reference comparisons.
- Hardware: historical suite-level evidence exists for a previous test firmware; it is not current revision API-level validation.

### `storevia_opt_stagnation_count_u32`

- Header: `include/storevia/opt_stagnation_count_u32.h`
- Declaration: `bool storevia_opt_stagnation_count_u32(uint32_t *count, bool improved);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Purpose: maintain a caller-owned count of consecutive non-improving observations.
- Contract: `count` must be non-NULL. `improved == true` resets it to zero; otherwise it increments up to `UINT32_MAX`. Failure preserves the pointed-to state.
- Test: `tests/4436_opt-stagnation-count-u32_test_stagnation_count.c`; transition sequences, saturation, NULL and one million deterministic updates. Release assertions remain enabled by CMake.
- Hardware: historical suite-level evidence exists for a previous test firmware; it is not current revision API-level validation.

### `storevia_pool_block_index_u32`

- Header: `include/storevia/pool_block_index_u32.h`
- Declaration: `bool storevia_pool_block_index_u32(uint32_t offset_bytes, uint32_t block_size_bytes, uint32_t block_count, uint32_t *index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Purpose: map a byte offset in a fixed-size block pool to a zero-based block index.
- Contract: `block_size_bytes` and `block_count` must be nonzero; `offset_bytes` must be an exact block boundary and its quotient must be less than `block_count`. `index` must be non-NULL. Failure preserves `*index`.
- Test: `tests/4801_pool-block-index-u32_test_c.c`; 100,000 seeded cases compared with direct modulo/division conditions, boundaries and output preservation.
- Hardware: historical suite-level evidence exists for a previous test firmware; it is not current revision API-level validation.
