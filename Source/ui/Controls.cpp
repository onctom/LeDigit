#include "Controls.h"

#include "LeDigitLookAndFeel.h"

#include "../Presets.h"

#include <LeDigitAssets.h>

#include <cmath>

namespace ledigit::ui
{
namespace
{
juce::Colour ivory() { return juce::Colour (0xffe7e1d0); }
juce::Colour amber() { return juce::Colour (0xffefb14a); }
juce::Colour amberDeep() { return juce::Colour (0xffb96f1d); }
juce::Colour ink() { return juce::Colour (0xff2b1a05); }

juce::Font buttonFont (float height, FontWeight weight = FontWeight::semibold)
{
    return LeDigitLookAndFeel::font (height, weight);
}

void fillEllipseGradient (juce::Graphics& g, juce::Rectangle<float> bounds,
                          juce::Colour start, juce::Colour end)
{
    g.setGradientFill (juce::ColourGradient (start, bounds.getTopLeft(), end,
                                              bounds.getBottomRight(), false));
    g.fillEllipse (bounds);
}

void drawRaisedPanel (juce::Graphics& g, juce::Rectangle<float> rect, float radius)
{
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillRoundedRectangle (rect.expanded (2.0f).translated (0.0f, 3.0f), radius + 2.0f);

    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff34383a), rect.getTopLeft(),
                                              juce::Colour (0xff1d1f21), rect.getBottomLeft(), false));
    g.fillRoundedRectangle (rect, radius);

    g.setColour (juce::Colours::black.withAlpha (0.82f));
    g.drawRoundedRectangle (rect, radius, 1.2f);
    g.setColour (juce::Colours::white.withAlpha (0.09f));
    g.drawRoundedRectangle (rect.reduced (1.3f), juce::jmax (1.0f, radius - 1.0f), 0.8f);
}

void drawRecessedPanel (juce::Graphics& g, juce::Rectangle<float> rect, float radius)
{
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillRoundedRectangle (rect.expanded (1.5f).translated (0.0f, 2.0f), radius + 1.5f);

    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff151718), rect.getTopLeft(),
                                              juce::Colour (0xff25282a), rect.getBottomLeft(), false));
    g.fillRoundedRectangle (rect, radius);

    g.setColour (juce::Colours::black.withAlpha (0.85f));
    g.drawRoundedRectangle (rect, radius, 1.1f);
    g.setColour (juce::Colours::white.withAlpha (0.08f));
    g.drawRoundedRectangle (rect.reduced (1.4f), juce::jmax (1.0f, radius - 1.0f), 0.7f);
}

void drawArrowHead (juce::Graphics& g, juce::Point<float> tip, juce::Point<float> direction,
                    float size, juce::Colour colour)
{
    const auto normal = juce::Point<float> (-direction.y, direction.x);
    juce::Path head;
    head.addTriangle (tip, tip - direction * size + normal * (size * 0.52f),
                      tip - direction * size - normal * (size * 0.52f));
    g.setColour (colour);
    g.fillPath (head);
}

void drawEdge (juce::Graphics& g, juce::Point<float> from, juce::Point<float> to, float radius,
               juce::Colour colour)
{
    const auto delta = to - from;
    const auto length = delta.getDistanceFromOrigin();

    if (length < 1.0f)
        return;

    const auto direction = delta / length;
    const auto start = from + direction * (radius + 2.5f);
    const auto tip = to - direction * (radius + 4.0f);

    g.setColour (colour);
    g.drawLine ({ start, tip }, 1.7f);
    drawArrowHead (g, tip, direction, 6.5f, colour);
}
} // namespace

//==============================================================================
MetalBackground::MetalBackground()
{
    setInterceptsMouseClicks (false, false);
}

void MetalBackground::drawScrew (juce::Graphics& g, juce::Point<float> centre, float radius,
                                 float slotAngle)
{
    auto bounds = juce::Rectangle<float> (radius * 2.0f, radius * 2.0f).withCentre (centre);
    g.setColour (juce::Colours::black.withAlpha (0.65f));
    g.fillEllipse (bounds.expanded (2.0f).translated (1.2f, 2.2f));

    juce::ColourGradient rim (juce::Colour (0xffa8a296), bounds.getTopLeft(),
                              juce::Colour (0xff202325), bounds.getBottomRight(), false);
    rim.addColour (0.45, juce::Colour (0xff595b58));
    g.setGradientFill (rim);
    g.fillEllipse (bounds);
    g.setColour (juce::Colours::black.withAlpha (0.78f));
    g.drawEllipse (bounds, 0.8f);

    auto inner = bounds.reduced (radius * 0.23f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff4c504f), inner.getTopLeft(),
                                              juce::Colour (0xff7a7c75), inner.getBottomRight(), false));
    g.fillEllipse (inner);

    const auto direction = juce::Point<float> (std::cos (slotAngle), std::sin (slotAngle));
    const auto start = centre - direction * (radius * 0.62f);
    const auto end = centre + direction * (radius * 0.62f);
    g.setColour (juce::Colours::black.withAlpha (0.84f));
    g.drawLine ({ start, end }, radius * 0.24f);
    g.setColour (juce::Colours::white.withAlpha (0.16f));
    g.drawLine ({ start.translated (0.0f, 1.0f), end.translated (0.0f, 1.0f) }, 0.75f);
}

