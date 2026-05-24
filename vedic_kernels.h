
// vedic_kernels.h

#ifndef VEDIC_KERNELS_H
#define VEDIC_KERNELS_H

#include <cstdint> // For uint8_t, uint16_t, int8_t
#include <cstddef> // For size_t

#ifdef __cplusplus
extern "C" {
#endif

// 1. Vedic Multiplier Kernel: vedic_urdhva_tiryagbhyam_8bit
uint16_t vedic_urdhva_tiryagbhyam_8bit(uint8_t a, uint8_t b);

// 2. Quantum Activation Function Kernel: quantum_triguna_qutrit
float quantum_triguna_qutrit(float input_val);

// 3. Vedic Neural Network Layer Kernel: vedic_aum_attention_vec
void vedic_aum_attention_vec(
    const int8_t* input_vec,
    size_t vec_len,
    int8_t* output_vec
);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // VEDIC_KERNELS_H
