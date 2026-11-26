#ifndef RM_EEPROM_MIN_WEAR_SLOT_U32_H
#define RM_EEPROM_MIN_WEAR_SLOT_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Return the first slot with the smallest unsigned wear count.
 * Requires 1 <= count <= SIZE_MAX and valid readable values[0..count).
 * index must be non-null and not overlap values. Failure leaves *index unchanged.
 */
bool pc_eeprom_min_wear_slot_u32(const uint32_t *values, size_t count,
                                 size_t *index);
#endif
