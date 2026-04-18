#ifndef WAVEFORM_H
#define WAVEFORM_H

/* Single row from the power quality CSV */
typedef struct {
    double timestamp;
    double phase_A_voltage;
    double phase_B_voltage;
    double phase_C_voltage;
    double line_current;
    double frequency;
    double power_factor;
    double thd_percent;
} WaveformSample;

/* phase: 0=A, 1=B, 2=C */
double compute_rms(WaveformSample *samples, int count, int phase);
double compute_peak_to_peak(WaveformSample *samples, int count, int phase);
double compute_dc_offset(WaveformSample *samples, int count, int phase);
void   detect_clipping(WaveformSample *samples, int count, int phase,
                       int *clip_indices, int *clip_count);
int    check_tolerance(double rms_value, double nominal, double tol_pct);

/* Merit: statistical analysis */
double compute_variance(WaveformSample *samples, int count, int phase);
double compute_stddev(WaveformSample *samples, int count, int phase);

/* field: 0=line_current, 1=frequency, 2=power_factor, 3=thd_percent */
double compute_average(WaveformSample *samples, int count, int field);

#endif /* WAVEFORM_H */
