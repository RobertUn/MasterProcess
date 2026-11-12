//
// Created by UnRobWarrior on 08.11.2026.
//

#ifndef MASTERPROCESS_START_H
#define MASTERPROCESS_START_H

#include <iostream>
#include <vector>

#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION
#include "metal-cpp/Metal/Metal.hpp"

namespace GPU {
    void start() {
        NS::AutoreleasePool* pool = NS::AutoreleasePool::alloc()->init();
        MTL::Device* device = MTL::CreateSystemDefaultDevice();

        // 1. Загружаем скомпилированные шейдеры
        auto libraryPath = NS::String::string("default.metallib", NS::UTF8StringEncoding);
        NS::Error* error = nullptr;
        MTL::Library* library = device->newLibrary(libraryPath, &error);
        if (!library) {
            std::cerr << "Ошибка загрузки шейдеров: " << error->localizedDescription()->utf8String() << std::endl;
        }

        // 2. Находим нашу функцию в библиотеке и готовим конвейер (pipeline)
        auto functionName = NS::String::string("multiply_by_two", NS::UTF8StringEncoding);
        MTL::Function* function = library->newFunction(functionName);
        MTL::ComputePipelineState* pipelineState = device->newComputePipelineState(function, &error);

        // 3. Подготавливаем данные на CPU
        const int dataSize = 10;
        std::vector<float> inputData = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0};
        size_t bufferSize = dataSize * sizeof(float);

        // 4. Создаем Metal-буферы (выделяем память, доступную для GPU)
        MTL::Buffer* inBuffer = device->newBuffer(inputData.data(), bufferSize, MTL::ResourceStorageModeShared);
        MTL::Buffer* outBuffer = device->newBuffer(bufferSize, MTL::ResourceStorageModeShared);

        // 5. Создаем очередь команд и буфер команд
        MTL::CommandQueue* commandQueue = device->newCommandQueue();
        MTL::CommandBuffer* commandBuffer = commandQueue->commandBuffer();
        MTL::ComputeCommandEncoder* encoder = commandBuffer->computeCommandEncoder();

        // Настраиваем энкодер: передаем конвейер и буферы (индексы 0 и 1 соответствуют [[buffer(0)]] в MSL)
        encoder->setComputePipelineState(pipelineState);
        encoder->setBuffer(inBuffer, 0, 0);
        encoder->setBuffer(outBuffer, 0, 1);

        // Определяем сетку потоков (Grid). Разбиваем задачу на параллельные потоки.
        MTL::Size gridSize = MTL::Size(dataSize, 1, 1);
        NS::UInteger threadGroupSizeSize = std::min((size_t)pipelineState->maxTotalThreadsPerThreadgroup(), (size_t)dataSize);
        MTL::Size threadGroupSize = MTL::Size(threadGroupSizeSize, 1, 1);

        encoder->dispatchThreads(gridSize, threadGroupSize);
        encoder->endEncoding();

        // 6. Отправляем команды на выполнение в GPU и ждем завершения
        commandBuffer->commit();
        commandBuffer->waitUntilCompleted();

        // 7. Читаем результат обратно из памяти GPU
        float* result = (float*)outBuffer->contents();
        std::cout << "Результат вычислений на GPU:" << std::endl;
        for (int i = 0; i < dataSize; ++i) {
            std::cout << inputData[i] << " * 2 = " << result[i] << std::endl;
        }

        // Освобождаем ресурсы
        inBuffer->release();
        outBuffer->release();
        pipelineState->release();
        function->release();
        library->release();
        commandQueue->release();
        device->release();

        pool->release();
    }

    void multiply_matrix(std::vector<float>& dataA, std::vector<float>& dataB, uint N) {
        NS::AutoreleasePool* pool = NS::AutoreleasePool::alloc()->init();
        MTL::Device* device = MTL::CreateSystemDefaultDevice();

        auto libraryPath = NS::String::string("default.metallib", NS::UTF8StringEncoding);
        NS::Error* error = nullptr;
        MTL::Library* library = device->newLibrary(libraryPath, &error);

        auto functionName = NS::String::string("matrix_multiply", NS::UTF8StringEncoding);
        MTL::Function* function = library->newFunction(functionName);
        MTL::ComputePipelineState* pipelineState = device->newComputePipelineState(function, &error);

        const size_t matrixSize = N * N * sizeof(float);
        MTL::Buffer* bufA = device->newBuffer(dataA.data(), matrixSize, MTL::ResourceStorageModeShared);
        MTL::Buffer* bufB = device->newBuffer(dataB.data(), matrixSize, MTL::ResourceStorageModeShared);
        MTL::Buffer* bufC = device->newBuffer(matrixSize, MTL::ResourceStorageModeShared);

        MTL::CommandQueue* commandQueue = device->newCommandQueue();
        MTL::CommandBuffer* commandBuffer = commandQueue->commandBuffer();
        MTL::ComputeCommandEncoder* encoder = commandBuffer->computeCommandEncoder();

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

        float* result = (float*)bufC->contents();
        for (int r = 0; r < N; ++r) {
            for (int c = 0; c < N; ++c) {
                std::cout << result[r * N + c] << "\t";
            }
            std::cout << std::endl;
        }

        bufA->release();
        bufB->release();
        bufC->release();
        pipelineState->release();
        function->release();
        library->release();
        commandQueue->release();
        device->release();
        pool->release();
    }
}

#endif //MASTERPROCESS_START_H
