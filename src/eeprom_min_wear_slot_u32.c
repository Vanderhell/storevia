#include <stddef.h>
#include <storevia/eeprom_min_wear_slot_u32.h>

bool storevia_eeprom_min_wear_slot_u32(const uint32_t *values, size_t count,
                                 size_t *index)
{
    size_t best;
    size_t i;

    if (values == NULL || index == NULL || count == 0u) {
        return false;
    }
    best = 0u;
    for (i = 1u; i < count; ++i) {
        if (values[i] < values[best]) {
            best = i;
        }
    }
    *index = best;
    return true;
}
