#pragma once
#include "scheduler.h"

// Round Robin: preemptive, time-sliced. Each process gets at most
// `quantum` ticks per turn before being preempted and sent to the back
// of the ready queue. Fair (bounded wait), but throughput is sensitive
// to the quantum chosen: too small -> excessive context-switch overhead;
// too large -> degenerates toward FCFS.
class RoundRobinScheduler : public Scheduler {
public:
    explicit RoundRobinScheduler(int quantum) : quantum_(quantum) {}
    std::string name() const override { return "Round Robin (q=" + std::to_string(quantum_) + ")"; }
    SchedulerResult run(std::vector<Process> processes) override;

private:
    int quantum_;
};
