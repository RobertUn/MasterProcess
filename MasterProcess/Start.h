//
// Created by UnRobWarrior on 08.11.2026.
//

#ifndef MASTERPROCESS_START_H
#define MASTERPROCESS_START_H

#include <iostream>
#include <clocale>
#include <chrono>
#include <random>
#include <algorithm>
#include <vector>

#include "Process/SharedMemoryArray.h"
#include "Process/ParallelSortProcess.h"

#include "Thread/ThreadPool.h"
#include "Thread/ParallelSortThread.h"

namespace MasterProcess {
    int start() {
        std::setlocale(LC_ALL, "");

        std::vector<int> base_arr(5'000'000);
        std::generate(base_arr.begin(), base_arr.end(), std::rand);
        SharedMemoryArray arr1(base_arr);
        std::vector<int> arr2 = base_arr;
        std::vector<int> arr3 = base_arr;
        std::vector<int> arr4 = base_arr;
        //
        // SortUtils sort_utils;
        // auto start3 = std::chrono::steady_clock::now();
        // sort_utils.merge_sort(&*arr3.begin(), &*arr3.end());
        // auto end3 = std::chrono::steady_clock::now();
        // auto time3 = std::chrono::duration_cast<std::chrono::milliseconds>(end3 - start3).count();
        // if (std::is_sorted(arr3.begin(), arr3.end())) {
        //     std::cout << "[ SUCCESS ] Merge sort: " << time3 << " ms\n";
        // }
        // else {
        //     std::cout << "[ ERROR ] Merge sort failed to sort!\n";
        // }

        ParallelSortProcess parallel_sort;
        auto start1 = std::chrono::steady_clock::now();
        parallel_sort.parallel_sort(arr1.get_begin(), arr1.get_end(), arr1.get_counter());
        auto end1 = std::chrono::steady_clock::now();
        auto time1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1).count();
        if (std::is_sorted(arr1.get_begin(), arr1.get_end())) {
            std::cout << "[ SUCCESS ] Parallel Sort with process: " << time1 << " ms / total process: " << *arr1.get_counter() << "\n";
        }
        else {
            std::cout << "[ ERROR ] Parallel Sort with process failed to sort!\n";
        }
        //
        // auto start2 = std::chrono::steady_clock::now();
        // std::sort(arr2.begin(), arr2.end());
        // auto end2 = std::chrono::steady_clock::now();
        // auto time2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2).count();
        // if (std::is_sorted(arr2.begin(), arr2.end())) {
        //     std::cout << "[ SUCCESS ] Standard std::sort: " << time2 << " ms\n";
        // }
        // else {
        //     std::cout << "[ ERROR ] Standard std::sort failed to sort!\n";
        // }
        ParallelSortThread parallel_sort_thread;
        auto start4 = std::chrono::steady_clock::now();


        parallel_sort_thread.parallel_sort(&*begin(arr4), &*end(arr4));
        auto end4 = std::chrono::steady_clock::now();
        auto time4 = std::chrono::duration_cast<std::chrono::milliseconds>(end4 - start4).count();
        if (std::is_sorted(arr4.begin(), arr4.end())) {
            std::cout << "[ SUCCESS ] Parallel Sort with thread: " << time4 << " ms\n";
        }
        else {
            std::cout << "[ ERROR ] Parallel Sort with thread failed to sort!\n";
        }

        return 0;
    }
}

#endif //MASTERPROCESS_START_H
