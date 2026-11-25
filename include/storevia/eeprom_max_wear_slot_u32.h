#ifndef STOREVIA_API_EEPROM_MAX_WEAR_SLOT_U32_H
#define STOREVIA_API_EEPROM_MAX_WEAR_SLOT_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return first slot with greatest unsigned wear. index must not overlap values.
 * Requires count>0 and readable values[0..count); failure preserves *index.
 */
bool storevia_eeprom_max_wear_slot_u32(const uint32_t *values, size_t count,
                                 size_t *index);

#ifdef __cplusplus
}
#endif

#endif /* STOREVIA_API_EEPROM_MAX_WEAR_SLOT_U32_H */
