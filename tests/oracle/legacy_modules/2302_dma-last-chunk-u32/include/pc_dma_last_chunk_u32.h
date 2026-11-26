#ifndef RM_DMA_LAST_CHUNK_U32_H
#define RM_DMA_LAST_CHUNK_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_dma_last_chunk_u32(uint32_t total_bytes,uint32_t chunk_size,uint32_t *out_last_bytes);
#endif
