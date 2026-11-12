//
// Created by UnRobWarrior on 20.10.2026.
//

#ifndef MASTERPROCESS_SHAREDMEMORYARRAY_H
#define MASTERPROCESS_SHAREDMEMORYARRAY_H

#include <iostream>
#include <vector>
#include <random>
#include <iterator>
#include <algorithm>
#include <chrono>
#include <span>
#include <sys/mman.h>

namespace MasterProcess {
    class SharedMemoryArray {
    private:
        int* data = nullptr;
        size_t data_size = 0;
        int* counter = nullptr;

    public:
        SharedMemoryArray(std::vector<int>& input_data);
        ~SharedMemoryArray();

        int* get_begin() { return data; }
        int* get_end() { return data + data_size; }
        int* get_counter() { return counter; }
    };
}


#endif //MASTERPROCESS_SHAREDMEMORYARRAY_H
