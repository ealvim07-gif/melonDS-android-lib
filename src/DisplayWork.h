// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cstdint>
namespace melonDS {
inline bool SkipSpritePixels(bool omit, unsigned line, unsigned vcount, bool secondary, bool capture)
{
    // Line zero belongs to the next frame, whose visibility is not known yet.
    return omit && line > 0 && line < 192 && vcount == line - 1 && (secondary || !capture);
}

// Ordered coarse bins. The exact original edge rule is still applied per line.
struct PolygonBands
{
    static constexpr int Height = 8;
    std::uint16_t ids[192 / Height][2048];
    int counts[192 / Height];

    void reset() { for (auto& n : counts) n = 0; }
    void add(int index, int top, int bottom)
    {
        if (top >= 192 || bottom < 0 || top > bottom) return;
        int first = top < 0 ? 0 : top;
        int last = bottom >= 192 ? 191 : bottom == top ? top : bottom - 1;
        if (last < first) return;
        for (int b = first / Height; b <= last / Height; ++b)
            ids[b][counts[b]++] = index;
    }
};
}
