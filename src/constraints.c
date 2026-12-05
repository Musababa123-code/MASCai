/*
 * constraints.c - penalty and repair strategies (Person B).
 */
#include "constraints.h"
#include "rng.h"

double penalty_fitness(int benefit, int violations, double weight)
{
    return (double)benefit - weight * (double)violations;
}

double default_penalty_weight(const Instance *inst)
{
    int max_b = 0;
    for (int i = 0; i < inst->n; i++)
        if (inst->benefit[i] > max_b) max_b = inst->benefit[i];
    return (double)max_b + 1.0;
}

int count_violations(const Instance *inst, const unsigned char *x)
{
    int v = 0;
    for (int k = 0; k < inst->m; k++)
        if (x[inst->pair_a[k]] && x[inst->pair_b[k]]) v++;
    return v;
}

int repair(const Instance *inst, unsigned char *x)
{
    int removed = 0;
    for (int k = 0; k < inst->m; k++) {
        int a = inst->pair_a[k], b = inst->pair_b[k];
        if (!(x[a] && x[b])) continue;          /* pair already respected */

        /* Drop the cheaper project, so we lose as little benefit as possible. */
        int drop;
        if (inst->benefit[a] < inst->benefit[b])      drop = a;
        else if (inst->benefit[b] < inst->benefit[a]) drop = b;
        else                                          drop = rng_int(2) ? a : b;

        x[drop] = 0;
        removed++;
    }
    return removed;
}
