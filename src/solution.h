/*
 * solution.h - shared definitions (PROPOSAL, to be agreed by Person A and B on Day 1).
 *
 * Problem: choose a subset of N projects maximising total benefit, such that
 * no incompatible pair (a, b) has both projects selected.
 *
 * Representation: binary vector x[0..N-1], x[i] = 1 if project i is selected.
 * N <= 500, M <= 2000, so static arrays are used everywhere.
 */
#ifndef SOLUTION_H
#define SOLUTION_H

#define MAX_N 500   /* max number of projects          */
#define MAX_M 2000  /* max number of incompatible pairs */

typedef struct {
    int n;                 /* number of projects                    */
    int m;                 /* number of incompatible pairs          */
    int benefit[MAX_N];    /* benefit of each project               */
    int pair_a[MAX_M];     /* pair k = (pair_a[k], pair_b[k]),      */
    int pair_b[MAX_M];     /* 0-based project indices               */
} Instance;

/* Person A: reads an instance file into *inst. Returns 0 on success. */
int read_instance(const char *path, Instance *inst);

/* Person A: returns the total benefit of x and writes the number of
 * violated (both-selected) incompatible pairs into *violations. */
int evaluate(const Instance *inst, const unsigned char *x, int *violations);

#endif
