#ifndef STOREVIA_API_OPT_STAGNATION_COUNT_U32_H
#define STOREVIA_API_OPT_STAGNATION_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Set count to zero on improvement. Otherwise increment it, saturating at
 * UINT32_MAX. count must be non-NULL; failure leaves it unchanged. */
/* Update caller-owned consecutive no-improvement count. An improvement resets
 * to zero; otherwise it increments with saturation at UINT32_MAX. */
bool storevia_opt_stagnation_count_u32(uint32_t *count, bool improved);

#ifdef __cplusplus
}
#endif

#endif /* STOREVIA_API_OPT_STAGNATION_COUNT_U32_H */
