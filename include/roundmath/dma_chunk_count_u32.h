#ifndef RM_DMA_CHUNK_COUNT_U32_H
#define RM_DMA_CHUNK_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_dma_chunk_count_u32(uint32_t total_bytes,uint32_t chunk_size,uint32_t *out_count);
#endif
