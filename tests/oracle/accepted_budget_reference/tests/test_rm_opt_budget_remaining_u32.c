#include "roundmath/rm_opt_budget_remaining_u32.h"
#include <assert.h>
#include <stdint.h>

static uint32_t state = UINT32_C(0xBADC0FFE);

static uint32_t next_u32(void)
{
    state ^= state << 13u;
    state ^= state >> 17u;
    state ^= state << 5u;
    return state;
}

int main(void)
{
    uint32_t budget, consumed, i;
    assert(rm_opt_budget_remaining_u32(0u, 0u) == 0u);
    assert(rm_opt_budget_remaining_u32(0u, UINT32_MAX) == 0u);
    assert(rm_opt_budget_remaining_u32(UINT32_MAX, 0u) == UINT32_MAX);
    assert(rm_opt_budget_remaining_u32(UINT32_MAX, UINT32_MAX) == 0u);
    assert(rm_opt_budget_remaining_u32(7u, 7u) == 0u);
    assert(rm_opt_budget_remaining_u32(7u, 8u) == 0u);
    assert(rm_opt_budget_remaining_u32(8u, 7u) == 1u);

    for (budget = 0u; budget <= 255u; ++budget) {
        for (consumed = 0u; consumed <= 255u; ++consumed) {
            const uint32_t expected = consumed >= budget ? 0u :
                (uint32_t)((uint64_t)budget - (uint64_t)consumed);
            assert(rm_opt_budget_remaining_u32(budget, consumed) == expected);
            assert(expected <= budget);
            assert(expected + (consumed < budget ? consumed : budget) == budget);
        }
    }
    for (i = 0u; i < 1000000u; ++i) {
        budget = next_u32();
        consumed = next_u32();
        const uint32_t expected = consumed >= budget ? 0u :
            (uint32_t)((uint64_t)budget - (uint64_t)consumed);
        assert(rm_opt_budget_remaining_u32(budget, consumed) == expected);
        assert(expected <= budget);
    }
    return 0;
}
