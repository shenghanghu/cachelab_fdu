/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"
static int all_fit(uint32_t stride, int count)
{
    cache_flush();

    for (int i = 0; i < count; i++)
        cache_load((uint32_t)i * stride);

    for (int i = 0; i < count; i++) {
        if (!cache_load((uint32_t)i * stride))
            return 0;
    }
    return 1;
}
static int detect_policy(uint32_t stride, int E)
{
    if (E == 1)
        return POLICY_LRU;

    int previous_hit = -1;
    cache_flush();

    for (int trial = 0; trial < 24; trial++) {
        uint32_t first = (uint32_t)trial * (E + 1) * stride;

        for (int i = 0; i < E; i++)
            cache_load(first + (uint32_t)i * stride);

        for (int i = 0; i < E; i++) {
            if (!cache_load(first + (uint32_t)i * stride))
                return POLICY_RANDOM;
        }

        cache_load(first);
        cache_load(first + (uint32_t)E * stride);
        int hit = cache_load(first);

        if (previous_hit != -1 && hit != previous_hit)
            return POLICY_RANDOM;
        previous_hit = hit;
    }

    return previous_hit ? POLICY_LRU : POLICY_FIFO;
}
void solve(void)
{
    int b = 0;
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    int E = 1;
    while (E < 16 && all_fit(1u << (b + 9), E + 1))
        E++;

    int s = 1;
    while (s < 9 && all_fit(1u << (b + s), E + 1))
        s++;

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = detect_policy(1u << (b + s), E);
    report(b, s, E, policy, write_allocate);
}
