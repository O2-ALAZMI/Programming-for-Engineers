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
    FILE *f = fopen(filepath, "w");
    if (!f) {
        fprintf(stderr, "Error: cannot write report to '%s'\n", filepath);
        return;
    }

    int *clip_indices = malloc(count * sizeof(int));
    int clip_count = 0;

    fprintf(f, "=== Power Quality Analysis Report ===\n");
    fprintf(f, "Samples loaded: %d\n\n", count);

    const char *phase_names[] = {"Phase A", "Phase B", "Phase C"};
    for (int ph = 0; ph < 3; ph++) {
        double rms    = compute_rms(samples, count, ph);
        double pp     = compute_peak_to_peak(samples, count, ph);
        double dc     = compute_dc_offset(samples, count, ph);
        double var    = compute_variance(samples, count, ph);
        double stddev = compute_stddev(samples, count, ph);
        int    pass   = check_tolerance(rms, 230.0, 10.0);
        detect_clipping(samples, count, ph, clip_indices, &clip_count);

        fprintf(f, "%s:\n", phase_names[ph]);
        fprintf(f, "  RMS Voltage:     %.4f V  [%s]\n",
                rms, pass ? "PASS - within +-10% of 230V" : "FAIL - outside +-10% of 230V");
        fprintf(f, "  Peak-to-Peak:    %.4f V\n", pp);
        fprintf(f, "  DC Offset:       %.6f V\n", dc);
        fprintf(f, "  Std Deviation:   %.4f V\n", stddev);
        fprintf(f, "  Variance:        %.4f V^2\n", var);
        fprintf(f, "  Clipping Events: %d", clip_count);
        if (clip_count > 0) {
            fprintf(f, " (sample indices:");
            for (int j = 0; j < clip_count && j < 20; j++)
                fprintf(f, " %d", clip_indices[j]);
            if (clip_count > 20) fprintf(f, " ...");
            fprintf(f, ")");
        }
        fprintf(f, "\n\n");
    }

    fprintf(f, "Averages:\n");
    fprintf(f, "  Line Current:  %.4f A\n",  compute_average(samples, count, 0));
    fprintf(f, "  Frequency:     %.4f Hz\n", compute_average(samples, count, 1));
    fprintf(f, "  Power Factor:  %.4f\n",    compute_average(samples, count, 2));
    fprintf(f, "  THD:           %.4f %%\n", compute_average(samples, count, 3));

    free(clip_indices);
    fclose(f);
}