void MetalBackground::rebuildTexture()
{
    if (getWidth() <= 0 || getHeight() <= 0)
        return;

    juce::Random random (0x1ed1617);
    juce::Image tile (juce::Image::ARGB, 512, 512, true);

    for (int y = 0; y < tile.getHeight(); ++y)
    {
        const auto rowShift = random.nextInt (7) - 3;
        for (int x = 0; x < tile.getWidth(); ++x)
        {
            const auto variation = random.nextInt (9) - 4 + rowShift;
            tile.setPixelAt (x, y, juce::Colour::fromRGB (
                static_cast<juce::uint8> (juce::jlimit (0, 255, 35 + variation)),
                static_cast<juce::uint8> (juce::jlimit (0, 255, 37 + variation)),
                static_cast<juce::uint8> (juce::jlimit (0, 255, 39 + variation))));
        }
    }

    texture = juce::Image (juce::Image::ARGB, getWidth(), getHeight(), true);
    juce::Graphics g (texture);
    g.setTiledImageFill (tile, 0, 0, 1.0f);
    g.fillAll();

    // Soft studio lighting from above and a gentle vignette.
    juce::ColourGradient shade (juce::Colours::white.withAlpha (0.07f), 0.0f, 0.0f,
                                juce::Colours::black.withAlpha (0.34f), 0.0f,
                                static_cast<float> (getHeight()), false);
    shade.addColour (0.18, juce::Colours::transparentBlack);
    shade.addColour (0.70, juce::Colours::black.withAlpha (0.10f));
    g.setGradientFill (shade);
    g.fillAll();

    g.setGradientFill (juce::ColourGradient (juce::Colours::transparentBlack,
                                              static_cast<float> (getWidth()) * 0.5f, 0.0f,
                                              juce::Colours::black.withAlpha (0.35f), 0.0f,
                                              static_cast<float> (getWidth()) * 0.5f, true));
    g.fillAll();

    // Fine brushing streaks and hairline rub marks in the graphite finish.
    for (int streak = 0; streak < 420; ++streak)
    {
        const auto start = juce::Point<float> (random.nextFloat() * getWidth(),
                                                random.nextFloat() * getHeight());
        const auto length = 20.0f + random.nextFloat() * 180.0f;
        const auto angle = (random.nextFloat() - 0.5f) * 0.025f;
        const auto end = start.translated (std::cos (angle) * length, std::sin (angle) * length);
        const auto bright = random.nextBool();
        g.setColour (bright ? juce::Colours::white.withAlpha (0.018f + random.nextFloat() * 0.03f)
                            : juce::Colours::black.withAlpha (0.035f + random.nextFloat() * 0.055f));
        g.drawLine ({ start, end }, random.nextFloat() < 0.88f ? 0.55f : 0.95f);
    }

    // Paint wear along the chassis edges.
    for (int chip = 0; chip < 130; ++chip)
    {
        const auto horizontal = random.nextBool();
        const auto x = horizontal ? random.nextFloat() * getWidth()
                                  : (random.nextBool() ? 4.0f + random.nextFloat() * 5.0f
                                                       : getWidth() - 4.0f - random.nextFloat() * 5.0f);
        const auto y = horizontal ? (random.nextBool() ? 4.0f + random.nextFloat() * 5.0f
                                                       : getHeight() - 4.0f - random.nextFloat() * 5.0f)
                                  : random.nextFloat() * getHeight();
        g.setColour (juce::Colour (0xff8f8c82).withAlpha (0.10f + random.nextFloat() * 0.16f));
        g.fillEllipse (x, y, 0.7f + random.nextFloat() * 2.0f, 0.5f + random.nextFloat());
    }
}

