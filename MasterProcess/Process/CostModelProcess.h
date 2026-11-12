//
// Created by UnRobWarrior on 28.10.2026.
//

#ifndef MASTERPROCESS_COSTMODEL_H
#define MASTERPROCESS_COSTMODEL_H

#include <cmath>

#include "../SortUtils.h"

namespace MasterProcess {
    class CostModelProcess {
    private:
        int max_useful_depth;
        double fork_cost;
        double sort_coefficient = 1.0;
        int min_parallel_size = 50'000;

        double sort_time(int n) const { return sort_coefficient * n * std::log2(n); }
    public:
        CostModelProcess();
        ~CostModelProcess() = default;

        bool should_spawn(size_t n, int depth);
    };
}


#endif //MASTERPROCESS_COSTMODEL_H
