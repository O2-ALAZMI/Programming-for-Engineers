#ifndef IO_H
#define IO_H

#include "waveform.h"

WaveformSample *load_csv(const char *filepath, int *count);
void write_report(const char *filepath, WaveformSample *samples, int count);

#endif /* IO_H */
