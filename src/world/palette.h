// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include "ui/geometry.h"
#include "world/sky.h"

namespace clockapp::world {

// The colours of a city's face and card at its sky, blended continuously
// from night through twilight to day, for the window's dark page.
struct SkyPalette
{
    // The face's dial, top to bottom.
    dot::ui::Color dialTop;
    dot::ui::Color dialBottom;
    dot::ui::Color rim;
    dot::ui::Color ticks;
    dot::ui::Color numerals;
    dot::ui::Color hands;
    dot::ui::Color handShadow;
    // Over the card's top, fading into the card.
    dot::ui::Color glow;
    // Stars over the dial, 0 by day.
    double stars = 0;

    static SkyPalette of(const Sky& sky);
};

dot::ui::Color mix(dot::ui::Color a, dot::ui::Color b, double t);

// The second hand, the same in every sky.
inline constexpr dot::ui::Color kSecondHand = dot::ui::Color::rgb(0xFF7A1A);

} // namespace clockapp::world
