#ifndef STOREVIA_API_DMA_CHUNK_COUNT_U32_H
#define STOREVIA_API_DMA_CHUNK_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Store ceil(total_bytes / chunk_size) in out_count. A zero total is valid
 * and produces zero. chunk_size and out_count must be nonzero/non-NULL.
 * Failure leaves *out_count unchanged. */
bool storevia_dma_chunk_count_u32(uint32_t total_bytes,uint32_t chunk_size,uint32_t *out_count);

#ifdef __cplusplus
}
#endif

#endif /* STOREVIA_API_DMA_CHUNK_COUNT_U32_H */
