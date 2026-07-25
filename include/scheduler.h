#pragma once
#include <vector>
#include <string>
#include "process.h"

// One contiguous block of CPU time assigned to a process (or idle, pid == -1).
struct GanttBlock {
    int pid;
    int start;
    int end;
};

// Aggregated result of running one scheduling policy over one workload.
struct SchedulerResult {
    std::string policy_name;
    std::vector<Process> processes;   // processes with computed timing fields filled in
    std::vector<GanttBlock> gantt;
    double avg_waiting_time = 0.0;
    double avg_turnaround_time = 0.0;
    double avg_response_time = 0.0;
    double cpu_utilization = 0.0;      // % of total elapsed time CPU was busy (not idle)
    int total_time = 0;                // makespan: time last process completes

    void compute_aggregates() {
        double sum_wt = 0, sum_tat = 0, sum_rt = 0;
        int busy_time = 0;
        for (const auto& p : processes) {
            sum_wt += p.waiting_time;
            sum_tat += p.turnaround_time;
            sum_rt += p.response_time;
        }
        for (const auto& b : gantt) {
            if (b.pid != -1) busy_time += (b.end - b.start);
        }
        int n = static_cast<int>(processes.size());
        avg_waiting_time = n ? sum_wt / n : 0.0;
        avg_turnaround_time = n ? sum_tat / n : 0.0;
        avg_response_time = n ? sum_rt / n : 0.0;
        total_time = gantt.empty() ? 0 : gantt.back().end;
        cpu_utilization = total_time > 0 ? (100.0 * busy_time / total_time) : 0.0;
    }
};

// Abstract interface every scheduling policy implements.
class Scheduler {
public:
    virtual ~Scheduler() = default;
    virtual std::string name() const = 0;
    // Takes a copy of the workload (schedulers mutate their own copy) and
    // returns the full timing + Gantt chart result.
    virtual SchedulerResult run(std::vector<Process> processes) = 0;
};
