#include <storevia/dma_chunk_count_u32.h>
#include <storevia/opt_budget_remaining_u32.h>
#include <stdint.h>

int main(void)
{
    uint32_t count = 0u;
    return storevia_dma_chunk_count_u32(10u, 4u, &count) && count == 3u &&
        storevia_opt_budget_remaining_u32(10u, 4u) == 6u ? 0 : 1;
}
