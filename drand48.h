#pragma once
#include <stdint.h>

#define drand48 my_drand48
#define srand48 my_srand48

inline uint64_t& my_rand48_state() {
    static uint64_t x = 0x1234ABCD330EULL;
    return x;
}

inline void my_srand48(long seed) {
    my_rand48_state() = (((uint64_t)(uint32_t)seed) << 16) | 0x330EULL;
}

inline double my_drand48() {
    uint64_t& x = my_rand48_state();
    x = (0x5DEECE66DULL * x + 0xBULL) & 0xFFFFFFFFFFFFULL;
    return (double)x / 281474976710656.0;
}