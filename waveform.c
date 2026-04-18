#include "waveform.h"
#include <math.h>

/* Returns voltage for the given phase from a single sample */
static double get_voltage(WaveformSample *s, int phase) {
    if (phase == 0) return s->phase_A_voltage;
    if (phase == 1) return s->phase_B_voltage;
    return s->phase_C_voltage;
}

double compute_rms(WaveformSample *samples, int count, int phase) {
    double sum = 0.0;
    WaveformSample *p = samples;
    for (int i = 0; i < count; i++, p++) {
        double v = get_voltage(p, phase);
        sum += v * v;
    }
    return sqrt(sum / count);
}

double compute_peak_to_peak(WaveformSample *samples, int count, int phase) {
    double vmax = get_voltage(samples, phase);
    double vmin = vmax;
    WaveformSample *p = samples + 1;
    for (int i = 1; i < count; i++, p++) {
        double v = get_voltage(p, phase);
        if (v > vmax) vmax = v;
        if (v < vmin) vmin = v;
    }
    return vmax - vmin;
}

double compute_dc_offset(WaveformSample *samples, int count, int phase) {
    double sum = 0.0;
    WaveformSample *p = samples;
    for (int i = 0; i < count; i++, p++) {
        sum += get_voltage(p, phase);
    }
    return sum / count;
}

void detect_clipping(WaveformSample *samples, int count, int phase,
                     int *clip_indices, int *clip_count) {
    *clip_count = 0;
    WaveformSample *p = samples;
    for (int i = 0; i < count; i++, p++) {
        double v = get_voltage(p, phase);
        if (v >= 324.9 || v <= -324.9) {
            clip_indices[(*clip_count)++] = i;
        }
    }
}

int check_tolerance(double rms_value, double nominal, double tol_pct) {
    double deviation = fabs(rms_value - nominal) / nominal * 100.0;
    return deviation <= tol_pct;
}

/* Two-pass algorithm: pass 1 computes mean, pass 2 computes sum of squared deviations */
double compute_variance(WaveformSample *samples, int count, int phase) {
    double mean = compute_dc_offset(samples, count, phase);
    double sum = 0.0;
    WaveformSample *p = samples;
    for (int i = 0; i < count; i++, p++) {
        double diff = get_voltage(p, phase) - mean;
        sum += diff * diff;
    }
    return sum / count;
}

double compute_stddev(WaveformSample *samples, int count, int phase) {
    return sqrt(compute_variance(samples, count, phase));
}

double compute_average(WaveformSample *samples, int count, int field) {
    double sum = 0.0;
    WaveformSample *p = samples;
    for (int i = 0; i < count; i++, p++) {
        if (field == 0)      sum += p->line_current;
        else if (field == 1) sum += p->frequency;
        else if (field == 2) sum += p->power_factor;
        else                 sum += p->thd_percent;
    }
    return sum / count;
}
