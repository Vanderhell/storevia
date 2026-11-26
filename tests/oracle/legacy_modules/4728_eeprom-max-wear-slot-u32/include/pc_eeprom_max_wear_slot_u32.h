#ifndef RM_EEPROM_MAX_WEAR_SLOT_U32_H
#define RM_EEPROM_MAX_WEAR_SLOT_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Return first slot with greatest unsigned wear. index must not overlap values.
 * Requires count>0 and readable values[0..count); failure preserves *index.
 */
bool pc_eeprom_max_wear_slot_u32(const uint32_t *values, size_t count,
                                 size_t *index);
#endif
