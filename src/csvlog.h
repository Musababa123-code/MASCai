/*
 * csvlog.h - one CSV row per run (Person B).
 *
 * Columns (agreed in the plan):
 *   algorithm, instance, configuration, seed, final_valid_benefit,
 *   best_valid_benefit, invalid, time_s
 *
 * Each person writes to their own file (e.g. results/A_hc.csv) so Git never
 * sees two people editing the same CSV.
 */
#ifndef CSVLOG_H
#define CSVLOG_H

typedef struct {
    const char *algorithm;      /* e.g. "HC", "SA", "GA", "HYB1"             */
    const char *instance;       /* instance file name                        */
    const char *configuration;  /* parameters, e.g. "iters=1000;equal=1"     */
    unsigned long long seed;
    int final_valid_benefit;    /* benefit of the final solution if valid    */
    int best_valid_benefit;     /* best valid benefit seen during the run    */
    int invalid;                /* 1 if the final solution is invalid, else 0 */
    double time_s;              /* run time in seconds                       */
} CsvRow;

/* Appends one row to the CSV file at path. Writes the header line first if
 * the file is new or empty. Returns 0 on success, -1 on error. */
int csv_append(const char *path, const CsvRow *row);

#endif
