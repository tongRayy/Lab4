/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

#define BLK(i)  ((unsigned)(512u * (unsigned)(i)))

void solve(void)
{
    int b = 0, E, s, wa, pol;
    int m, j, K, S, hits, allhit, allmiss;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    E = 1;
    for (m = 1; m <= 16; m++) {
        cache_flush();
        for (j = 0; j < m; j++)
            cache_load(BLK(j) << b);
        hits = 0;
        for (j = m - 1; j >= 0; j--)
            hits += cache_load(BLK(j) << b);
        if (hits == m)
            E = m;
        else
            break;
    }

    S = 512;
    for (K = 1; K <= 512; K *= 2) {
        cache_flush();
        for (j = 0; j <= E; j++)
            cache_load(((unsigned)j * (unsigned)K) << b);
        hits = 0;
        for (j = E; j >= 0; j--)
            hits += cache_load(((unsigned)j * (unsigned)K) << b);
        if (hits != E + 1) {
            S = K;
            break;
        }
    }
    s = 0;
    while ((1 << s) < S)
        s++;

    cache_flush();
    cache_store(9000u << b);
    wa = cache_load(9000u << b);

    pol = POLICY_LRU;
    if (E > 1) {
        allhit = 1;
        allmiss = 1;
        for (j = 0; j < 200; j++) {
            cache_flush();
            for (m = 0; m < E; m++)
                cache_load(BLK(m) << b);
            cache_load(0);
            cache_load(BLK(E) << b);
            if (cache_load(0))
                allmiss = 0;
            else
                allhit = 0;
        }
        if (allhit)
            pol = POLICY_LRU;
        else if (allmiss)
            pol = POLICY_FIFO;
        else
            pol = POLICY_RANDOM;
    }

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    report(b, s, E, pol, wa);
}
