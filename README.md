# Matrix multiplication paper reproduction

## Contents
- `matmul.c`: baseline i-j-k matrix multiplication, optional OpenMP directive, timing, and correctness check.
- `test_loops.c`: loop patterns used to inspect GCC's automatic parallelizer.
- `benchmark.sh`: builds and runs sequential, OpenMP (1/2/4/8), GCC automatic (4), and sequential i-k-j loop-interchange versions.
- `summarize.py`: calculates median and minimum times from raw CSV data.
- `profile.sh`: runs gprof on the N=1000 baseline.

## Setup (Ubuntu / WSL)
```bash
sudo apt update
sudo apt install build-essential python3 gprof
```

## Run the benchmark
```bash
chmod +x benchmark.sh profile.sh
./benchmark.sh
python3 summarize.py
```
This runs sizes 250, 500, and 1000, with 9 repetitions each by default. To change repetitions:
```bash
REPS=5 ./benchmark.sh
```

## Inspect GCC loop decisions
```bash
mkdir -p build results
gcc -O2 -fopt-info-loop-optimized -fopt-info-loop-missed -c test_loops.c -o build/test_loops.o 2> results/test-loops-report.txt
gcc -O2 -ffast-math -fopt-info-loop-optimized -fopt-info-loop-missed -c test_loops.c -o build/test_loops-fastmath.o 2> results/test-loops-fastmath-report.txt
```

## Profiling
```bash
./profile.sh
```

The `-pg` build is for profiling, not the benchmark timings.

## Notes
The correctness check follows the paper's fixed all-ones-vector Freivalds-style check. It is a sanity check, not the full randomized Freivalds algorithm. GCC report wording and loop decisions can vary by compiler version and machine. The paper's environment had one vCPU, so its OpenMP thread-count runs measured overhead/noise rather than multicore speedup. Run on a multicore machine to study actual scaling.
