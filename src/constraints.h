/*
 * constraints.h - the two strategies for invalid solutions (Person B).
 *
 * A solution is invalid when both projects of an incompatible pair are
 * selected. The algorithms choose one strategy with a switch, not a code
 * change:
 *
 *   STRATEGY_PENALTY: keep the invalid solution, but its fitness is
 *       benefit - weight * (number of violated pairs).
 *   STRATEGY_REPAIR:  turn the solution into a valid one by removing one
 *       project of each violated pair; fitness is then the plain benefit.
 */
#ifndef CONSTRAINTS_H
#define CONSTRAINTS_H

#include "solution.h"

typedef enum { STRATEGY_PENALTY = 0, STRATEGY_REPAIR = 1 } Strategy;

/* Penalty fitness: benefit - weight * violations. */
double penalty_fitness(int benefit, int violations, double weight);

/* A safe default weight: the largest single benefit + 1. Then removing one
 * project of a violated pair always improves the fitness, so an invalid
 * solution can never beat the valid solution obtained by fixing it. */
double default_penalty_weight(const Instance *inst);

/* Repair: for every violated pair, removes the project with the lower
 * benefit (ties broken at random). Removing a project never creates a new
 * violation, so one pass over the pairs makes x valid.
 * Returns the number of projects removed. */
int repair(const Instance *inst, unsigned char *x);

/* Number of violated pairs in x (both projects selected). */
int count_violations(const Instance *inst, const unsigned char *x);

#endif
