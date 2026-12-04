#pragma once
#include <stdint.h>

namespace organ_rotor {

// One cabinet history per voice. The rotor clock lives on the audio thread.
struct Lane {
    int32_t bass;
    uint32_t last_tick;
};

struct Cursor {
    int32_t horn;
    int32_t drum;
    int32_t horn_step;
    int32_t drum_step;
};

// The display thread publishes the selected Organ sound's Spin, raw 0–32767.
void set_spin(unsigned raw);
uint32_t phase();

// Called once per 128-frame voice render. One iteration then handles two
// 88.2 kHz output frames, as in the approved dry voice paired-sample render.
Cursor begin_block(Lane& lane);

// Signed Q21 gains four bits over Organ 7. The crossover delta is bounded
// by 4,194,303 units and its multiply by three fits comfortably in int32_t.
__attribute__((always_inline)) inline int32_t cabinet_product(int32_t value, int32_t gain) {
#if defined(__bfin__) || defined(__BFIN__)
    int lo, hi;
    asm("(R1:0) = %2 * %3 (IS,NS); %0 = ALIGN16(R1,R0);"
        : "=q0"(lo), "=q1"(hi) : "d"(value), "d"(gain * 2) : "ASTAT");
    return lo;
#else
    return int32_t((int64_t(value) * gain) >> 15);
#endif
}

__attribute__((always_inline)) inline int32_t to_q31(int32_t value) {
#if defined(__bfin__) || defined(__BFIN__)
    int32_t result;
    asm("%0 = %1 << 10 (S);" : "=d"(result) : "d"(value) : "ASTAT");
    return result;
#else
    if (value > 2097151) return INT32_MAX;
    if (value < -2097152) return INT32_MIN;
    return value * 1024;
#endif
}

inline int32_t crossover_delta(int32_t difference) {
    // Nearest integer, with ties away from zero on both sides.
    const int32_t scaled = difference * 3;
    return (scaled + 16 + (scaled >> 31)) >> 5;
}

__attribute__((always_inline)) inline void stereo_pair(Lane& lane, Cursor& rotor, int32_t mono_q31, int& left, int& right) {
    const int32_t input = mono_q31 >> 10;
    // A one-pole crossover at about 690 Hz at the paired-sample rate.
    lane.bass += crossover_delta(input - lane.bass);
    const int32_t treble = input - lane.bass;
    const int32_t body = input - (treble >> 2);
    const int32_t width = cabinet_product(treble, rotor.horn >> 6)
                        + cabinet_product(lane.bass, rotor.drum >> 6);
    left = to_q31(body + width);
    right = to_q31(body - width);
    rotor.horn += rotor.horn_step;
    rotor.drum += rotor.drum_step;
}

}  // namespace organ_rotor
