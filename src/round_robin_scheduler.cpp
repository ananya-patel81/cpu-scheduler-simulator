#include "round_robin_scheduler.h"
#include <algorithm>
#include <deque>

SchedulerResult RoundRobinScheduler::run(std::vector<Process> processes) {
    SchedulerResult result;
    result.policy_name = name();

    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        if (a.arrival_time != b.arrival_time) return a.arrival_time < b.arrival_time;
        return a.pid < b.pid;
    });

    int n = static_cast<int>(processes.size());
    std::deque<int> ready;   // indices into `processes`
    int next_arrival = 0;    // index of next process not yet arrived
    int clock = 0;
    int completed = 0;

    // Prime the ready queue with anything arriving at time 0.
    auto admit_arrivals_up_to = [&](int t) {
        while (next_arrival < n && processes[next_arrival].arrival_time <= t) {
            ready.push_back(next_arrival);
            next_arrival++;
        }
    };
    admit_arrivals_up_to(0);

    while (completed < n) {
        if (ready.empty()) {
            // CPU idle: fast-forward to the next arrival.
            int jump_to = processes[next_arrival].arrival_time;
            if (jump_to > clock) {
                result.gantt.push_back({-1, clock, jump_to});
                clock = jump_to;
            }
            admit_arrivals_up_to(clock);
            continue;
        }

        int idx = ready.front();
        ready.pop_front();
        Process& p = processes[idx];

        if (p.start_time == -1) {
            p.start_time = clock;
            p.response_time = p.start_time - p.arrival_time;
        }

        int slice = std::min(quantum_, p.remaining_time);
        int end = clock + slice;
        result.gantt.push_back({p.pid, clock, end});
        clock = end;
        p.remaining_time -= slice;

        // Newly arrived processes join the queue before the preempted one
        // rejoins it (standard Round Robin convention).
        admit_arrivals_up_to(clock);

        if (p.remaining_time > 0) {
            ready.push_back(idx);
        } else {
            p.completion_time = clock;
            p.turnaround_time = p.completion_time - p.arrival_time;
            p.waiting_time = p.turnaround_time - p.burst_time;
            completed++;
        }
    }

    result.processes = processes;
    result.compute_aggregates();
    return result;
}
