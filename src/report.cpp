#include "report.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sys/stat.h>
#include <algorithm>

void print_process_table(const SchedulerResult& result) {
    std::vector<Process> sorted = result.processes;
    std::sort(sorted.begin(), sorted.end(), [](const Process& a, const Process& b) {
        return a.pid < b.pid;
    });

    std::cout << std::left
               << std::setw(6) << "PID"
               << std::setw(6) << "AT"
               << std::setw(6) << "BT"
               << std::setw(6) << "CT"
               << std::setw(6) << "WT"
               << std::setw(6) << "TAT"
               << std::setw(6) << "RT" << "\n";
    for (const auto& p : sorted) {
        std::cout << std::left
                   << std::setw(6) << p.pid
                   << std::setw(6) << p.arrival_time
                   << std::setw(6) << p.burst_time
                   << std::setw(6) << p.completion_time
                   << std::setw(6) << p.waiting_time
                   << std::setw(6) << p.turnaround_time
                   << std::setw(6) << p.response_time << "\n";
    }
}

void print_gantt_chart(const SchedulerResult& result) {
    std::cout << "Gantt chart:\n";
    for (const auto& b : result.gantt) {
        std::string label = (b.pid == -1) ? "IDLE" : ("P" + std::to_string(b.pid));
        std::cout << "[" << label << " " << b.start << "-" << b.end << "] ";
    }
    std::cout << "\n";
}

void print_summary(const SchedulerResult& result) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Policy: " << result.policy_name << "\n";
    std::cout << "  Avg Waiting Time:    " << result.avg_waiting_time << "\n";
    std::cout << "  Avg Turnaround Time: " << result.avg_turnaround_time << "\n";
    std::cout << "  Avg Response Time:   " << result.avg_response_time << "\n";
    std::cout << "  CPU Utilization:     " << result.cpu_utilization << "%\n";
    std::cout << "  Total Time (makespan): " << result.total_time << "\n";
}

static bool file_exists(const std::string& path) {
    struct stat buffer;
    return (stat(path.c_str(), &buffer) == 0);
}

void append_summary_csv(const std::string& path, const std::string& workload_name,
                          const SchedulerResult& result) {
    bool exists = file_exists(path);
    std::ofstream out(path, std::ios::app);
    if (!exists) {
        out << "workload,policy,avg_waiting_time,avg_turnaround_time,avg_response_time,cpu_utilization,total_time\n";
    }
    out << workload_name << ","
        << result.policy_name << ","
        << result.avg_waiting_time << ","
        << result.avg_turnaround_time << ","
        << result.avg_response_time << ","
        << result.cpu_utilization << ","
        << result.total_time << "\n";
}
