//
// Created by UnRobWarrior on 12.11.2026.
//

#include "MatrixMulti.h"

namespace GPU {
    MatrixMulti::MatrixMulti() {
        pool = NS::AutoreleasePool::alloc()->init();
        device = MTL::CreateSystemDefaultDevice();

        auto libraryPath = NS::String::string("default.metallib", NS::UTF8StringEncoding);
        library = device->newLibrary(libraryPath, &error);

        auto functionName = NS::String::string("matrix_multiply", NS::UTF8StringEncoding);
        MTL::Function* function = library->newFunction(functionName);
        pipelineState = device->newComputePipelineState(function, &error);

        function->release();

        commandQueue = device->newCommandQueue();
    }

    MatrixMulti::~MatrixMulti() {
        pipelineState->release();
        library->release();
        commandQueue->release();
        device->release();
        pool->release();
    }

    void MatrixMulti::multiply_cpu(std::vector<float> &dataA,
            std::vector<float> &dataB, uint N) {
        std::vector<float> dataC(N * N, 0.0);

        for (size_t i = 0; i < N; ++i) {
            for (size_t j = 0; j < N; ++j) {
                double sum = 0.0;
                for (size_t k = 0; k < N; ++k) {
                    sum += dataA[i * N + k] * dataB[k * N + j];
                }
                dataC[i * N + j] = sum;
            }
        }

        // for (int r = 0; r < N; ++r) {
        //     for (int c = 0; c < N; ++c) {
        //         std::cout << dataC[r * N + c] << "\t";
        //     }
        //     std::cout << std::endl;
        // }
    }

    void MatrixMulti::multiply_gpu(std::vector<float>& dataA,
                                   std::vector<float>& dataB, uint N) {
        MTL::CommandBuffer* commandBuffer = commandQueue->commandBuffer();
        MTL::ComputeCommandEncoder* encoder = commandBuffer->computeCommandEncoder();

        const size_t matrixSize = N * N * sizeof(float);
        MTL::Buffer* bufA = device->newBuffer(dataA.data(), matrixSize, MTL::ResourceStorageModeShared);
        MTL::Buffer* bufB = device->newBuffer(dataB.data(), matrixSize, MTL::ResourceStorageModeShared);
        MTL::Buffer* bufC = device->newBuffer(matrixSize, MTL::ResourceStorageModeShared);

        encoder->setComputePipelineState(pipelineState);
        encoder->setBuffer(bufA, 0, 0);
        encoder->setBuffer(bufB, 0, 1);
        encoder->setBuffer(bufC, 0, 2);

        encoder->setBytes(&N, sizeof(uint), 3);

        MTL::Size gridSize = MTL::Size(N, N, 1);
        MTL::Size threadGroupSize = MTL::Size(16, 16, 1);

        encoder->dispatchThreads(gridSize, threadGroupSize);
        encoder->endEncoding();

        commandBuffer->commit();
        commandBuffer->waitUntilCompleted();

        float* result = static_cast<float*>(bufC->contents());
        // for (int r = 0; r < N; ++r) {
        //     for (int c = 0; c < N; ++c) {
        //         std::cout << result[r * N + c] << "\t";
        //     }
        //     std::cout << std::endl;
        // }

        bufA->release();
        bufB->release();
        bufC->release();
    }
}