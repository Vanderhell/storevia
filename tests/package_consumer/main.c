#include <storevia/dma_chunk_count_u32.h>
#include <stdint.h>

int main(void)
{
    uint32_t count = 0u;
    return storevia_dma_chunk_count_u32(10u, 4u, &count) && count == 3u ? 0 : 1;
}
