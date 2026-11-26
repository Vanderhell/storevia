#ifndef RM_OPT_STAGNATION_COUNT_U32_H
#define RM_OPT_STAGNATION_COUNT_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Update caller-owned consecutive no-improvement count. An improvement resets
 * to zero; otherwise it increments with saturation at UINT32_MAX. */
bool pc_opt_stagnation_count_u32(uint32_t *count, bool improved);

#endif
