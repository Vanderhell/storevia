#ifndef STOREVIA_OPT_BUDGET_REMAINING_U32_H
#define STOREVIA_OPT_BUDGET_REMAINING_U32_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the unused budget, saturating at zero when consumed >= budget. */
uint32_t storevia_opt_budget_remaining_u32(uint32_t budget, uint32_t consumed);

#ifdef __cplusplus
}
#endif

#endif /* STOREVIA_OPT_BUDGET_REMAINING_U32_H */
