//
// Created by UnRobWarrior on 20.10.2026.
//

#include <vector>

#include "SharedMemoryArray.h"

namespace MasterProcess {
    SharedMemoryArray::SharedMemoryArray(std::vector<int>& input_data) {
        data_size = input_data.size();
        size_t bytes = data_size * sizeof(int) + sizeof(int);

        void* mapped_mem = mmap(nullptr, bytes, PROT_READ | PROT_WRITE,
            MAP_SHARED | MAP_ANONYMOUS, -1, 0
        );

        if (mapped_mem == MAP_FAILED) throw std::bad_alloc();

        data = static_cast<int*>(mapped_mem);
        counter = (data + data_size);
        *counter = 0;

        for (size_t i = 0; i < data_size; i++) {
            data[i] = input_data[i];
        }
    };

    SharedMemoryArray::~SharedMemoryArray() {
        if (data != nullptr) {
            size_t bytes = data_size * sizeof(int) + sizeof(int);
            munmap(data, bytes);
            data = nullptr;
        }
    }
}
