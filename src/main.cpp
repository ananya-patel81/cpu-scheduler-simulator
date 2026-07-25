#include <iostream>
#include <string>
#include <vector>
#include <filesystem>

#include "process.h"
#include "workload_loader.h"
#include "fcfs_scheduler.h"
#include "round_robin_scheduler.h"
#include "priority_scheduler.h"
#include "report.h"

// Usage:
//   ./scheduler_sim <workload.csv> [quantum]
// Runs FCFS, Round Robin (with given quantum, default 4), and Priority
// scheduling over the given workload, printing per-process tables, Gantt
// charts, and summary metrics, and appending a row per policy to
// results/summary.csv for later comparison across workloads/quanta.
int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <workload.csv> [quantum=4]\n";
        return 1;
    }

    std::string workload_path = argv[1];
    int quantum = (argc >= 3) ? std::stoi(argv[2]) : 4;

    std::vector<Process> workload;
    try {
        workload = load_workload(workload_path);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    if (workload.empty()) {
        std::cerr << "Error: workload file contained no valid process rows.\n";
        return 1;
    }

    std::filesystem::create_directories("results");
    std::string csv_path = "results/summary.csv";

    // Derive a short workload name from the filename for the CSV report.
    std::string workload_name = std::filesystem::path(workload_path).stem().string();

    std::vector<Scheduler*> schedulers;
    FCFSScheduler fcfs;
    RoundRobinScheduler rr(quantum);
    PriorityScheduler prio;
    schedulers.push_back(&fcfs);
    schedulers.push_back(&rr);
    schedulers.push_back(&prio);

    for (auto* sched : schedulers) {
        SchedulerResult result = sched->run(workload);
        std::cout << "\n==============================\n";
        std::cout << "Workload: " << workload_name << " | Policy: " << sched->name() << "\n";
        std::cout << "==============================\n";
        print_process_table(result);
        std::cout << "\n";
        print_gantt_chart(result);
        std::cout << "\n";
        print_summary(result);
        append_summary_csv(csv_path, workload_name, result);
    }

    std::cout << "\nResults appended to " << csv_path << "\n";
    return 0;
}
