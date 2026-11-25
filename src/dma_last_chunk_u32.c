#include <storevia/dma_last_chunk_u32.h>
#include <stddef.h>
bool storevia_dma_last_chunk_u32(uint32_t total_bytes,uint32_t chunk_size,uint32_t *out_last_bytes){uint32_t rem;if(out_last_bytes==NULL||total_bytes==0u||chunk_size==0u)return false;rem=total_bytes%chunk_size;*out_last_bytes=rem==0u?chunk_size:rem;return true;}
