import csv, statistics
from collections import defaultdict
groups=defaultdict(list)
with open("results/raw_times.csv",newline="") as f:
    for row in csv.DictReader(f):
        if row["correctness"]!="PASS":
            raise SystemExit(f"FAIL: {row['version']} N={row['size']}")
        groups[(row["version"],int(row["size"]))].append(float(row["seconds"]))
print(f"{'Version':<20} {'N':>6} {'Median (s)':>14} {'Minimum (s)':>14}")
for (version,n),times in groups.items():
    print(f"{version:<20} {n:>6} {statistics.median(times):>14.6f} {min(times):>14.6f}")
