#include <storevia/opt_budget_remaining_u32.h>

uint32_t storevia_opt_budget_remaining_u32(uint32_t budget, uint32_t consumed)
{
    return consumed >= budget ? UINT32_C(0) : budget - consumed;
}
