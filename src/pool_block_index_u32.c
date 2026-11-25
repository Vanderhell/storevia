#include <storevia/pool_block_index_u32.h>
#include <stddef.h>

bool storevia_pool_block_index_u32(uint32_t offset_bytes, uint32_t block_size_bytes,
                             uint32_t block_count, uint32_t *index)
{
    uint32_t quotient;
    if (index == NULL || block_size_bytes == 0u || block_count == 0u) return false;
    if (offset_bytes % block_size_bytes != 0u) return false;
    quotient = offset_bytes / block_size_bytes;
    if (quotient >= block_count) return false;
    *index = quotient;
    return true;
}
