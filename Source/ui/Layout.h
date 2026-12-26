#pragma once

#include <juce_graphics/juce_graphics.h>

namespace ledigit::ui::layout
{
constexpr int designWidth = 1500;
constexpr int designHeight = 840;

constexpr int headerBottom = 108;
constexpr int sideRail = 42;

// Program bank bay (left column).
constexpr int bayX = 62;
constexpr int bayY = 116;
constexpr int bayW = 294;
constexpr int bayH = 690;

// Global algorithm and effects strip.
constexpr int stripX = 372;
constexpr int stripY = 116;
constexpr int stripW = 1066;
constexpr int stripH = 154;

// Four operator cards.
constexpr int cardsY = 282;
constexpr int cardW = 256;
constexpr int cardH = 524;
constexpr int cardGap = 14;

constexpr int cardX (int index) noexcept
{
    return stripX + index * (cardW + cardGap);
}

// Header widgets.
constexpr int logoX = 62;
constexpr int logoY = 20;
constexpr int logoW = 66;
constexpr int logoH = 60;
constexpr int lcdX = 494;
constexpr int lcdY = 13;
constexpr int lcdW = 500;
constexpr int lcdH = 86;

inline juce::Rectangle<float> bayBounds() noexcept
{
    return { static_cast<float> (bayX), static_cast<float> (bayY),
             static_cast<float> (bayW), static_cast<float> (bayH) };
}

inline juce::Rectangle<float> stripBounds() noexcept
{
    return { static_cast<float> (stripX), static_cast<float> (stripY),
             static_cast<float> (stripW), static_cast<float> (stripH) };
}

inline juce::Rectangle<float> cardBounds (int index) noexcept
{
    return { static_cast<float> (cardX (index)), static_cast<float> (cardsY),
             static_cast<float> (cardW), static_cast<float> (cardH) };
}
} // namespace ledigit::ui::layout