void MetalBackground::paint (juce::Graphics& g)
{
    if (! texture.isValid() || texture.getWidth() != getWidth() || texture.getHeight() != getHeight())
        rebuildTexture();

    g.drawImageAt (texture, 0, 0);

    const auto width = static_cast<float> (getWidth());
    const auto height = static_cast<float> (getHeight());

    // Rack side rails (ears) with mounting screws.
    const auto railWidth = static_cast<float> (layout::sideRail);
    for (const auto left : { true, false })
    {
        const auto rail = juce::Rectangle<float> (left ? 0.0f : width - railWidth, 0.0f,
                                                    railWidth, height);
        g.setGradientFill (juce::ColourGradient (
            juce::Colour (0xff1f2224), rail.getTopLeft(),
            juce::Colour (0xff101213), left ? rail.getTopRight() : rail.getBottomLeft(), false));
        g.fillRect (rail);

        g.setColour (juce::Colours::black.withAlpha (0.8f));
        g.fillRect (left ? rail.getRight() - 2.0f : rail.getX(), 0.0f, 2.0f, height);
        g.setColour (juce::Colours::white.withAlpha (0.08f));
        g.fillRect (left ? rail.getRight() - 3.2f : rail.getX() + 2.4f, 0.0f, 0.8f, height);

        const auto screwX = left ? 21.0f : width - 21.0f;
        for (int index = 0; index < 4; ++index)
        {
            const auto y = 78.0f + static_cast<float> (index) * 228.0f;
            g.setColour (juce::Colours::black.withAlpha (0.55f));
            g.fillEllipse (juce::Rectangle<float> (14.0f, 14.0f).withCentre ({ screwX, y }));
            drawScrew (g, { screwX, y }, 8.5f, 0.35f + static_cast<float> (index) * 0.83f);
        }
    }

    // Main front plate.
    const auto plate = juce::Rectangle<float> (layout::sideRail, 6.0f,
                                               width - layout::sideRail * 2.0f, height - 12.0f);
    {
        juce::Path platePath;
        platePath.addRoundedRectangle (plate, 7.0f);
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.035f),
                                                  plate.getTopLeft(), juce::Colours::black.withAlpha (0.16f),
                                                  plate.getBottomLeft(), false));
        g.fillPath (platePath);
        g.setColour (juce::Colours::black.withAlpha (0.82f));
        g.drawRoundedRectangle (plate, 7.0f, 1.6f);
        g.setColour (juce::Colours::white.withAlpha (0.12f));
        g.drawRoundedRectangle (plate.reduced (1.6f), 5.5f, 0.9f);
    }

    // Header lower rule with a warm accent line.
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillRect (juce::Rectangle<float> (54.0f, 103.0f, width - 108.0f, 2.0f));
    g.setColour (amber().withAlpha (0.30f));
    g.fillRect (juce::Rectangle<float> (62.0f, 106.0f, width - 124.0f, 1.0f));

    // Subtle divider between the system indicators and the brand block.
    g.setColour (juce::Colours::black.withAlpha (0.48f));
    g.fillRect (juce::Rectangle<float> (1231.0f, 20.0f, 1.2f, 68.0f));
    g.setColour (juce::Colours::white.withAlpha (0.07f));
    g.fillRect (juce::Rectangle<float> (1232.2f, 20.0f, 0.8f, 68.0f));

    // Program bank bay.
    const auto bay = layout::bayBounds();
    drawRecessedPanel (g, bay, 8.0f);

    const auto bankPlate = juce::Rectangle<float> (bay.getX() + 12.0f, bay.getY() + 566.0f,
                                                    bay.getWidth() - 24.0f, 102.0f);
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillRoundedRectangle (bankPlate.translated (0.0f, 1.5f), 6.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff191b1d), bankPlate.getTopLeft(),
                                              juce::Colour (0xff232628), bankPlate.getBottomLeft(), false));
    g.fillRoundedRectangle (bankPlate, 6.0f);
    g.setColour (juce::Colours::black.withAlpha (0.8f));
    g.drawRoundedRectangle (bankPlate, 6.0f, 1.0f);
    g.setColour (juce::Colours::white.withAlpha (0.07f));
    g.drawRoundedRectangle (bankPlate.reduced (1.2f), 5.0f, 0.7f);
    for (int line = 0; line < 2; ++line)
    {
        const auto y = bankPlate.getY() + 35.0f + static_cast<float> (line) * 31.0f;
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.fillRect (bay.getX() + 24.0f, y, bay.getWidth() - 48.0f, 1.0f);
        g.setColour (juce::Colours::white.withAlpha (0.05f));
        g.fillRect (bay.getX() + 24.0f, y + 1.0f, bay.getWidth() - 48.0f, 1.0f);
    }

    // Global strip.
    const auto strip = layout::stripBounds();
    drawRecessedPanel (g, strip, 8.0f);

    // Hairline dividers separating strip sections.
    auto drawVerticalRule = [&g] (float x, float y1, float y2)
    {
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRect (juce::Rectangle<float> (x, y1, 1.2f, y2 - y1));
        g.setColour (juce::Colours::white.withAlpha (0.075f));
        g.fillRect (juce::Rectangle<float> (x + 1.2f, y1, 0.8f, y2 - y1));
    };

    drawVerticalRule (strip.getX() + 126.0f, strip.getY() + 20.0f, strip.getBottom() - 20.0f);
    drawVerticalRule (strip.getX() + 458.0f, strip.getY() + 20.0f, strip.getBottom() - 20.0f);
    for (int cell = 1; cell < 5; ++cell)
    {
        const auto x = strip.getX() + 458.0f
                       + std::round (static_cast<float> (cell) * 121.6f);
        drawVerticalRule (x, strip.getY() + 28.0f, strip.getBottom() - 28.0f);
    }

    // Four operator cards.
    for (int index = 0; index < 4; ++index)
    {
        const auto card = layout::cardBounds (index);
        drawRaisedPanel (g, card, 9.0f);

        // Header divider.
        const auto headerY = card.getY() + 56.0f;
        g.setColour (juce::Colours::black.withAlpha (0.68f));
        g.fillRect (card.getX() + 12.0f, headerY, card.getWidth() - 24.0f, 1.6f);
        g.setColour (juce::Colours::white.withAlpha (0.08f));
        g.fillRect (card.getX() + 12.0f, headerY + 1.6f, card.getWidth() - 24.0f, 0.8f);

        // Warm operator tab on the left edge of the header.
        g.setColour (amber().withAlpha (0.85f));
        g.fillRoundedRectangle (card.getX() + 14.0f, card.getY() + 15.0f, 3.0f, 27.0f, 1.5f);

        // Tiny fastening screws at the bottom corners.
        drawScrew (g, { card.getX() + 16.0f, card.getBottom() - 15.0f }, 3.6f, 0.55f + index * 0.7f);
        drawScrew (g, { card.getRight() - 16.0f, card.getBottom() - 15.0f }, 3.6f, 1.25f + index * 0.4f);
    }

    // Top corner screws on the front plate.
    drawScrew (g, { 58.0f, 22.0f }, 5.2f, 0.2f);
    drawScrew (g, { 1442.0f, 22.0f }, 5.2f, 1.1f);
    drawScrew (g, { 58.0f, 818.0f }, 5.2f, 0.75f);
    drawScrew (g, { 1442.0f, 818.0f }, 5.2f, 1.55f);
}

//==============================================================================
BrandMark::BrandMark()
{
    logo = juce::ImageFileFormat::loadFrom (LeDigitAssets::onctom_logo_png,
                                             LeDigitAssets::onctom_logo_pngSize);
    setInterceptsMouseClicks (false, false);
}

void BrandMark::paint (juce::Graphics& g)
{
    if (! logo.isValid())
        return;

    const auto scale = juce::jmin (static_cast<float> (getWidth()) / logo.getWidth(),
                                   static_cast<float> (getHeight()) / logo.getHeight());
    const auto drawWidth = logo.getWidth() * scale;
    const auto drawHeight = logo.getHeight() * scale;
    const auto target = juce::Rectangle<float> (drawWidth, drawHeight)
                            .withCentre (getLocalBounds().toFloat().getCentre());

    g.setOpacity (0.97f);
    g.drawImage (logo, target, juce::RectanglePlacement::centred, true);
    g.setOpacity (1.0f);
}

//==============================================================================
LedIndicator::LedIndicator (juce::Colour colour)
    : lampColour (colour)
{
    setInterceptsMouseClicks (false, false);
}

void LedIndicator::setLit (bool shouldBeLit)
{
    const auto newLevel = shouldBeLit ? 1.0f : 0.0f;
    if (lit == shouldBeLit && std::abs (level - newLevel) < 0.001f)
        return;

    lit = shouldBeLit;
    level = newLevel;
    repaint();
}

void LedIndicator::setLevel (float normalisedLevel)
{
    const auto clamped = juce::jlimit (0.0f, 1.0f, normalisedLevel);
    const auto newLit = clamped > 0.008f;
    if (lit == newLit && std::abs (level - clamped) < 0.01f)
        return;

    lit = newLit;
    level = clamped;
    repaint();
}

