#pragma once
#include <string>

// Represents a single process/task to be scheduled.
// All time units are abstract "ticks" (treat as ms for reporting).
struct Process {
    int pid;
    int arrival_time;
    int burst_time;      // total CPU time required
    int priority;         // lower value = higher priority (0 = highest)

    // --- Fields computed by the scheduler during simulation ---
    int remaining_time = 0;   // used by preemptive schedulers (e.g. Round Robin)
    int start_time = -1;      // time of first CPU allocation (-1 = not yet started)
    int completion_time = 0;  // time process finishes
    int waiting_time = 0;     // completion_time - arrival_time - burst_time
    int turnaround_time = 0;  // completion_time - arrival_time
    int response_time = 0;    // start_time - arrival_time

    Process(int pid_, int arrival_, int burst_, int priority_ = 0)
        : pid(pid_), arrival_time(arrival_), burst_time(burst_),
          priority(priority_), remaining_time(burst_) {}
};
