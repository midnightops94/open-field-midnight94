#pragma once

#include <stdint.h>

namespace pong_rally {

constexpr uint32_t legacy_knee = 24576;
constexpr uint32_t maximum_repeats = 24;
constexpr uint32_t sustain_rally_start = 28672; // Final 12.5% of Rally, with the v18 endpoint.
constexpr uint32_t sustain_input_start = 28672; // Final 12.5% of Input.

inline bool hold(uint32_t rally, uint32_t input) {
    return rally == 32767u && input == 32767u;
}

// Normal encoder detents span 983 words. After Hold, interpolate the
// three finite targets and finish the extended zone at the fourth detent.
inline uint32_t released_feedback(uint32_t rally, uint32_t input) {
    constexpr uint32_t detent = 983u;
    const uint32_t low = rally < input ? rally : input;
    const uint32_t steps = 32767u - low;
    if (steps >= 4u * detent) return 0;
    constexpr uint16_t level[] = {65535, 65012, 63898, 61604, 52000};
    const uint32_t index = steps / detent;
    const uint32_t offset = steps - index * detent;
    return level[index] - ((level[index] - level[index + 1]) * offset) / detent;
}

inline uint32_t sustain(uint32_t rally, uint32_t input) {
    if (rally <= sustain_rally_start || input <= sustain_input_start) return 0;
    const uint32_t r = rally >= 32767u ? 65535u : (rally - sustain_rally_start) << 4;
    const uint32_t i = input >= 32767u ? 65535u : (input - sustain_input_start) << 4;
    const uint32_t curve = (r * r + 65535u) >> 16;
    return (curve * i + 65535u) >> 16;
}

// Preserve the original 1–12 steps and open up the upper quarter of the knob.
constexpr uint32_t repeats(uint32_t q15) {
    return q15 <= legacy_knee
        ? 1u + ((15u * q15 + 16384u) >> 15)
        : 12u + ((12u * (q15 - legacy_knee) + 4096u) >> 13);
}

// Nominal number of feedback passes to -60 dB. The wall, ducking and codec
// determine how many real reflections remain audible for a given signal.
static inline uint32_t feedback(uint32_t count) {
    static const uint16_t q16[maximum_repeats] = {
        66, 2072, 6554, 11654, 16462, 20724, 24429, 27636,
        30419, 32846, 34975, 36854, 38522, 40012, 41350, 42558,
        43653, 44649, 45560, 46396, 47165, 47876, 48534, 49145,
    };
    return q16[count - 1];
}

} // namespace pong_rally