void LedIndicator::paint (juce::Graphics& g)
{
    const auto diameter = static_cast<float> (juce::jmin (getWidth(), getHeight())) - 2.0f;
    const auto centre = getLocalBounds().toFloat().getCentre();
    auto lens = juce::Rectangle<float> (diameter, diameter).withCentre (centre).reduced (2.5f);
    const auto intensity = juce::jlimit (0.0f, 1.0f, lit ? juce::jmax (level, 0.35f) : 0.0f);

    g.setColour (juce::Colours::black.withAlpha (0.7f));
    g.fillEllipse (lens.expanded (3.2f).translated (0.8f, 1.6f));

    if (intensity > 0.0f)
    {
        for (int halo = 6; halo >= 1; --halo)
        {
            const auto expansion = static_cast<float> (halo) * 1.7f;
            g.setColour (lampColour.withAlpha (0.05f * intensity * (7 - halo)));
            g.fillEllipse (lens.expanded (expansion));
        }
    }

    // Metal bezel around the lens.
    fillEllipseGradient (g, lens.expanded (2.2f), juce::Colour (0xff7e807b), juce::Colour (0xff101213));
    g.setColour (juce::Colours::black.withAlpha (0.85f));
    g.drawEllipse (lens.expanded (2.2f), 0.9f);

    const auto darkOff = lampColour.withMultipliedBrightness (0.24f).withMultipliedSaturation (0.6f);
    const auto brightOn = lampColour.brighter (0.30f);
    fillEllipseGradient (g, lens, intensity > 0.0f ? brightOn : darkOff,
                         intensity > 0.0f ? lampColour.darker (0.35f)
                                          : lampColour.withMultipliedBrightness (0.10f));
    g.setColour (juce::Colours::black.withAlpha (0.7f));
    g.drawEllipse (lens, 0.8f);

    // Specular reflection on the glass dome.
    g.setColour (juce::Colours::white.withAlpha (0.20f + 0.25f * intensity));
    g.fillEllipse (juce::Rectangle<float> (lens.getWidth() * 0.46f, lens.getHeight() * 0.26f)
                       .withCentre (centre.translated (-diameter * 0.16f, -diameter * 0.22f)));
}

//==============================================================================
LcdDisplay::LcdDisplay()
{
    setInterceptsMouseClicks (false, false);
}

void LcdDisplay::setState (const State& newState)
{
    if (state == newState)
        return;

    state = newState;
    repaint();
}

void LcdDisplay::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();

    // Bezel and recess.
    g.setColour (juce::Colours::black.withAlpha (0.6f));
    g.fillRoundedRectangle (bounds.expanded (1.5f).translated (0.0f, 2.5f), 9.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff3d4041), bounds.getTopLeft(),
                                              juce::Colour (0xff0f1112), bounds.getBottomLeft(), false));
    g.fillRoundedRectangle (bounds, 8.0f);
    g.setColour (juce::Colours::black.withAlpha (0.9f));
    g.drawRoundedRectangle (bounds, 8.0f, 1.3f);
    g.setColour (juce::Colours::white.withAlpha (0.10f));
    g.drawRoundedRectangle (bounds.reduced (1.2f), 6.8f, 0.8f);

    const auto screen = bounds.reduced (6.0f);

    if (! state.powered)
    {
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff241f12), screen.getTopLeft(),
                                                  juce::Colour (0xff15130c), screen.getBottomLeft(), false));
        g.fillRoundedRectangle (screen, 4.0f);
        g.setColour (juce::Colour (0xff8b6a2a).withAlpha (0.75f));
        g.setFont (LeDigitLookAndFeel::font (23.0f, FontWeight::semibold));
        g.drawText ("STANDBY", screen.toNearestInt(), juce::Justification::centred, false);
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.drawRoundedRectangle (screen, 4.0f, 1.0f);
        return;
    }

    // Warm amber backlight with a slightly brighter centre.
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xfff5c466), screen.getTopLeft(),
                                              juce::Colour (0xffd58d23), screen.getBottomLeft(), false));
    g.fillRoundedRectangle (screen, 4.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0x55fff2cc), screen.getCentre() - juce::Point<float> (0.0f, 12.0f),
                                              juce::Colours::transparentBlack, screen.getCentre() + juce::Point<float> (0.0f, 46.0f), true));
    g.fillRoundedRectangle (screen, 4.0f);

    // Faint horizontal LCD scan lines.
    g.saveState();
    juce::Path clip;
    clip.addRoundedRectangle (screen, 4.0f);
    g.reduceClipRegion (clip);
    for (float y = screen.getY() + 1.0f; y < screen.getBottom(); y += 3.0f)
    {
        g.setColour (juce::Colour (0xff4a2c05).withAlpha (0.055f));
        g.fillRect (screen.getX(), y, screen.getWidth(), 1.0f);
    }
    g.restoreState();

    const auto x = screen.getX();
    const auto y = screen.getY();
    const auto w = screen.getWidth();

    // Row 1: program slot, program title, algorithm name.
    g.setColour (ink());
    g.setFont (LeDigitLookAndFeel::font (34.0f, FontWeight::semibold));
    g.drawText (state.slot, juce::Rectangle<float> (x + 10.0f, y - 1.0f, 52.0f, 38.0f),
                juce::Justification::centredLeft, false);

    g.setFont (LeDigitLookAndFeel::font (27.0f, FontWeight::semibold));
    g.drawText (state.title, juce::Rectangle<float> (x + 64.0f, y + 1.0f, 250.0f, 34.0f),
                juce::Justification::centredLeft, true);

    g.setFont (LeDigitLookAndFeel::font (14.0f, FontWeight::medium));
    g.setColour (ink().withAlpha (0.78f));
    g.drawText (state.algorithm, juce::Rectangle<float> (x + 316.0f, y + 7.0f, w - 324.0f, 20.0f),
                juce::Justification::centredRight, true);

    // Divider between the two text rows.
    g.setColour (ink().withAlpha (0.16f));
    g.fillRect (juce::Rectangle<float> (x + 10.0f, y + 37.0f, w - 20.0f, 1.2f));

    // Row 2: bank, formula, voice count and edited flag.
    g.setColour (ink().withAlpha (0.85f));
    g.setFont (LeDigitLookAndFeel::font (13.0f, FontWeight::semibold));
    g.drawText (state.bank, juce::Rectangle<float> (x + 10.0f, y + 40.0f, 130.0f, 20.0f),
                juce::Justification::centredLeft, true);

    g.setColour (ink());
    g.setFont (LeDigitLookAndFeel::font (17.0f, FontWeight::medium));
    g.drawText (state.formula, juce::Rectangle<float> (x + 136.0f, y + 38.0f, 204.0f, 23.0f),
                juce::Justification::centredLeft, true);

    g.setFont (LeDigitLookAndFeel::font (13.0f, FontWeight::medium));
    g.setColour (ink().withAlpha (0.85f));
    g.drawText ("VOICES " + juce::String (state.voices).paddedLeft ('0', 2),
                juce::Rectangle<float> (x + 338.0f, y + 41.0f, 78.0f, 19.0f),
                juce::Justification::centredRight, true);

    const auto pill = juce::Rectangle<float> (x + w - 68.0f, y + 39.0f, 58.0f, 21.0f);
    g.setColour (ink().withAlpha (state.edited ? 0.92f : 0.14f));
    if (state.edited)
        g.fillRoundedRectangle (pill, 4.0f);
    else
        g.drawRoundedRectangle (pill, 4.0f, 1.0f);

    g.setColour (state.edited ? juce::Colour (0xfff4bd55) : ink().withAlpha (0.85f));
    g.setFont (LeDigitLookAndFeel::font (13.0f, FontWeight::semibold));
    g.drawText (state.edited ? "EDIT" : "PRESET", pill.toNearestInt(), juce::Justification::centred, false);

    // Glass reflection.
    g.setColour (juce::Colours::white.withAlpha (0.10f));
    juce::Path glint;
    glint.addRoundedRectangle (screen.getX() + 1.0f, screen.getY() + 1.0f,
                                screen.getWidth() - 2.0f, screen.getHeight() * 0.26f, 3.0f);
    g.fillPath (glint);

    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.drawRoundedRectangle (screen, 4.0f, 1.1f);
}

