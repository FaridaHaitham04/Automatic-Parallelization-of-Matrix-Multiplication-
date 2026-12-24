#!/usr/bin/env bash
set -euo pipefail
mkdir -p build results
REPS="${REPS:-9}"
SIZES=(250 500 1000)

gcc -O2 matmul.c -o build/seq -lm
gcc -O2 -fopenmp -DUSE_OMP matmul.c -o build/omp -lm
gcc -O2 -ftree-parallelize-loops=4 -fopt-info-loop=results/gcc-auto-report.txt matmul.c -o build/auto -lm
gcc -O2 -DLOOP_ORDER=1 matmul.c -o build/ikj -lm

echo "version,size,run,seconds,correctness" > results/raw_times.csv
for n in "${SIZES[@]}"; do
  for run in $(seq 1 "$REPS"); do
    while IFS='|' read -r name exe threads; do
      if [[ "$threads" == "default" ]]; then
        output=$("$exe" "$n")
      else
        output=$(OMP_NUM_THREADS="$threads" "$exe" "$n")
      fi
      seconds=$(awk '{print $1}' <<< "$output")
      check=$(awk '{print $2}' <<< "$output")
      echo "$name,$n,$run,$seconds,$check" >> results/raw_times.csv
      echo "$name N=$n run=$run $seconds $check"
    done <<EOF
Sequential|./build/seq|default
OpenMP-1|./build/omp|1
OpenMP-2|./build/omp|2
OpenMP-4|./build/omp|4
OpenMP-8|./build/omp|8
GCC-Auto-4|./build/auto|default
Sequential-i-k-j|./build/ikj|default
EOF
  done
done
echo "Raw data: results/raw_times.csv"
echo "GCC report: results/gcc-auto-report.txt"
