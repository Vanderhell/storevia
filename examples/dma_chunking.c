#include <storevia/dma_chunk_count_u32.h>
#include <storevia/dma_descriptor_span_u32.h>

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t count = 0u;
    uint32_t offset = 0u;
    uint32_t length = 0u;

    if (!storevia_dma_chunk_count_u32(UINT32_C(1000), UINT32_C(256), &count) ||
        !storevia_dma_descriptor_span_u32(UINT32_C(1000), UINT32_C(256),
                                           count - 1u, &offset, &length)) {
        return 1;
    }
    (void)printf("%" PRIu32 " chunks; final span starts at %" PRIu32
                 " and contains %" PRIu32 " bytes\n", count, offset, length);
    return 0;
}
