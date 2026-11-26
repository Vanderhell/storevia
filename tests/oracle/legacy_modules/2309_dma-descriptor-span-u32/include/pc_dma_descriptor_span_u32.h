#ifndef RM_DMA_DESCRIPTOR_SPAN_U32_H
#define RM_DMA_DESCRIPTOR_SPAN_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_dma_descriptor_span_u32(uint32_t total_bytes,uint32_t max_chunk_bytes,uint32_t descriptor_index,uint32_t *out_offset,uint32_t *out_length);
#endif
