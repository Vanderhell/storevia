#include "roundmath/rm_opt_budget_remaining_u32.h"

uint32_t rm_opt_budget_remaining_u32(uint32_t budget, uint32_t consumed)
{
    return consumed >= budget ? 0u : budget - consumed;
}
