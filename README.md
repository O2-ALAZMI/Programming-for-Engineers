# Power Quality Waveform Analyser

A C99 program that reads a 3-phase power quality CSV log and produces a structured analysis report including RMS voltage, peak-to-peak amplitude, DC offset, clipping detection, standard deviation, and variance for each phase.

## Prerequisites

- GCC with C99 support (or CLion with CMake)
- CMake 3.10+

## Build (Command Line)

```bash
gcc -std=c99 -Wall -o analyser main.c waveform.c io.c -lm
```

## Build (CLion)

1. Open the project folder in CLion
2. CLion detects `CMakeLists.txt` automatically
3. Click **Build > Build Project**

## Usage

```bash
./analyser power_quality_log.csv
```

If no argument is given, the program defaults to `power_quality_log.csv` in the current directory.

## Output

- Prints a per-phase summary to stdout
- Writes a full report to `results.txt`

## File Structure

| File | Purpose |
|------|---------|
| `main.c` | Entry point; CLI argument handling and pipeline orchestration |
| `waveform.c / .h` | All analysis functions (RMS, clipping, stddev, etc.) |
| `io.c / .h` | CSV loading and report writing |
| `CMakeLists.txt` | CMake build configuration |
| `power_quality_log.csv` | Input dataset (1000 samples, 50 Hz, 3-phase) |
