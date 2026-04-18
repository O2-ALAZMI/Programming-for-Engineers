# Power Quality Waveform Analyser

A C99 program that reads a 3-phase power quality CSV log and produces a structured analysis report.

## Prerequisites

- GCC (or CLion with CMake)
- CMake 3.10+

## Build (Command Line)

```bash
gcc -std=c99 -Wall -o analyser main.c waveform.c io.c -lm
```

## Build (CLion)

1. Open the `Deliverables/` folder in CLion
2. CLion detects `CMakeLists.txt` automatically — click **Build > Build Project**

## Usage

```bash
./analyser power_quality_log.csv
```

If no argument is given, the program looks for `power_quality_log.csv` in the current directory.

## Output

- Prints a summary to stdout
- Writes a full report to `results.txt`
