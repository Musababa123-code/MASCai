/*
 * rng.h - seeded random number generator (Person B).
 *
 * We use our own generator (xorshift64*) instead of rand(), so the same seed
 * gives the same run on every machine and compiler. This makes every
 * experiment reproducible from the seed stored in the CSV file.
 */
#ifndef RNG_H
#define RNG_H

#include <stdint.h>

void     rng_seed(uint64_t seed);   /* call once per run, before anything else */
uint64_t rng_next(void);            /* raw 64-bit random number                */
int      rng_int(int n);            /* uniform integer in [0, n-1], n > 0      */
double   rng_double(void);          /* uniform real in [0, 1)                  */

/* Fills x[0..n-1] with a random initial solution: each project is selected
 * with probability 0.5. The result may be invalid (violate pairs); the
 * penalty or repair strategy deals with that. */
void random_solution(unsigned char *x, int n);

#endif
