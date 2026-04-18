#include "io.h"
#include <stdio.h>
#include <stdlib.h>

WaveformSample *load_csv(const char *filepath, int *count) {
    FILE *f = fopen(filepath, "r");
    if (!f) {
        fprintf(stderr, "Error: cannot open file '%s'\n", filepath);
        *count = 0;
        return NULL;
    }

    char line[256];
    if (!fgets(line, sizeof(line), f)) {
        fprintf(stderr, "Error: file '%s' is empty\n", filepath);
        fclose(f);
        *count = 0;
        return NULL;
    }

    int rows = 0;
    while (fgets(line, sizeof(line), f)) {
        if (line[0] != '\n' && line[0] != '\r') rows++;
    }

    if (rows == 0) {
        fprintf(stderr, "Error: no data rows found in '%s'\n", filepath);
        fclose(f);
        *count = 0;
        return NULL;
    }

    WaveformSample *samples = malloc(rows * sizeof(WaveformSample));
    if (!samples) {
        fprintf(stderr, "Error: memory allocation failed\n");
        fclose(f);
        *count = 0;
        return NULL;
    }

    rewind(f);
    fgets(line, sizeof(line), f);

    int i = 0;
    WaveformSample *p = samples;
    while (i < rows && fgets(line, sizeof(line), f)) {
        if (line[0] == '\n' || line[0] == '\r') continue;
        int parsed = sscanf(line, "%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf",
            &p->timestamp,
            &p->phase_A_voltage,
            &p->phase_B_voltage,
            &p->phase_C_voltage,
            &p->line_current,
            &p->frequency,
            &p->power_factor,
            &p->thd_percent);
        if (parsed == 8) {
            p++;
            i++;
        } else {
            fprintf(stderr, "Warning: skipping malformed row %d\n", i + 2);
        }
    }

    fclose(f);
    *count = i;
    return samples;
}

void write_report(const char *filepath, WaveformSample *samples, int count) {
    (void)samples; (void)count;
    FILE *f = fopen(filepath, "w");
    if (!f) { fprintf(stderr, "Error: cannot write to '%s'\n", filepath); return; }
    fprintf(f, "Report placeholder\n");
    fclose(f);
}
