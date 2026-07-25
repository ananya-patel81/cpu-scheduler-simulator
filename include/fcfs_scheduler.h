#pragma once
#include "scheduler.h"

// First-Come, First-Served: non-preemptive, processes run in arrival order.
// Simple but suffers from the "convoy effect" (a long process delays all
// shorter processes queued behind it).
class FCFSScheduler : public Scheduler {
public:
    std::string name() const override { return "FCFS"; }
    SchedulerResult run(std::vector<Process> processes) override;
};
