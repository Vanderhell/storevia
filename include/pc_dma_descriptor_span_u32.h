#ifndef RM_DMA_DESCRIPTOR_SPAN_U32_H
#define RM_DMA_DESCRIPTOR_SPAN_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Return the byte offset and length for descriptor_index in a transfer split
 * into chunks no larger than max_chunk_bytes. total_bytes and max_chunk_bytes
 * must be nonzero; both output pointers must be non-NULL, distinct and refer
 * to non-overlapping uint32_t objects. Failure leaves both outputs unchanged. */
bool pc_dma_descriptor_span_u32(uint32_t total_bytes,uint32_t max_chunk_bytes,uint32_t descriptor_index,uint32_t *out_offset,uint32_t *out_length);
#endif
