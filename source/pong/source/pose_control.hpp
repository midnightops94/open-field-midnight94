#pragma once

#include <stdint.h>

namespace pong_live_pose {

// The owner supplies one coherent snapshot of normalized unsigned Q15 knobs.
// No stored bank or audio state is fetched by this policy.
struct Controls {
    uint32_t court;
    uint32_t rally;
    uint32_t spin;
};

struct Selection {
    unsigned material;
    unsigned pose;
    unsigned ball;
    unsigned arrow;
    unsigned marks;
};

constexpr unsigned pose_count = 6;
constexpr unsigned first_ball = pose_count;
constexpr unsigned first_arrow = first_ball + 3;
constexpr unsigned no_arrow = first_arrow + 6;

inline bool select(Controls controls, unsigned wall, unsigned players,
                   unsigned texture, Selection& out) {
    if (controls.court > 32767 || controls.rally > 32767 || controls.spin > 32767 ||
        wall >= 3 || players >= 2 || texture >= 3) {
        return false;
    }
    constexpr unsigned middle = 16384;
    // Both continuous axes now project the same authored reference mesh
    // rather than switching among nine baked geometries per mode.
    const unsigned pose = texture * 2 + players;
    const unsigned marks = controls.rally < middle
        ? 1u + ((2u * controls.rally + 8192u) >> 14u)
        : 3u + ((3u * (controls.rally - middle) + 8192u) >> 14u);
    const unsigned ball = first_ball + texture;
    const unsigned arrow = controls.spin == middle ? no_arrow
        : first_arrow + texture * 2 + static_cast<unsigned>(controls.spin > middle);
    out = {wall, pose, ball, arrow, marks};
    return true;
}

} // namespace pong_live_pose
