// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
namespace melonDS::Fast29 {
// One token covers a complete group. The producer signals AFTER the final
// pass of the last row and the consumer waits BEFORE the first read.
struct Rows {
    unsigned mask=0;
    void begin(bool grouped) { mask=grouped ? 7u : 0u; }
    bool signal(unsigned finished) const { return (finished & mask)==mask; }
    bool wait(unsigned line) const { return line<192 && (line & mask)==0; }
    int tokens() const { return 192/(mask+1); }
};
template<typename Fn>
inline void timers(unsigned mask, unsigned base, Fn tick) {
    mask &= 15u;
    while (mask) {
#if defined(__clang__) || defined(__GNUC__)
        unsigned i=__builtin_ctz(mask);
#else
        unsigned i=0;
        while (!(mask & (1u<<i))) ++i;
#endif
        tick(base+i);
        mask &= mask-1;
    }
}
}
