#include <metal_stdlib>
using namespace metal;

kernel void multiply_by_two(device const float* inVector [[buffer(0)]],
        device float* outVector [[buffer(1)]],
        uint id [[thread_position_in_grid]]) {
    outVector[id] = inVector[id] * 2.0f;
}

kernel void matrix_multiply(device float* matrix_a [[buffer(0)]],
        device float* matrix_b [[buffer(1)]],
        device float* matrix_c [[buffer(2)]],
        constant uint& N [[buffer(3)]],
        uint2 id [[thread_position_in_grid]]) {
    uint row = id.y;
    uint col = id.x;

    if (row < N && col < N) {
        float sum = 0.0f;
        for (uint k = 0; k < N; k++) {
            sum += matrix_a[row * N + k] * matrix_b[k * N + col];
        }
        matrix_c[row * N + col] = sum;
    }
}
