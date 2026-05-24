
// vedic_kernels.cpp
#include "vedic_kernels.h"
#include <cmath>
#include <iostream>
#include <algorithm>

#ifdef __ARM_NEON__
    #include "vedic_neon_kernels.h"
#endif

// 1. Vedic Multiplier Kernel: NEON Optimized
uint16_t vedic_urdhva_tiryagbhyam_8bit(uint8_t a, uint8_t b) {
#ifdef __ARM_NEON__
    uint8x8_t va = vdup_n_u8(a);
    uint8x8_t vb = vdup_n_u8(b);
    uint16x8_t result_vec = vmull_u8(va, vb);
    return vgetq_lane_u16(result_vec, 0);
#else
    return static_cast<uint16_t>(a) * static_cast<uint16_t>(b);
#endif
}

// 2. Quantum Activation Function: LUT Optimized
#define LUT_SIZE 256
#define INPUT_RANGE_MAX 6.283185f
static float qutrit_lut[LUT_SIZE];
static bool lut_initialized = false;

void init_qutrit_lut() {
    for (int i = 0; i < LUT_SIZE; ++i) {
        float x = (static_cast<float>(i) / (LUT_SIZE - 1)) * INPUT_RANGE_MAX;
        qutrit_lut[i] = std::sin(x) + std::cos(x * 0.5f);
    }
    lut_initialized = true;
}

float quantum_triguna_qutrit(float input_val) {
    if (!lut_initialized) init_qutrit_lut();
    float wrapped_input = std::fmod(std::abs(input_val), INPUT_RANGE_MAX);
    int index = static_cast<int>((wrapped_input / INPUT_RANGE_MAX) * (LUT_SIZE - 1));
    return qutrit_lut[index];
}

// 3. Integrated Vedic Neural Network Layer: SIMD vs Scalar Fallback
void vedic_aum_attention_vec(const int8_t* input_vec, size_t vec_len, int8_t* output_vec) {
#ifdef __ARM_NEON__
    // Call the explicit SIMD implementation from vedic_neon_kernels.h
    vedic_aum_attention_vec_neon(input_vec, vec_len, output_vec);
#else
    if (!input_vec || !output_vec || vec_len == 0) return;

    int32_t sum_of_squares = 0;
    for (size_t i = 0; i < vec_len; ++i) {
        sum_of_squares += static_cast<int32_t>(input_vec[i]) * static_cast<int32_t>(input_vec[i]);
    }

    int32_t divisor = static_cast<int32_t>(vec_len) * 100;
    int32_t scaled_sum = sum_of_squares * 10;
    int32_t attention_val = (divisor != 0) ? (scaled_sum / divisor) : 0;

    for (size_t i = 0; i < vec_len; ++i) {
        int32_t result = static_cast<int32_t>(input_vec[i]) + attention_val;
        if (result > 127) result = 127;
        else if (result < -128) result = -128;
        output_vec[i] = static_cast<int8_t>(result);
    }
#endif
}
