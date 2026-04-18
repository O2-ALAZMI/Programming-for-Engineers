#include <stdio.h>
#include <stdlib.h>
#include "waveform.h"
#include "io.h"

int main(int argc, char *argv[]) {
    const char *csv_path    = (argc > 1) ? argv[1] : "power_quality_log.csv";
    const char *report_path = "results.txt";

    int count = 0;
    WaveformSample *samples = load_csv(csv_path, &count);
    if (!samples) return 1;

    printf("Loaded %d samples from '%s'\n\n", count, csv_path);

    const char *phase_names[] = {"Phase A", "Phase B", "Phase C"};
    int clip_indices[1024];
    int clip_count = 0;

    for (int ph = 0; ph < 3; ph++) {
        double rms  = compute_rms(samples, count, ph);
        double pp   = compute_peak_to_peak(samples, count, ph);
        double dc   = compute_dc_offset(samples, count, ph);
        double std  = compute_stddev(samples, count, ph);
        int    pass = check_tolerance(rms, 230.0, 10.0);
        detect_clipping(samples, count, ph, clip_indices, &clip_count);

        printf("%s:\n", phase_names[ph]);
        printf("  RMS:          %.4f V  [%s]\n", rms, pass ? "PASS" : "FAIL");
        printf("  Peak-to-Peak: %.4f V\n", pp);
        printf("  DC Offset:    %.6f V\n", dc);
        printf("  Std Dev:      %.4f V\n", std);
        printf("  Clipping:     %d event(s)\n\n", clip_count);
    }

    printf("Averages:\n");
    printf("  Current:      %.4f A\n",  compute_average(samples, count, 0));
    printf("  Frequency:    %.4f Hz\n", compute_average(samples, count, 1));
    printf("  Power Factor: %.4f\n",    compute_average(samples, count, 2));
    printf("  THD:          %.4f %%\n", compute_average(samples, count, 3));

    write_report(report_path, samples, count);
    printf("\nReport written to '%s'\n", report_path);

    free(samples);
    return 0;
}
