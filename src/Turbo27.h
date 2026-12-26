// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cstdint>
namespace melonDS::Turbo27 {
inline unsigned popFirst(std::uint32_t& mask) {
#if defined(__GNUC__) || defined(__clang__)
    const unsigned i = __builtin_ctz(mask);
#else
    unsigned i = 0;
    while (!(mask & (1u << i))) ++i;
#endif
    mask &= mask - 1;
    return i;
}
// Only merge whole scheduler iterations. Stop BEFORE the event margin
// or any independent timer overflow (including cascading timer sources).
template<class Timer>
inline unsigned idleSpan(std::uint64_t distance, unsigned mask, const Timer* timers) {
    if (distance <= 135) return 64;
    unsigned span = distance >= 1032 ? 1024 : unsigned(distance - 8) & ~63u;
    while (mask) {
        auto& timer = timers[popFirst(mask)];
        if (timer.Counter >= (1u<<26) || timer.CycleShift > 10) return 64;
        unsigned safe = ((1u<<26)-1-timer.Counter) >> timer.CycleShift;
        if (safe < 128) return 64;
        if (safe < span) span = safe & ~63u;
    }
    return span;
}
}
