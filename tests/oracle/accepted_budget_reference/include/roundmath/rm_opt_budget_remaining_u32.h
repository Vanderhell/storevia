#ifndef ROUNDMATH_RM_OPT_BUDGET_REMAINING_U32_H
#define ROUNDMATH_RM_OPT_BUDGET_REMAINING_U32_H

#include <stdint.h>

/* Return budget - consumed, saturating at zero when consumed >= budget. */
uint32_t rm_opt_budget_remaining_u32(uint32_t budget, uint32_t consumed);

#endif
