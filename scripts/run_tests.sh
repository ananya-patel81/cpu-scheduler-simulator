#!/usr/bin/env bash
# Builds the simulator and runs every workload in workloads/ through all
# three scheduling policies, sweeping the Round Robin quantum, so you get
# a fresh results/summary.csv with real numbers to quote in your resume
# bullet / interview prep.
#
# Usage: ./scripts/run_tests.sh
# Run from the project root (it cd's there automatically).

set -euo pipefail
cd "$(dirname "$0")/.."

echo "== Building =="
make clean
make

echo
echo "== Clearing old results =="
rm -rf results

QUANTA=(2 4 8)
WORKLOADS=(workloads/workload_light.csv workloads/workload_heavy.csv workloads/workload_mixed.csv)

for wl in "${WORKLOADS[@]}"; do
    for q in "${QUANTA[@]}"; do
        echo
        echo "== Running $wl with quantum=$q =="
        ./scheduler_sim "$wl" "$q"
    done
done

echo
echo "== Done. Full comparison table: =="
if command -v column >/dev/null 2>&1; then
    column -s, -t results/summary.csv
else
    cat results/summary.csv
fi
