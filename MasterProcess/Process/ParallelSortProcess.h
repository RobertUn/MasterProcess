//
// Created by UnRobWarrior on 21.10.2026.
//

#ifndef MASTERPROCESS_PROCESSMANAGER_H
#define MASTERPROCESS_PROCESSMANAGER_H

#include <cstdlib>
#include <sys/_types/_pid_t.h>
#include <unistd.h>
#include <iterator>
#include <algorithm>
#include <sys/wait.h>
#include <vector>

#include "../SortUtils.h"
#include "CostModelProcess.h"

namespace MasterProcess {
    class ParallelSortProcess {
    private:
        CostModelProcess cost_model;

    public:
        void parallel_sort(int* begin, int* end, int* counter, int depth = 0);
    };
}


#endif //MASTERPROCESS_PROCESSMANAGER_H
