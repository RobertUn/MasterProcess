//
// Created by UnRobWarrior on 28.10.2026.
//

#ifndef MASTERPROCESS_SORTUTILS_H
#define MASTERPROCESS_SORTUTILS_H

#include <algorithm>
#include <vector>

namespace MasterProcess {
    struct SortUtils {
        static void merge(int *begin, int *mid, int *end)  {
            std::vector<int> temp;
            temp.reserve(std::distance(begin, end));

            int* left = begin;
            int* right = mid;

            while (left != mid && right != end) {
                if (*left <= *right) {
                    temp.push_back(*left);
                    left++;
                }
                else {
                    temp.push_back(*right);
                    right++;
                }
            }

            std::move(left, mid, std::back_inserter(temp));
            std::move(right, end, std::back_inserter(temp));

            std::ranges::move(temp, begin);
        }

        static void merge_sort(int* begin, int* end)  {
            size_t size = end - begin;
            if (size <= 1) return;

            int* mid = begin + size / 2;
            merge_sort(begin, mid);
            merge_sort(mid, end);

            merge(begin, mid, end);
        }
    };
}

#endif //MASTERPROCESS_SORTUTILS_H
