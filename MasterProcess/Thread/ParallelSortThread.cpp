//
// Created by UnRobWarrior on 04.11.2026.
//

#include "ParallelSortThread.h"

#include <iostream>

namespace MasterProcess {
    void ParallelSortThread::sort_range(int *begin, int *end,
                                        std::shared_ptr<std::atomic<int>> parent_counter,
                                        std::shared_ptr<std::function<void()>> parent_done) {
        size_t size = end - begin;
        if (size <= threshold) {
            SortUtils::merge_sort(begin, end);
            if (parent_counter) {
                if (--*parent_counter == 0) {
                    (*parent_done)();
                }
            }
            return;
        }

        int* mid = begin + size / 2;
        auto counter = std::make_shared<std::atomic<int>>(2);
        auto my_done = std::make_shared<std::function<void()>>([=]() {
            SortUtils::merge(begin, mid, end);
            if (parent_counter) {
                if (--*parent_counter == 0) {
                    (*parent_done)();
                }
            }
        });

        thread_pool.submit([=, this]() {
            sort_range(begin, mid, counter, my_done);
        });
        // thread_pool.submit([=]() {
        //     sort_range(mid, end, counter, my_done);
        // });
        sort_range(mid, end, counter, my_done);
    }

    void ParallelSortThread::parallel_sort(int *begin, int *end) {
        size_t size = end - begin;
        if (size == 0) return;

        int num_cores = std::thread::hardware_concurrency();
        threshold = size / (num_cores * 8);
        if (threshold < 4000) threshold = 4000;

        auto signal = std::make_shared<std::promise<void>>();
        auto future = signal->get_future();

        auto root_counter = std::make_shared<std::atomic<int>>(1);
        auto root_done = std::make_shared<std::function<void()>>([signal]() {
            signal->set_value();
        });

        sort_range(begin, end, root_counter, root_done);
        future.wait();
        //std::cout << future.get() << std::endl;
    }
}
