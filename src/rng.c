/*
 * rng.c - seeded random number generator (Person B).
 */
#include "rng.h"

static uint64_t state = 88172645463325252ULL;  /* never 0 */

/* splitmix64 spreads the user's seed over all 64 bits, so that small seeds
 * like 1, 2, 3 still give very different sequences. */
void rng_seed(uint64_t seed)
{
    uint64_t z = seed + 0x9E3779B97F4A7C15ULL;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    z = z ^ (z >> 31);
    state = z ? z : 88172645463325252ULL;  /* xorshift must not start at 0 */
}

/* xorshift64*: three shifts/xors, then a multiplication to mix the bits. */
uint64_t rng_next(void)
{
    state ^= state >> 12;
    state ^= state << 25;
    state ^= state >> 27;
    return state * 2685821657736338717ULL;
}

/* Uses the top 53 bits to build a double in [0, 1). */
double rng_double(void)
{
    return (rng_next() >> 11) * (1.0 / 9007199254740992.0);  /* 2^53 */
}

/* Scaling a double avoids the bias of rng_next() % n. */
int rng_int(int n)
{
    return (int)(rng_double() * n);
}

void random_solution(unsigned char *x, int n)
{
    for (int i = 0; i < n; i++)
        x[i] = (unsigned char)(rng_next() >> 63);  /* top bit: 0 or 1 */
}
