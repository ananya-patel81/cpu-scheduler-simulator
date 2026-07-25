#include "priority_scheduler.h"
#include <algorithm>
#include <vector>
#include <climits>

SchedulerResult PriorityScheduler::run(std::vector<Process> processes) {
    SchedulerResult result;
    result.policy_name = name();

    int n = static_cast<int>(processes.size());
    std::vector<bool> done(n, false);
    int clock = 0;
    int completed = 0;

    while (completed < n) {
        // Among arrived, not-yet-done processes, pick lowest priority value;
        // tie-break by arrival time, then pid.
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (done[i] || processes[i].arrival_time > clock) continue;
            if (best == -1) { best = i; continue; }
            const Process& a = processes[i];
            const Process& b = processes[best];
            if (a.priority != b.priority) {
                if (a.priority < b.priority) best = i;
            } else if (a.arrival_time != b.arrival_time) {
                if (a.arrival_time < b.arrival_time) best = i;
            } else if (a.pid < b.pid) {
                best = i;
            }
        }

        if (best == -1) {
            // Nobody has arrived yet: fast-forward to the earliest arrival.
            int next_arrival = INT_MAX;
            for (int i = 0; i < n; i++)
                if (!done[i]) next_arrival = std::min(next_arrival, processes[i].arrival_time);
            if (next_arrival > clock) {
                result.gantt.push_back({-1, clock, next_arrival});
                clock = next_arrival;
            }
            continue;
        }

        Process& p = processes[best];
        p.start_time = clock;
        p.response_time = p.start_time - p.arrival_time;

        int end = clock + p.burst_time;
        result.gantt.push_back({p.pid, clock, end});
        clock = end;

        p.completion_time = clock;
        p.turnaround_time = p.completion_time - p.arrival_time;
        p.waiting_time = p.turnaround_time - p.burst_time;

        done[best] = true;
        completed++;
    }

    result.processes = processes;
    result.compute_aggregates();
    return result;
}