//==============================================================================
RoutingDiagram::RoutingDiagram()
{
    setInterceptsMouseClicks (false, false);
}

void RoutingDiagram::setAlgorithm (int algorithmIndex)
{
    algorithmIndex = juce::jlimit (0, 7, algorithmIndex);
    if (algorithm == algorithmIndex)
        return;

    algorithm = algorithmIndex;
    repaint();
}

void RoutingDiagram::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();
    drawRecessedPanel (g, bounds, 6.0f);

    const auto clipRect = bounds.reduced (2.0f);
    g.setColour (juce::Colour (0xffa39c8d).withAlpha (0.75f));
    g.setFont (LeDigitLookAndFeel::font (12.0f, FontWeight::semibold));
    g.drawText ("SIGNAL FLOW", juce::Rectangle<float> (clipRect.getX() + 10.0f, clipRect.getY() + 6.0f,
                                                        130.0f, 15.0f),
                juce::Justification::centredLeft, false);

    g.setColour (juce::Colour (0xff7c766a).withAlpha (0.75f));
    g.setFont (LeDigitLookAndFeel::font (12.0f, FontWeight::medium));
    g.drawText ("4-OP FM", juce::Rectangle<float> (clipRect.getRight() - 86.0f, clipRect.getY() + 6.0f,
                                                    76.0f, 15.0f),
                juce::Justification::centredRight, false);

    const auto& info = algorithms()[static_cast<size_t> (algorithm)];
    const auto radius = algorithm == 7 ? 11.5f : 14.0f;

    std::array<juce::Point<float>, 4> nodes {};
    std::array<std::array<int, 2>, 4> edges {};
    std::array<bool, 4> hasEdge {};
    int edgeCount = 0;

    auto node = [radius] (float x, float y) { return juce::Point<float> (x, y + radius); };
    auto addEdge = [&] (int from, int to)
    {
        edges[static_cast<size_t> (edgeCount)] = { from, to };
        hasEdge[static_cast<size_t> (edgeCount)] = true;
        ++edgeCount;
    };

    switch (algorithm)
    {
        case 0:
        case 1:
            nodes = { node (142.0f, 28.0f), node (216.0f, 28.0f),
                      node (142.0f, 78.0f), node (216.0f, 78.0f) };
            addEdge (0, 1);
            addEdge (2, 3);
            break;
        case 2:
            nodes = { node (204.0f, 20.0f), node (78.0f, 72.0f),
                      node (142.0f, 72.0f), node (208.0f, 72.0f) };
            addEdge (1, 2);
            addEdge (2, 3);
            break;
        case 3:
            nodes = { node (82.0f, 26.0f), node (146.0f, 26.0f),
                      node (146.0f, 76.0f), node (216.0f, 51.0f) };
            addEdge (0, 1);
            addEdge (1, 3);
            addEdge (2, 3);
            break;
        case 4:
            nodes = { node (84.0f, 24.0f), node (84.0f, 55.0f),
                      node (84.0f, 86.0f), node (214.0f, 55.0f) };
            addEdge (0, 3);
            addEdge (1, 3);
            addEdge (2, 3);
            break;
        case 5:
            nodes = { node (202.0f, 18.0f), node (96.0f, 51.0f),
                      node (202.0f, 51.0f), node (202.0f, 84.0f) };
            addEdge (1, 2);
            break;
        case 6:
            nodes = { node (200.0f, 20.0f), node (92.0f, 52.0f),
                      node (200.0f, 52.0f), node (200.0f, 84.0f) };
            addEdge (1, 2);
            addEdge (1, 3);
            break;
        default:
            nodes = { node (214.0f, 22.5f), node (214.0f, 50.5f),
                      node (214.0f, 78.5f), node (214.0f, 106.5f) };
            break;
    }

    const auto xOffset = clipRect.getX();
    const auto yOffset = clipRect.getY();
    for (auto& point : nodes)
        point = point.translated (xOffset, yOffset);

    const auto edgeColour = juce::Colour (0xffcfa45d);
    for (int index = 0; index < edgeCount; ++index)
    {
        const auto& edge = edges[static_cast<size_t> (index)];
        drawEdge (g, nodes[static_cast<size_t> (edge[0])], nodes[static_cast<size_t> (edge[1])],
                  radius, edgeColour.withAlpha (0.9f));
    }

    // Summing bus and output arrow.
    constexpr float busX = 270.0f;
    float minCarrierY = 10000.0f;
    float maxCarrierY = -10000.0f;
    float sumY = 0.0f;
    int carrierCount = 0;

    for (int index = 0; index < 4; ++index)
    {
        if ((info.roles[static_cast<size_t> (index)] & roleCarrier) == 0)
            continue;

        const auto centre = nodes[static_cast<size_t> (index)];
        g.setColour (edgeColour.withAlpha (0.9f));
        g.drawLine (centre.x + radius + 1.5f, centre.y, xOffset + busX, centre.y, 1.7f);
        minCarrierY = juce::jmin (minCarrierY, centre.y);
        maxCarrierY = juce::jmax (maxCarrierY, centre.y);
        sumY += centre.y;
        ++carrierCount;
    }

    if (carrierCount > 0)
    {
        g.setColour (edgeColour.withAlpha (0.9f));
        g.drawLine (xOffset + busX, minCarrierY, xOffset + busX, maxCarrierY, 1.7f);

        const auto outY = (minCarrierY + maxCarrierY) * 0.5f;
        const juce::Point<float> outStart { xOffset + busX, outY };
        const juce::Point<float> outTip { xOffset + busX + 15.0f, outY };
        g.drawLine ({ outStart, outTip }, 1.7f);
        drawArrowHead (g, outTip, { 1.0f, 0.0f }, 6.0f, edgeColour);
        g.setColour (juce::Colour (0xffb9a98a));
        g.setFont (LeDigitLookAndFeel::font (11.0f, FontWeight::semibold));
        g.drawText ("OUT", juce::Rectangle<float> (outTip.x + 1.0f, outY - 7.0f, 28.0f, 14.0f),
                    juce::Justification::centredLeft, false);
    }

    // Feedback loop on the designated operator.
    for (int index = 0; index < 4; ++index)
    {
        if ((info.roles[static_cast<size_t> (index)] & roleFeedback) == 0)
            continue;

        const auto centre = nodes[static_cast<size_t> (index)];
        const auto loopRadius = radius + 5.5f;
        juce::Path loop;
        loop.addCentredArc (centre.x, centre.y, loopRadius, loopRadius, 0.0f,
                            -juce::MathConstants<float>::pi * 0.92f,
                            -juce::MathConstants<float>::pi * 0.08f, true);
        g.setColour (amber().withAlpha (0.9f));
        g.strokePath (loop, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));
        const auto tip = centre.getPointOnCircumference (loopRadius, -juce::MathConstants<float>::pi * 0.08f);
        const auto tangent = juce::Point<float> (std::cos (-juce::MathConstants<float>::pi * 0.58f),
                                                  std::sin (-juce::MathConstants<float>::pi * 0.58f));
        drawArrowHead (g, tip, tangent, 5.5f, amber().withAlpha (0.95f));
    }

    // Operator nodes.
    for (size_t index = 0; index < nodes.size(); ++index)
    {
        const auto centre = nodes[index];
        const auto role = info.roles[index];
        const auto isCarrier = (role & roleCarrier) != 0;
        const auto isFeedback = (role & roleFeedback) != 0;
        const auto body = juce::Rectangle<float> (radius * 2.0f, radius * 2.0f).withCentre (centre);

        g.setColour (juce::Colours::black.withAlpha (0.65f));
        g.fillEllipse (body.expanded (1.8f).translated (0.8f, 1.7f));

        fillEllipseGradient (g, body, isCarrier ? juce::Colour (0xff4a4237) : juce::Colour (0xff3a3e40),
                             juce::Colour (0xff161819));
        g.setColour (isFeedback ? amber() : (isCarrier ? juce::Colour (0xffd6a04a) : juce::Colour (0xff8a8f90)));
        g.drawEllipse (body, 1.3f);
        g.setColour (juce::Colours::white.withAlpha (0.10f));
        g.drawEllipse (body.reduced (2.0f), 0.6f);

        g.setColour (isCarrier ? ivory() : juce::Colour (0xffc9c6bc));
        g.setFont (LeDigitLookAndFeel::font (radius * 1.25f, FontWeight::semibold));
        g.drawText (juce::String (static_cast<int> (index) + 1), body.toNearestInt(),
                    juce::Justification::centred, false);
    }
}

