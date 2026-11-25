#include <storevia/dma_chunk_count_u32.h>
#include <stddef.h>
bool storevia_dma_chunk_count_u32(uint32_t total_bytes,uint32_t chunk_size,uint32_t *out_count){uint32_t q,r;if(out_count==NULL||chunk_size==0u)return false;q=total_bytes/chunk_size;r=total_bytes%chunk_size;*out_count=q+(r!=0u);return true;}
