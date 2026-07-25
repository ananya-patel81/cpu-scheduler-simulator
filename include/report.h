#pragma once
#include "scheduler.h"
#include <string>

// Prints a per-process timing table (AT/BT/CT/WT/TAT) to stdout.
void print_process_table(const SchedulerResult& result);

// Prints an ASCII Gantt chart to stdout.
void print_gantt_chart(const SchedulerResult& result);

// Prints the summary metrics (avg WT, avg TAT, avg RT, CPU utilization).
void print_summary(const SchedulerResult& result);

// Appends one row of summary metrics for `result` to a CSV file at `path`.
// Writes a header row first if the file does not already exist.
void append_summary_csv(const std::string& path, const std::string& workload_name,
                         const SchedulerResult& result);
