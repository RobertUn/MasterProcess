//
// Created by UnRobWarrior on 12.11.2026.
//

#ifndef MASTERPROCESS_MATRIX_H
#define MASTERPROCESS_MATRIX_H

#include "metal-cpp/Metal/Metal.hpp"

#include <vector>
#include <iostream>

namespace GPU {
    class MatrixMulti {
    private:

        NS::AutoreleasePool* pool = nullptr;
        MTL::Device* device = nullptr;
        MTL::Library* library = nullptr;
        MTL::ComputePipelineState* pipelineState = nullptr;
        NS::Error* error = nullptr;

        MTL::CommandQueue* commandQueue = nullptr;

        float* result = nullptr;

    public:
        MatrixMulti();
        ~MatrixMulti();

        void multiply_cpu(std::vector<float>& dataA, std::vector<float>& dataB, uint N);
        void multiply_gpu(std::vector<float>& dataA, std::vector<float>& dataB, uint N);
    };
}

#endif //MASTERPROCESS_MATRIX_H
