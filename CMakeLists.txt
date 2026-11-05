cmake_minimum_required(VERSION 4.3)
project(MasterProcess)

set(CMAKE_CXX_STANDARD 20)

add_executable(MasterProcess main.cpp
        Process/SharedMemoryArray.cpp
        Process/SharedMemoryArray.h
        Process/ParallelSortProcess.cpp
        Process/ParallelSortProcess.h
        Process/CostModelProcess.cpp
        Process/CostModelProcess.h
        SortUtils.h
        Thread/ThreadPool.cpp
        Thread/ThreadPool.h
        Thread/ParallelSortThread.cpp
        Thread/ParallelSortThread.h)
