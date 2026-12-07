cmake_minimum_required(VERSION 4.2.3)
project(MasterProcess)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(MPI REQUIRED)

add_executable(MasterProcess
        main.cpp
        MasterProcess/SortUtils.h
        MasterProcess/Thread/ThreadPool.cpp
        MasterProcess/Thread/ThreadPool.h
        MasterProcess/Thread/ParallelSortThread.cpp
        MasterProcess/Thread/ParallelSortThread.h
        MasterProcess/Start.h
        MasterProcess/Process/CostModelProcess.cpp
        MasterProcess/Process/CostModelProcess.h
        MasterProcess/Process/ParallelSortProcess.cpp
        MasterProcess/Process/ParallelSortProcess.h
        MasterProcess/Process/SharedMemoryArray.cpp
        MasterProcess/Process/SharedMemoryArray.h
        MPI/MaregeSort.h
)

target_link_libraries(MasterProcess PRIVATE MPI::MPI_CXX)
target_include_directories(MasterProcess PRIVATE ${MPI_CXX_INCLUDE_DIRS})
