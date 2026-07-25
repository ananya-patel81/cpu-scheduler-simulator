#pragma once
#include "scheduler.h"

// Non-preemptive Priority Scheduling: when the CPU frees up, the process
// with the lowest `priority` value (0 = highest priority) among those that
// have arrived is chosen next. Ties broken by arrival time, then pid.
// Risk: starvation of low-priority processes if high-priority ones keep
// arriving (this simulator does not implement aging as a fix).
class PriorityScheduler : public Scheduler {
public:
    std::string name() const override { return "Priority (non-preemptive)"; }
    SchedulerResult run(std::vector<Process> processes) override;
};