//==============================================================================
EnvelopeView::EnvelopeView()
{
    setInterceptsMouseClicks (false, false);
}

void EnvelopeView::setShape (float attackMs, float decayMs, float sustain, float releaseMs)
{
    const auto changed = std::abs (attack - attackMs) > 0.01f
                         || std::abs (decay - decayMs) > 0.01f
                         || std::abs (sustainLevel - sustain) > 0.0005f
                         || std::abs (release - releaseMs) > 0.01f;

    if (! changed)
        return;

    attack = attackMs;
    decay = decayMs;
    sustainLevel = juce::jlimit (0.0f, 1.0f, sustain);
    release = releaseMs;
    repaint();
}

void EnvelopeView::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();

    // Small inset backlit screen.
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillRoundedRectangle (bounds.expanded (2.0f).translated (0.0f, 2.0f), 7.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff313436), bounds.getTopLeft(),
                                              juce::Colour (0xff161819), bounds.getBottomLeft(), false));
    g.fillRoundedRectangle (bounds, 6.0f);
    g.setColour (juce::Colours::black.withAlpha (0.9f));
    g.drawRoundedRectangle (bounds, 6.0f, 1.2f);
    g.setColour (juce::Colours::white.withAlpha (0.08f));
    g.drawRoundedRectangle (bounds.reduced (1.2f), 5.0f, 0.8f);

    const auto screen = bounds.reduced (6.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff15120b), screen.getTopLeft(),
                                              juce::Colour (0xff201b0e), screen.getTopLeft().translated (0.0f, screen.getHeight()), false));
    g.fillRoundedRectangle (screen, 4.0f);
    g.setColour (juce::Colours::black.withAlpha (0.8f));
    g.drawRoundedRectangle (screen, 4.0f, 1.0f);

    const auto graph = screen.reduced (8.0f, 9.0f);
    if (graph.getWidth() < 8.0f || graph.getHeight() < 8.0f)
        return;

    // Faint grid.
    g.setColour (amber().withAlpha (0.09f));
    for (int line = 0; line < 3; ++line)
    {
        const auto y = graph.getY() + graph.getHeight() * static_cast<float> (line) / 2.0f;
        g.drawLine ({ graph.getX(), y, graph.getRight(), y }, 0.7f);
    }

    auto logNorm = [] (float ms)
    {
        return juce::jlimit (0.0f, 1.0f, std::log (juce::jmax (0.5f, ms) / 0.5f) / std::log (8000.0f / 0.5f));
    };

    auto attackWidth = 0.15f + 0.15f * logNorm (attack);
    auto decayWidth = 0.22f + 0.12f * logNorm (decay);
    constexpr auto holdWidth = 0.17f;
    auto releaseWidth = 0.17f + 0.17f * logNorm (release);
    const auto total = attackWidth + decayWidth + holdWidth + releaseWidth;
    attackWidth /= total;
    decayWidth /= total;
    releaseWidth /= total;
    const auto holdNorm = holdWidth / total;

    const auto left = graph.getX();
    const auto right = graph.getRight();
    const auto width = graph.getWidth();
    const auto baseY = graph.getBottom();
    const auto peakY = graph.getY();

    const auto x1 = left + width * attackWidth;
    const auto x2 = x1 + width * decayWidth;
    const auto x3 = x2 + width * holdNorm;
    const auto sustainY = baseY - (baseY - peakY) * sustainLevel;

    // Segment separators.
    g.setColour (amber().withAlpha (0.14f));
    for (const auto x : { x1, x2, x3 })
        g.drawLine ({ x, peakY, x, baseY }, 0.7f);

    juce::Path curve;
    curve.startNewSubPath (left, baseY);
    curve.lineTo (x1, peakY);
    curve.lineTo (x2, sustainY);
    curve.lineTo (x3, sustainY);
    curve.lineTo (right, baseY);

    juce::Path filled = curve;
    filled.closeSubPath();

    g.setGradientFill (juce::ColourGradient (amber().withAlpha (0.34f), 0.0f, peakY,
                                              amber().withAlpha (0.02f), 0.0f, baseY, false));
    g.fillPath (filled);

    g.setColour (amber().withAlpha (0.25f));
    g.strokePath (curve, juce::PathStrokeType (4.0f, juce::PathStrokeType::curved,
                                               juce::PathStrokeType::rounded));
    g.setColour (amber());
    g.strokePath (curve, juce::PathStrokeType (1.8f, juce::PathStrokeType::curved,
                                               juce::PathStrokeType::rounded));

    // Endpoints and sustain marker dots.
    g.setColour (amber().brighter (0.3f));
    for (const auto& point : { juce::Point<float> (x1, peakY), juce::Point<float> (x2, sustainY),
                               juce::Point<float> (x3, sustainY) })
        g.fillEllipse (juce::Rectangle<float> (3.6f, 3.6f).withCentre (point));
}

