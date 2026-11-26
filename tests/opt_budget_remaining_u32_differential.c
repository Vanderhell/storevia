#include <storevia/opt_budget_remaining_u32.h>

#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static uint32_t next_u32(uint32_t *state)
{
    *state ^= *state << 13u;
    *state ^= *state >> 17u;
    *state ^= *state << 5u;
    return *state;
}

static uint32_t reference(uint32_t budget, uint32_t consumed)
{
    const uint64_t b = budget;
    const uint64_t c = consumed;
    return c >= b ? UINT32_C(0) : (uint32_t)(b - c);
}

int main(void)
{
    static const uint32_t boundary[] = {
        UINT32_C(0), UINT32_C(1), UINT32_C(2), UINT32_C(0x7fffffff),
        UINT32_C(0x80000000), UINT32_C(0xfffffffe), UINT32_MAX
    };
    uint32_t state = UINT32_C(0xbadc0ffe);
    uint32_t i;
    size_t a, b;

    for (a = 0u; a < sizeof boundary / sizeof boundary[0]; ++a) {
        for (b = 0u; b < sizeof boundary / sizeof boundary[0]; ++b) {
            const uint32_t expected = reference(boundary[a], boundary[b]);
            const uint32_t actual = storevia_opt_budget_remaining_u32(boundary[a], boundary[b]);
            CHECK(actual == expected);
            CHECK(actual <= boundary[a]);
        }
    }

    for (i = 0u; i < UINT32_C(1000000); ++i) {
        const uint32_t budget = next_u32(&state);
        const uint32_t consumed = next_u32(&state);
        const uint32_t expected = reference(budget, consumed);
        const uint32_t actual = storevia_opt_budget_remaining_u32(budget, consumed);
        CHECK(actual == expected);
        CHECK(actual <= budget);
    }

    return 0;
}
