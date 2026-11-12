//
// Created by UnRobWarrior on 21.10.2026.
//

#include "ParallelSortProcess.h"

namespace MasterProcess {
    void ParallelSortProcess::parallel_sort(int* begin, int* end, int* counter, int depth) {
        size_t size = end - begin;
        int* mid = begin + size / 2;

        if (!cost_model.should_spawn(size, depth)) {
            SortUtils::merge_sort(begin, end);
            return;
        }

        pid_t left = fork();
        if (left < 0) {
            throw std::runtime_error("Failed to fork first child process");
        }
        else if (left == 0) {
            *counter = *counter + 1;
            parallel_sort(begin, mid, counter, depth + 1);
            _exit(0);
        }

        pid_t right = fork();
        if (right < 0) {
            waitpid(left, nullptr, 0);
            throw std::runtime_error("Failed to fork second child process");
        }
        else if (right == 0) {
            *counter = *counter + 1;
            parallel_sort(mid, end, counter, depth + 1);
            _exit(0);
        }

        waitpid(left, nullptr, 0);
        waitpid(right, nullptr, 0);
        SortUtils::merge(begin, mid, end);
    }
}