//==============================================================================
RackButton::RackButton (Style buttonStyle, const juce::String& buttonText)
    : juce::Button (buttonText), style (buttonStyle)
{
    setButtonText (buttonText);
}

void RackButton::setContent (const juce::String& code, const juce::String& title)
{
    if (codeText == code && titleText == title)
        return;

    codeText = code;
    titleText = title;
    repaint();
}

void RackButton::setActive (bool shouldBeActive)
{
    if (active == shouldBeActive)
        return;

    active = shouldBeActive;
    repaint();
}

void RackButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    auto bounds = getLocalBounds().toFloat().reduced (1.5f);

    const auto drawBody = [&] (juce::Colour top, juce::Colour bottom, juce::Colour border,
                               float radius, bool shadow)
    {
        if (shadow)
        {
            g.setColour (juce::Colours::black.withAlpha (0.55f));
            g.fillRoundedRectangle (bounds.expanded (1.5f).translated (0.0f, 2.5f), radius + 1.5f);
        }

        g.setGradientFill (juce::ColourGradient (top, bounds.getTopLeft(), bottom,
                                                  bounds.getBottomLeft(), false));
        g.fillRoundedRectangle (bounds, radius);
        g.setColour (border);
        g.drawRoundedRectangle (bounds, radius, 1.0f);
        g.setColour (juce::Colours::white.withAlpha (0.10f));
        g.drawRoundedRectangle (bounds.reduced (1.3f), juce::jmax (1.0f, radius - 1.0f), 0.7f);
    };

    if (style == Style::bank)
    {
        if (active)
        {
            const auto top = down ? amberDeep().darker (0.2f) : amber().brighter (highlighted ? 0.22f : 0.10f);
            const auto bottom = down ? amberDeep().darker (0.35f) : amberDeep();
            drawBody (top, bottom, amber().brighter (0.25f), 7.0f, true);
            g.setColour (ink());
            g.setFont (buttonFont (26.0f, FontWeight::semibold));
            g.drawText (getButtonText(), getLocalBounds().reduced (0, 1), juce::Justification::centred, false);
        }
        else
        {
            const auto top = highlighted ? juce::Colour (0xff494d4e) : juce::Colour (0xff383c3e);
            const auto bottom = down ? juce::Colour (0xff151718) : juce::Colour (0xff1b1e20);
            drawBody (top, bottom, highlighted ? amber().withAlpha (0.75f) : juce::Colour (0xff625d54),
                      7.0f, true);
            g.setColour (highlighted ? ivory() : juce::Colour (0xffc5c0b2));
            g.setFont (buttonFont (26.0f, FontWeight::semibold));
            g.drawText (getButtonText(), getLocalBounds().reduced (0, 1), juce::Justification::centred, false);
        }
        return;
    }

    if (style == Style::program)
    {
        if (active)
        {
            const auto top = down ? amberDeep().darker (0.15f) : amber().brighter (highlighted ? 0.20f : 0.08f);
            const auto bottom = down ? amberDeep().darker (0.30f) : amberDeep();
            drawBody (top, bottom, amber().brighter (0.30f), 7.0f, true);

            // Left status bar and slot badge.
            g.setColour (ink().withAlpha (0.80f));
            g.fillRoundedRectangle (bounds.getX() + 8.0f, bounds.getY() + 7.0f, 42.0f, bounds.getHeight() - 14.0f, 4.0f);

            g.setColour (juce::Colour (0xfff6c96e));
            g.setFont (buttonFont (18.0f, FontWeight::semibold));
            g.drawText (codeText, juce::Rectangle<float> (bounds.getX() + 8.0f, bounds.getY() + 6.0f, 42.0f, bounds.getHeight() - 12.0f),
                        juce::Justification::centred, false);

            g.setColour (ink());
            g.setFont (buttonFont (22.0f, FontWeight::semibold));
            g.drawText (titleText, juce::Rectangle<float> (bounds.getX() + 59.0f, bounds.getY(), bounds.getWidth() - 68.0f, bounds.getHeight()),
                        juce::Justification::centredLeft, true);
        }
        else
        {
            const auto top = highlighted ? juce::Colour (0xff3f4344) : juce::Colour (0xff2d3032);
            const auto bottom = down ? juce::Colour (0xff141617) : juce::Colour (0xff1a1c1e);
            drawBody (top, bottom, highlighted ? amber().withAlpha (0.72f) : juce::Colour (0xff4e4a43),
                      7.0f, true);

            g.setColour (juce::Colour (0xff141617));
            g.fillRoundedRectangle (bounds.getX() + 8.0f, bounds.getY() + 7.0f, 42.0f, bounds.getHeight() - 14.0f, 4.0f);
            g.setColour (amber().withAlpha (0.9f));
            g.drawRoundedRectangle (bounds.getX() + 8.0f, bounds.getY() + 7.0f, 42.0f, bounds.getHeight() - 14.0f, 4.0f, 0.8f);
            g.setColour (amber());
            g.setFont (buttonFont (18.0f, FontWeight::semibold));
            g.drawText (codeText, juce::Rectangle<float> (bounds.getX() + 8.0f, bounds.getY() + 6.0f, 42.0f, bounds.getHeight() - 12.0f),
                        juce::Justification::centred, false);

            g.setColour (highlighted ? ivory() : juce::Colour (0xffd2cdc0));
            g.setFont (buttonFont (22.0f, FontWeight::medium));
            g.drawText (titleText, juce::Rectangle<float> (bounds.getX() + 59.0f, bounds.getY(), bounds.getWidth() - 68.0f, bounds.getHeight()),
                        juce::Justification::centredLeft, true);
        }
        return;
    }

    // Navigation button.
    const auto top = highlighted ? juce::Colour (0xff45494a) : juce::Colour (0xff303436);
    const auto bottom = down ? juce::Colour (0xff131516) : juce::Colour (0xff181a1c);
    drawBody (top, bottom, highlighted ? amber().withAlpha (0.75f) : juce::Colour (0xff5d584f), 7.0f, true);

    g.setColour (highlighted ? ivory() : juce::Colour (0xffd2cdc0));
    g.setFont (buttonFont (22.0f, FontWeight::semibold));
    g.drawText (getButtonText(), getLocalBounds(), juce::Justification::centred, false);

    const auto isPrevious = getButtonText().startsWithIgnoreCase ("PREV");
    const auto cy = bounds.getCentreY();
    const auto direction = isPrevious ? -1.0f : 1.0f;
    const auto arrowX = bounds.getCentreX() + direction * (getButtonText().length() > 3 ? 39.0f : 26.0f);
    juce::Path arrow;
    arrow.addTriangle (arrowX + direction * 5.0f, cy,
                       arrowX - direction * 4.0f, cy - 5.0f,
                       arrowX - direction * 4.0f, cy + 5.0f);
    g.setColour (amber());
    g.fillPath (arrow);
}

