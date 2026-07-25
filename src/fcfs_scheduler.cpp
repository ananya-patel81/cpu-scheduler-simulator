#include "fcfs_scheduler.h"
#include <algorithm>

SchedulerResult FCFSScheduler::run(std::vector<Process> processes) {
    SchedulerResult result;
    result.policy_name = name();

    // Order strictly by arrival time; ties broken by pid for determinism.
    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        if (a.arrival_time != b.arrival_time) return a.arrival_time < b.arrival_time;
        return a.pid < b.pid;
    });

    int clock = 0;
    for (auto& p : processes) {
        if (clock < p.arrival_time) {
            // CPU sits idle until the next process arrives.
            result.gantt.push_back({-1, clock, p.arrival_time});
            clock = p.arrival_time;
        }
        p.start_time = clock;
        p.response_time = p.start_time - p.arrival_time;

        int end = clock + p.burst_time;
        result.gantt.push_back({p.pid, clock, end});
        clock = end;

        p.completion_time = clock;
        p.turnaround_time = p.completion_time - p.arrival_time;
        p.waiting_time = p.turnaround_time - p.burst_time;
    }

    result.processes = processes;
    result.compute_aggregates();
    return result;
}
