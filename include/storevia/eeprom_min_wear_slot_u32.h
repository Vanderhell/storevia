#ifndef STOREVIA_API_EEPROM_MIN_WEAR_SLOT_U32_H
#define STOREVIA_API_EEPROM_MIN_WEAR_SLOT_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the first slot with the smallest unsigned wear count.
 * Requires 1 <= count <= SIZE_MAX and valid readable values[0..count).
 * index must be non-null and not overlap values. Failure leaves *index unchanged.
 */
bool storevia_eeprom_min_wear_slot_u32(const uint32_t *values, size_t count,
                                 size_t *index);

#ifdef __cplusplus
}
#endif

#endif /* STOREVIA_API_EEPROM_MIN_WEAR_SLOT_U32_H */
