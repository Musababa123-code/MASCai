/*
 * csvlog.c - one CSV row per run (Person B).
 */
#include <stdio.h>
#include "csvlog.h"

/* Writes s as a CSV field. If it contains a comma, quote or newline, it is
 * wrapped in quotes and inner quotes are doubled, so the file stays valid. */
static void write_field(FILE *f, const char *s)
{
    if (s == NULL) s = "";
    int needs_quotes = 0;
    for (const char *p = s; *p; p++)
        if (*p == ',' || *p == '"' || *p == '\n' || *p == '\r') needs_quotes = 1;

    if (!needs_quotes) { fputs(s, f); return; }
    fputc('"', f);
    for (const char *p = s; *p; p++) {
        if (*p == '"') fputc('"', f);
        fputc(*p, f);
    }
    fputc('"', f);
}

int csv_append(const char *path, const CsvRow *row)
{
    FILE *f = fopen(path, "a");
    if (f == NULL) return -1;

    /* In append mode the position is at the end, so 0 means an empty file. */
    fseek(f, 0, SEEK_END);
    if (ftell(f) == 0)
        fputs("algorithm,instance,configuration,seed,final_valid_benefit,"
              "best_valid_benefit,invalid,time_s\n", f);

    write_field(f, row->algorithm);     fputc(',', f);
    write_field(f, row->instance);      fputc(',', f);
    write_field(f, row->configuration); fputc(',', f);
    fprintf(f, "%llu,%d,%d,%d,%.6f\n",
            row->seed, row->final_valid_benefit, row->best_valid_benefit,
            row->invalid, row->time_s);

    return fclose(f) == 0 ? 0 : -1;
}
