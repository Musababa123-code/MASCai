/*
 * test_b.c - checks Person B's Day 1 code (RNG, random solution, CSV logger,
 * penalty, repair) on a small hand-made instance. Does not need the reader.
 *
 * Build and run:  gcc -std=c99 -Wall -O2 -o test_b src/test_b.c src/rng.c src/csvlog.c src/constraints.c && ./test_b
 */
#include <stdio.h>
#include <string.h>
#include "rng.h"
#include "csvlog.h"
#include "constraints.h"

static int failures = 0;
#define CHECK(cond, msg) do { if (cond) printf("ok   %s\n", msg); \
                              else { printf("FAIL %s\n", msg); failures++; } } while (0)

int main(void)
{
    /* 5 projects, 3 incompatible pairs: (0,1), (1,2), (3,4). */
    Instance inst = { .n = 5, .m = 3 };
    int b[5] = { 10, 30, 20, 40, 25 };
    for (int i = 0; i < 5; i++) inst.benefit[i] = b[i];
    inst.pair_a[0] = 0; inst.pair_b[0] = 1;
    inst.pair_a[1] = 1; inst.pair_b[1] = 2;
    inst.pair_a[2] = 3; inst.pair_b[2] = 4;

    /* RNG: same seed -> same sequence; different seed -> different. */
    rng_seed(42); uint64_t a1 = rng_next(), a2 = rng_next();
    rng_seed(42); uint64_t b1 = rng_next(), b2 = rng_next();
    rng_seed(43); uint64_t c1 = rng_next();
    CHECK(a1 == b1 && a2 == b2, "same seed gives same sequence");
    CHECK(a1 != c1, "different seed gives different sequence");

    int in_range = 1;
    for (int i = 0; i < 100000; i++) {
        int r = rng_int(7); double d = rng_double();
        if (r < 0 || r > 6 || d < 0.0 || d >= 1.0) in_range = 0;
    }
    CHECK(in_range, "rng_int and rng_double stay in range");

    /* Random solution: only 0/1, and roughly half the bits set. */
    unsigned char big[MAX_N]; int ones = 0, binary = 1;
    random_solution(big, MAX_N);
    for (int i = 0; i < MAX_N; i++) { ones += big[i]; if (big[i] > 1) binary = 0; }
    CHECK(binary && ones > 200 && ones < 300, "random solution is binary, about 50% ones");

    /* Violations and penalty. x = all selected: all 3 pairs violated. */
    unsigned char x[5] = { 1, 1, 1, 1, 1 };
    CHECK(count_violations(&inst, x) == 3, "all selected -> 3 violations");
    CHECK(default_penalty_weight(&inst) == 41.0, "default weight = max benefit + 1");
    CHECK(penalty_fitness(125, 3, 41.0) == 2.0, "penalty fitness = 125 - 3*41");

    /* Repair: (0,1) drops 0 (10<30); (1,2) drops 2 (20<30); (3,4) drops 4. */
    int removed = repair(&inst, x);
    CHECK(removed == 3, "repair removed 3 projects");
    CHECK(count_violations(&inst, x) == 0, "repaired solution is valid");
    CHECK(x[0] == 0 && x[1] == 1 && x[2] == 0 && x[3] == 1 && x[4] == 0,
          "repair kept the higher-benefit project of each pair -> (0,1,0,1,0)");

    unsigned char y[5] = { 1, 0, 1, 1, 0 };  /* already valid */
    CHECK(repair(&inst, y) == 0, "repair leaves a valid solution unchanged");

    /* Repair always ends valid, on many random solutions. */
    int all_valid = 1;
    for (int s = 0; s < 1000; s++) {
        unsigned char z[5]; rng_seed(s); random_solution(z, 5);
        repair(&inst, z);
        if (count_violations(&inst, z) != 0) all_valid = 0;
    }
    CHECK(all_valid, "repair always gives a valid solution (1000 random tries)");

    /* CSV: header once, then one row per call. */
    const char *path = "test_b_out.csv";
    remove(path);
    CsvRow row = { "HC", "example.txt", "iters=1000;equal=1", 42, 70, 70, 0, 0.0123 };
    csv_append(path, &row);
    row.configuration = "a,b";  /* comma -> must be quoted */
    csv_append(path, &row);
    FILE *f = fopen(path, "r"); char line[256]; int n_lines = 0, quoted = 0;
    while (f && fgets(line, sizeof line, f)) { n_lines++; if (n_lines == 3 && strstr(line, "\"a,b\"")) quoted = 1; }
    if (f) fclose(f);
    remove(path);
    CHECK(n_lines == 3, "CSV has header + 2 rows");
    CHECK(quoted, "CSV field with a comma is quoted");

    printf(failures ? "\n%d test(s) FAILED\n" : "\nall tests passed\n", failures);
    return failures != 0;
}
