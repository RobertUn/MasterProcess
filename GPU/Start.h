//
// Created by UnRobWarrior on 08.11.2026.
//

#ifndef MASTERPROCESS_START_H
#define MASTERPROCESS_START_H

#include <iostream>
#include <vector>
#include <random>
#include <chrono>

#include "MatrixMulti.h"

namespace GPU {
    void start() {
        const size_t N = 1'000'000;
        std::vector<float> dataA(N);
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(-1000, 1000);
        for (size_t i = 0; i < N; ++i) {
            dataA[i] = static_cast<float>(dist(gen));
        }
        std::vector<float> dataB(dataA.size(), 1.0f);

        GPU::MatrixMulti matrix;
        auto start1 = std::chrono::steady_clock::now();
        matrix.multiply_cpu(dataA, dataB, std::sqrt(dataA.size()));
        auto end1 = std::chrono::steady_clock::now();
        auto time1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1).count();
        std::cout << "CPU time: " << time1 << " ms\n";

        auto start2 = std::chrono::steady_clock::now();
        matrix.multiply_gpu(dataA, dataB, std::sqrt(dataA.size()));
        auto end2 = std::chrono::steady_clock::now();
        auto time2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2).count();
        std::cout << "GPU time: " << time2 << " ms\n";
    }
}
#endif //MASTERPROCESS_START_H