//==============================================================================
PowerButton::PowerButton()
    : juce::Button ("Power")
{
    setClickingTogglesState (true);
    setToggleState (true, juce::dontSendNotification);
    setTooltip ("Front-panel power switch. Off mutes the output and ignores MIDI.");
}

void PowerButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    const auto bounds = getLocalBounds().toFloat().reduced (2.0f);
    const auto on = getToggleState();

    g.setColour (juce::Colours::black.withAlpha (0.6f));
    g.fillRoundedRectangle (bounds.expanded (2.0f).translated (0.0f, 3.0f), 9.0f);

    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff5e605c), bounds.getTopLeft(),
                                              juce::Colour (0xff131516), bounds.getBottomLeft(), false));
    g.fillRoundedRectangle (bounds, 8.0f);
    g.setColour (juce::Colours::black.withAlpha (0.85f));
    g.drawRoundedRectangle (bounds, 8.0f, 1.1f);

    auto face = bounds.reduced (4.0f);
    if (down)
        face.translate (0.0f, 1.2f);

    const auto top = down ? juce::Colour (0xff1c1e1e)
                          : (on ? (highlighted ? juce::Colour (0xff4a3d2a) : juce::Colour (0xff3b3225))
                                : (highlighted ? juce::Colour (0xff3c4041) : juce::Colour (0xff303334)));
    const auto bottom = down ? juce::Colour (0xff101112) : juce::Colour (0xff151718);
    g.setGradientFill (juce::ColourGradient (top, face.getTopLeft(), bottom, face.getBottomLeft(), false));
    g.fillRoundedRectangle (face, 5.0f);
    g.setColour (on ? amber().withAlpha (0.55f) : juce::Colour (0xff5c5e5b));
    g.drawRoundedRectangle (face, 5.0f, 1.0f);

    const auto centre = face.getCentre();
    const auto symbolRadius = face.getWidth() * 0.22f;
    const auto symbolColour = on ? amber().brighter (0.12f) : juce::Colour (0xff777a76);

    if (on)
    {
        for (int halo = 4; halo >= 1; --halo)
        {
            g.setColour (amber().withAlpha (0.035f * (5 - halo)));
            g.fillEllipse (juce::Rectangle<float> (symbolRadius * 3.4f, symbolRadius * 3.4f).withCentre (centre));
        }
    }

    juce::Path symbol;
    const auto startAngle = -juce::MathConstants<float>::halfPi + 0.55f;
    const auto endAngle = -juce::MathConstants<float>::halfPi + juce::MathConstants<float>::twoPi - 0.55f;
    symbol.addCentredArc (centre.x, centre.y, symbolRadius, symbolRadius, 0.0f,
                          startAngle, endAngle, true);
    symbol.startNewSubPath (centre.x, centre.y - symbolRadius * 1.10f);
    symbol.lineTo (centre.x, centre.y - symbolRadius * 0.05f);
    g.setColour (symbolColour);
    g.strokePath (symbol, juce::PathStrokeType (2.6f, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

    if (highlighted)
    {
        g.setColour (amber().withAlpha (0.35f));
        g.drawRoundedRectangle (bounds.expanded (0.8f), 9.0f, 1.0f);
    }
}
} // namespace ledigit::ui
