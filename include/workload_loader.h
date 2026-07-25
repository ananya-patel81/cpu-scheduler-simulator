#pragma once
#include <vector>
#include <string>
#include "process.h"

// Loads a workload from a CSV file with header: pid,arrival_time,burst_time,priority
// Lines starting with '#' are treated as comments and skipped.
std::vector<Process> load_workload(const std::string& path);
