//
// Created by UnRobWarrior on 04.11.2026.
//

#ifndef MASTERPROCESS_PARALLELSORTPROCESSTHREAD_H
#define MASTERPROCESS_PARALLELSORTPROCESSTHREAD_H

#include <functional>
#include <thread>
#include <memory>
#include <atomic>
#include <future>
#include <memory>

#include "../SortUtils.h"
#include "ThreadPool.h"

namespace MasterProcess {
    class ParallelSortThread {
    private:
        ThreadPool thread_pool;
        size_t threshold;

        void sort_range(int* begin, int* end,
            std::shared_ptr<std::atomic<int>> parent_counter,
            std::shared_ptr<std::function<void()>> parent_done);

    public:
        ParallelSortThread() = default;
        ~ParallelSortThread() = default;

        void parallel_sort(int* begin, int* end);
    };
}

#endif //MASTERPROCESS_PARALLELSORTPROCESSTHREAD_H
