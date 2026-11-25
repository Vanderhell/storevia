#ifndef STOREVIA_API_POOL_BLOCK_INDEX_U32_H
#define STOREVIA_API_POOL_BLOCK_INDEX_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert an exact block-aligned byte offset to its zero-based block index.
 * block_size_bytes and block_count must be nonzero, and offset/block_size
 * must be less than block_count. Failure leaves *index unchanged. */
/* Map a byte offset from the start of a fixed-block pool to its block index.
 * Requires nonzero block_size/count, an exact block boundary, and index<count.
 * On failure returns false without changing *index. */
bool storevia_pool_block_index_u32(uint32_t offset_bytes, uint32_t block_size_bytes,
                             uint32_t block_count, uint32_t *index);

#ifdef __cplusplus
}
#endif

#endif /* STOREVIA_API_POOL_BLOCK_INDEX_U32_H */
