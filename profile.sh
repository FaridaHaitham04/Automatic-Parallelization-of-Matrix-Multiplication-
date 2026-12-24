#!/usr/bin/env bash
set -euo pipefail
mkdir -p build results
gcc -O2 -pg -fno-inline matmul.c -o build/profile -lm
./build/profile 1000
gprof build/profile gmon.out > results/gprof-report.txt
echo "Profiling report: results/gprof-report.txt"
