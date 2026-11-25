#include <storevia/opt_stagnation_count_u32.h>
#include <stddef.h>

bool storevia_opt_stagnation_count_u32(uint32_t *count, bool improved)
{
    if (count == NULL) return false;
    if (improved) {
        *count = 0u;
    } else if (*count != UINT32_MAX) {
        ++*count;
    }
    return true;
}
