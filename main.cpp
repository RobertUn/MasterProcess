#include <iostream>
#include <clocale>
#include <chrono>
#include <random>
#include <algorithm>
#include <vector>
#include <mpi.h>

#include "MPI/MaregeSort.h"

int main(int argc, char** argv) {
    MPI::start(argc, argv);
    return 0;
}