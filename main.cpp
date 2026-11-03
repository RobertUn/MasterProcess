#include <iostream>
#include <clocale>
#include <chrono>
#include <random>
#include <algorithm>
#include <vector>

#include "Process/SharedMemoryArray.h"
#include "Process/ParallelSortProcess.h"

#include "Thread/ThreadPool.h"



int main() {
    std::setlocale(LC_ALL, "");

    // std::vector<int> base_arr(5'000'000);
    // std::generate(base_arr.begin(), base_arr.end(), std::rand);
    // SharedMemoryArray arr1(base_arr);
    // std::vector<int> arr2 = base_arr;
    // std::vector<int> arr3 = base_arr;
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
    //
    // ParallelSortProcess parallel_sort;
    // auto start1 = std::chrono::steady_clock::now();
    // parallel_sort.parallel_sort(arr1.get_begin(), arr1.get_end(), arr1.get_counter());
    // auto end1 = std::chrono::steady_clock::now();
    // auto time1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1).count();
    // if (std::is_sorted(arr1.get_begin(), arr1.get_end())) {
    //     std::cout << "[ SUCCESS ] Parallel Sort: " << time1 << " ms / total process: " << *arr1.get_counter() << "\n";
    // }
    // else {
    //     std::cout << "[ ERROR ] Parallel Sort failed to sort!\n";
    // }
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

    ThreadPool tp;

    for (int i = 0; i < 5; i++) {
        tp.submit([i]{ std::cout << i << " on " << std::this_thread::get_id() << "\n"; });
    }
    
    return 0;
}