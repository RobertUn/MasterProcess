cmake_minimum_required(VERSION 4.3)
project(MasterProcess)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MasterProcess main.cpp
        GPU/Start.h
        GPU/MatrixMulti.h
        GPU/MatrixMulti.cpp
        #        MASTER_PROCESS
        #        MasterProcess/Process/SharedMemoryArray.cpp
        #        MasterProcess/Process/SharedMemoryArray.h
        #        MasterProcess/Process/ParallelSortProcess.cpp
        #        MasterProcess/Process/ParallelSortProcess.h
        #        MasterProcess/Process/CostModelProcess.cpp
        #        MasterProcess/Process/CostModelProcess.h
        #        MasterProcess/SortUtils.h
        #        MasterProcess/Thread/ThreadPool.cpp
        #        MasterProcess/Thread/ThreadPool.h
        #        MasterProcess/Thread/ParallelSortThread.cpp
        #        MasterProcess/Thread/ParallelSortThread.h
        #        MasterProcess/Start.h

        #        MASTER_PROCESS
)

set(METAL_CPP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/GPU/metal-cpp")
target_include_directories(MasterProcess PRIVATE ${METAL_CPP_DIR})

if(APPLE)
    target_link_libraries(MasterProcess PRIVATE
            "-framework Metal"
            "-framework Foundation"
            "-framework QuartzCore"
    )

    set(METAL_SRC "${CMAKE_CURRENT_SOURCE_DIR}/GPU/Shaders/kernel.metal")
    set(AIR_OUT "${CMAKE_CURRENT_BINARY_DIR}/kernel.air")
    set(METALLIB_OUT "${CMAKE_CURRENT_BINARY_DIR}/default.metallib")

    if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)
        set(TARGET_DIR "${CMAKE_CURRENT_BINARY_DIR}")
    else()
        set(TARGET_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
    endif()

    add_custom_command(
            TARGET MasterProcess POST_BUILD
            COMMAND xcrun -sdk macosx metal -c "${METAL_SRC}" -o "${AIR_OUT}"
            COMMAND xcrun -sdk macosx metallib "${AIR_OUT}" -o "${METALLIB_OUT}"
            COMMAND ${CMAKE_COMMAND} -E copy "${METALLIB_OUT}" "${TARGET_DIR}/default.metallib"
            COMMENT "==> METAL: Компиляция шейдеров и копирование default.metallib..."
    )
endif()

