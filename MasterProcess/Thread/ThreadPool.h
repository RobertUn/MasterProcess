//
// Created by UnRobWarrior on 02.11.2026.
//

#ifndef MASTERPROCESS_THREADPOOL_H
#define MASTERPROCESS_THREADPOOL_H

#include <thread>
#include <condition_variable>
#include <mutex>
#include <vector>
#include <queue>
#include <functional>

namespace MasterProcess {
    class ThreadPool {
    private:
        std::vector<std::thread> workers;
        std::mutex mutex;
        std::queue<std::function<void()>> tasks;
        std::condition_variable condition;
        bool stop = false;

        void worker_loop();

    public:
        ThreadPool();
        ~ThreadPool();

        ThreadPool(const ThreadPool &) = delete;
        ThreadPool &operator=(const ThreadPool &) = delete;

        void submit(std::function<void()> task);
    };
}


#endif //MASTERPROCESS_THREADPOOL_H
