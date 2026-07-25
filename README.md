# CPU Scheduling Algorithm Simulator

A C++17 simulator implementing three classic CPU scheduling policies —
**FCFS**, **Round Robin**, and **non-preemptive Priority Scheduling** —
over configurable process workloads. It reports per-process timing
(waiting time, turnaround time, response time), an ASCII Gantt chart,
and aggregate metrics (average WT/TAT/RT, CPU utilization), and exports
results to CSV for cross-policy and cross-workload comparison.

## Why this exists

Built to demonstrate applied understanding of OS scheduling fundamentals —
process state transitions, preemption, context-switch tradeoffs, fairness
vs. throughput — for systems-software internship applications.

## Project structure

```
cpu-scheduler-simulator/
├── include/                  # Headers (Process, Scheduler interface, policies)
├── src/                      # Implementations + main driver
├── workloads/                # Sample CSV workloads
│   ├── workload_light.csv    # Small, evenly-spaced workload
│   ├── workload_heavy.csv    # One long process + several short ones (convoy effect demo)
│   └── workload_mixed.csv    # Varied arrivals/priorities (priority-scheduling demo)
├── scripts/run_tests.sh      # Builds + sweeps Round Robin quantum across all workloads
├── results/summary.csv       # Generated output (not checked in — see .gitignore)
├── Makefile
└── CONCEPTS.md                # Interview prep notes: concepts, tradeoffs, key numbers
```

## Build

Requires a C++17 compiler (g++ or clang++) and GNU Make.

```bash
make
```

## Run

```bash
./scheduler_sim <workload.csv> [quantum=4]

# Examples:
./scheduler_sim workloads/workload_light.csv 4
./scheduler_sim workloads/workload_heavy.csv 2
```

Each run prints, for FCFS, Round Robin, and Priority scheduling in turn:
- a per-process table (arrival/burst/completion/waiting/turnaround/response time)
- an ASCII Gantt chart
- summary metrics (avg waiting time, avg turnaround time, avg response time, CPU utilization)

and appends one summary row per policy to `results/summary.csv`.

## Run the full test sweep

To reproduce every number referenced in `CONCEPTS.md` in one shot:

```bash
chmod +x scripts/run_tests.sh
./scripts/run_tests.sh
```

This rebuilds the project, clears old results, and runs all three sample
workloads through all three policies with Round Robin quantum = 2, 4, and 8,
so you can see quantum sensitivity directly in `results/summary.csv`.

## Workload file format

```
# pid,arrival_time,burst_time,priority
1,0,4,2
2,1,3,1
...
```
Lines starting with `#` are comments. `priority` is optional (defaults to 0);
lower value = higher priority.

## Adding a new workload

Drop a new CSV into `workloads/` following the format above and run:

```bash
./scheduler_sim workloads/your_workload.csv 4
```

## License

MIT — feel free to fork and extend (e.g. add SJF, preemptive priority with
aging, or multilevel feedback queues).
