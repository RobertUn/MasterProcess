#include <random>

#include "GPU/Start.h"



int main() {
    const size_t N = 1'000'000;
    std::vector<float> dataA(N);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(-1000, 1000);
    for (size_t i = 0; i < N; ++i) {
        dataA[i] = static_cast<float>(dist(gen));
    }
    std::vector<float> dataB(dataA.size(), 1.0f);

    GPU::multiply_matrix(dataA, dataB, static_cast<uint>(std::sqrt(dataA.size())));
}
