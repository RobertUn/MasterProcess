//
// Created by UnRobWarrior on 28.10.2026.
//

#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <algorithm>

#include "CostModelProcess.h"

#include <unistd.h>

#include "../SortUtils.h"

namespace MasterProcess {
    CostModelProcess::CostModelProcess() {
        auto num_cores = std::thread::hardware_concurrency();
        max_useful_depth = static_cast<int>(log2(num_cores))+1;

        std::vector<int> base_arr(10'000);
        std::ranges::generate(base_arr, std::rand);
        auto start_sort = std::chrono::high_resolution_clock::now();
        SortUtils::merge_sort(&*base_arr.begin(), &*base_arr.end());
        auto end_sort = std::chrono::high_resolution_clock::now();
        double sort_time = std::chrono::duration<double, std::micro>(end_sort - start_sort).count();
        sort_coefficient = sort_time / (10000 * std::log2(10000));

        auto start_fork = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < 20; i++) {
            pid_t pid = fork();
            if (pid == 0) _exit(0);
            waitpid(pid, nullptr, 0);
        }
        auto end_fork = std::chrono::high_resolution_clock::now();
        double fork_time = std::chrono::duration<double, std::micro>(end_fork - start_fork).count();
        fork_cost = fork_time / 20;
    }

    bool CostModelProcess::should_spawn(size_t n, int depth) {
        if (n < min_parallel_size || depth > max_useful_depth) return false;
        double st = sort_time(n);
        double pt = 2 * fork_cost + sort_time(n / 2);
        if (pt * 1.25 < st) {
            return true;
        }
        else {
            return false;
        }
    }
}
