#ifndef STOREVIA_API_DMA_LAST_CHUNK_U32_H
#define STOREVIA_API_DMA_LAST_CHUNK_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the byte length of the final chunk in a nonempty transfer. Both
 * total_bytes and chunk_size must be nonzero; out_last_bytes must be non-NULL.
 * Failure leaves *out_last_bytes unchanged. */
bool storevia_dma_last_chunk_u32(uint32_t total_bytes,uint32_t chunk_size,uint32_t *out_last_bytes);

#ifdef __cplusplus
}
#endif

#endif /* STOREVIA_API_DMA_LAST_CHUNK_U32_H */
