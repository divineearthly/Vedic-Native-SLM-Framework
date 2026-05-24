
#ifndef VEDIC_NEON_KERNELS_H
#define VEDIC_NEON_KERNELS_H

#include <arm_neon.h>
#include <cstdint>
#include <cstddef>
#include <algorithm>

// SIMD implementation of Vedic Attention sum-of-squares and application
static inline void vedic_aum_attention_vec_neon(const int8_t* input_vec, size_t vec_len, int8_t* output_vec) {
    if (vec_len == 0) return;

    int32_t sum_sq = 0;
    size_t i = 0;
    
    // 1. Vectorized Sum of Squares calculation
    int32x4_t sum_vec = vdupq_n_s32(0);
    
    for (; i + 16 <= vec_len; i += 16) {
        int8x16_t data = vld1q_s8(input_vec + i);
        // Extract two 8-element 16-bit vectors
        int16x8_t low = vmovl_s8(vget_low_s8(data));
        int16x8_t high = vmovl_s8(vget_high_s8(data));
        // Multiply and accumulate into 32-bit vector
        sum_vec = vmlal_s16(sum_vec, vget_low_s16(low), vget_low_s16(low));
        sum_vec = vmlal_s16(sum_vec, vget_high_s16(low), vget_high_s16(low));
        sum_vec = vmlal_s16(sum_vec, vget_low_s16(high), vget_low_s16(high));
        sum_vec = vmlal_s16(sum_vec, vget_high_s16(high), vget_high_s16(high));
    }
    
    // Horizontal add of the 32-bit vector sum
    sum_sq = vaddvq_s32(sum_vec);

    // Scalar fallback for remaining elements
    for (; i < vec_len; ++i) {
        sum_sq += static_cast<int32_t>(input_vec[i]) * static_cast<int32_t>(input_vec[i]);
    }

    // 2. Fixed-point scaling and application
    int32_t divisor = static_cast<int32_t>(vec_len) * 100;
    int32_t scaled_sum = sum_sq * 10;
    int32_t attention_val = (divisor != 0) ? (scaled_sum / divisor) : 0;

    // Vectorized addition and clamping
    int8x16_t v_att = vdupq_n_s8(static_cast<int8_t>(std::max(-128, std::min(127, attention_val))));
    
    i = 0;
    for (; i + 16 <= vec_len; i += 16) {
        int8x16_t data = vld1q_s8(input_vec + i);
        int8x16_t result = vqaddq_s8(data, v_att); // Saturating add handles clamping
        vst1q_s8(output_vec + i, result);
    }

    for (; i < vec_len; ++i) {
        int32_t res = static_cast<int32_t>(input_vec[i]) + attention_val;
        output_vec[i] = static_cast<int8_t>(std::max(-128, std::min(127, res)));
    }
}

#endif
