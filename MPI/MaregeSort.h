//
// Created by UnRobWarrior on 26.11.2026.
//

#ifndef MASTERPROCESS_MAREGESORT_H
#define MASTERPROCESS_MAREGESORT_H

#endif //MASTERPROCESS_MAREGESORT_H

#include <iostream>
#include <clocale>
#include <chrono>
#include <random>
#include <algorithm>
#include <vector>
#include <mpi.h>

#include "../MasterProcess/Start.h"
#include "../MasterProcess/Thread/ParallelSortThread.h"

inline MasterProcess::ParallelSortThread parallel_sort_thread;

namespace MPI {
    inline int start(int argc, char** argv) {
        MPI_Init(&argc, &argv);

        int rank = 0;
        int world_size = 0;

        MPI_Comm_rank(MPI_COMM_WORLD, &rank);
        MPI_Comm_size(MPI_COMM_WORLD, &world_size);

        if (world_size != 2) {
            if (rank == 0) {
                std::cerr << "Error: the program is designed for exactly 2 nodes!" << std::endl;
            }
            MPI_Finalize();
            return 1;
        }


        const int TOTAL_SIZE = 100'000'000;
        const int HALF_SIZE = TOTAL_SIZE / 2;

        if (rank == 0) {
            std::cout << "[PC 1] Mass generation on " << TOTAL_SIZE << " elements..." << std::endl;
            std::vector<int> full_array(TOTAL_SIZE);

            std::mt19937 gen(std::random_device{}());
            std::uniform_int_distribution<int> dist(1, 1'000'000);
            for (int& x : full_array) {
                x = dist(gen);
            }

            double start_time = MPI_Wtime();
            std::cout << "[PC 1] Sending the second half to PC 2" << std::endl;
            MPI_Send(full_array.data() + HALF_SIZE, HALF_SIZE, MPI_INT, 1, 0, MPI_COMM_WORLD);

            std::cout << "[PC 1] Sorting the first half locally" << std::endl;
            std::vector<int> first_half(full_array.begin(), full_array.begin() + HALF_SIZE);
            parallel_sort_thread.parallel_sort(&*first_half.begin(), &*first_half.end());

            std::copy(first_half.begin(), first_half.end(), full_array.begin());

            std::cout << "[PC 1] Expecting the result from PC 2" << std::endl;
            MPI_Recv(full_array.data() + HALF_SIZE, HALF_SIZE, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            std::cout << "[PC 1] Final merging of halves" << std::endl;
            std::inplace_merge(full_array.begin(), full_array.begin() + HALF_SIZE, full_array.end());

            double end_time = MPI_Wtime();
            std::cout << "[PC 1] Done! Total time (network + sorting):" << (end_time - start_time) << " sec" << std::endl;

            if (std::is_sorted(full_array.begin(), full_array.end())) {
                std::cout << "[PC 1] SUCCESS: The entire array is sorted correctly!" << std::endl;
            }

        }
        else if (rank == 1) {
            std::vector<int> second_half(HALF_SIZE);

            std::cout << "[PC 2] Expecting the data from PC 1" << std::endl;
            MPI_Recv(second_half.data(), HALF_SIZE, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            std::cout << "[PC 2] Sorting the second half" << std::endl;
            parallel_sort_thread.parallel_sort(&*second_half.begin(), &*second_half.end());

            std::cout << "[PC 2] Sending the second half to PC 1" << std::endl;
            MPI_Send(second_half.data(), HALF_SIZE, MPI_INT, 0, 0, MPI_COMM_WORLD);
        }

        MPI_Finalize();
        return 0;
    }
}
