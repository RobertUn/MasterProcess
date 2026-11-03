//
// Created by UnRobWarrior on 02.11.2026.
//

#include "ThreadPool.h"

void ThreadPool::worker_loop() {
    while (true) {
        std::function<void()> task;
        {
            std::unique_lock lock(mutex);
            condition.wait(lock, [this](){
                return !tasks.empty() || stop;
            });
            if (stop && tasks.empty()) {
                return;
            }
            task = std::move(tasks.front());
            tasks.pop();
        }

        try {
            task();
        } catch (...) {

        }
    }
}

ThreadPool::ThreadPool() {
    auto num_cores = std::thread::hardware_concurrency() - 1;
    for (auto i = 0; i < num_cores; i++) {
        workers.emplace_back([this]{ worker_loop(); });
    }
}

ThreadPool::~ThreadPool() {
    {
        std::unique_lock lock(mutex);
        stop = true;
    }
    condition.notify_all();
    for (auto& worker : workers) {
        worker.join();
    }
    workers.clear();
}

void ThreadPool::submit(std::function<void()> task) {
    {
        std::unique_lock lock(mutex);
        if (stop) throw std::runtime_error("ThreadPool::submit called on stopped threadpool");
        tasks.push(std::move(task));
    }
    condition.notify_one();
}
