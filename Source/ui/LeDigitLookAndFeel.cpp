#include "LeDigitLookAndFeel.h"

#include <LeDigitAssets.h>

#include <cmath>

namespace ledigit::ui
{
namespace
{
juce::Typeface::Ptr loadTypeface (const void* data, size_t size)
{
    return juce::Typeface::createSystemTypefaceFor (data, size);
}

juce::Colour ivory() { return juce::Colour (0xffe7e1d0); }
juce::Colour amber() { return juce::Colour (0xffefb14a); }

void fillEllipseGradient (juce::Graphics& g, juce::Rectangle<float> bounds,
                          juce::Colour start, juce::Colour end)
{
    g.setGradientFill (juce::ColourGradient (start, bounds.getTopLeft(), end,
                                              bounds.getBottomRight(), false));
    g.fillEllipse (bounds);
}

} // namespace

LeDigitLookAndFeel::LeDigitLookAndFeel()
{
    setColour (juce::Slider::rotarySliderFillColourId, amber());
    setColour (juce::Slider::thumbColourId, ivory());
    setColour (juce::Slider::trackColourId, juce::Colour (0xff9b7a47));
    setColour (juce::Label::textColourId, ivory());
    setColour (juce::ComboBox::textColourId, ivory());
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff141718));
    setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff5b5650));
    setColour (juce::ComboBox::arrowColourId, amber());
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff1c2021));
    setColour (juce::PopupMenu::textColourId, ivory());
    setColour (juce::PopupMenu::highlightedBackgroundColourId, juce::Colour (0xff7a4c18));
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
    setColour (juce::TooltipWindow::backgroundColourId, juce::Colour (0xf51a1d1e));
    setColour (juce::TooltipWindow::textColourId, ivory());
    setColour (juce::TooltipWindow::outlineColourId, juce::Colour (0xff6c655c));
}

juce::Font LeDigitLookAndFeel::font (float height, FontWeight weight)
{
    static const auto regular = loadTypeface (LeDigitAssets::BarlowCondensedRegular_ttf,
                                               LeDigitAssets::BarlowCondensedRegular_ttfSize);
    static const auto medium = loadTypeface (LeDigitAssets::BarlowCondensedMedium_ttf,
                                              LeDigitAssets::BarlowCondensedMedium_ttfSize);
    static const auto semibold = loadTypeface (LeDigitAssets::BarlowCondensedSemiBold_ttf,
                                                LeDigitAssets::BarlowCondensedSemiBold_ttfSize);

    const auto selected = weight == FontWeight::regular ? regular
                        : weight == FontWeight::semibold ? semibold : medium;
    return juce::Font (juce::FontOptions (selected).withHeight (height));
}

void LeDigitLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                           float sliderPos, float rotaryStartAngle,
                                           float rotaryEndAngle, juce::Slider& slider)
{
    const auto area = juce::Rectangle<float> (static_cast<float> (x), static_cast<float> (y),
                                               static_cast<float> (width), static_cast<float> (height));
    const auto centre = area.getCentre();
    const auto radius = juce::jmin (area.getWidth(), area.getHeight()) * 0.5f;
    const auto kind = slider.getProperties() ["kind"].toString();
    const auto discrete = kind == "algorithm";
    const auto tickCount = discrete ? 8 : 25;
    const auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    g.setOpacity (slider.isEnabled() ? 1.0f : 0.4f);

    // Calibration ticks around the knob skirt.
    for (int tick = 0; tick <= tickCount; ++tick)
    {
        const auto proportion = static_cast<float> (tick) / static_cast<float> (tickCount);
        const auto tickAngle = rotaryStartAngle + proportion * (rotaryEndAngle - rotaryStartAngle);
        const auto major = discrete || tick % 5 == 0;
        const auto inner = centre.getPointOnCircumference (radius * (major ? 0.87f : 0.92f), tickAngle);
        const auto outer = centre.getPointOnCircumference (radius * 0.985f, tickAngle);
        g.setColour (juce::Colours::black.withAlpha (0.75f));
        g.drawLine ({ inner, outer }, major ? 1.6f : 0.85f);
        g.setColour (juce::Colour (0xffaba494).withAlpha (major ? 0.62f : 0.34f));
        g.drawLine ({ inner.translated (0.0f, 0.8f), outer.translated (0.0f, 0.8f) },
                    major ? 1.05f : 0.55f);
    }

    // Illuminated arc from the start of travel to the current value.
    if (sliderPos > 0.004f)
    {
        juce::Path arc;
        arc.addCentredArc (centre.x, centre.y, radius * 0.815f, radius * 0.815f, 0.0f,
                           rotaryStartAngle, angle, true);
        g.setColour (amber().withAlpha (0.16f));
        g.strokePath (arc, juce::PathStrokeType (4.8f, juce::PathStrokeType::curved,
                                                  juce::PathStrokeType::rounded));
        g.setColour (amber().withAlpha (0.92f));
        g.strokePath (arc, juce::PathStrokeType (2.1f, juce::PathStrokeType::curved,
                                                  juce::PathStrokeType::rounded));
    }

    const auto bodyRadius = radius * 0.66f;
    const auto body = juce::Rectangle<float> (bodyRadius * 2.0f, bodyRadius * 2.0f).withCentre (centre);

    // Physical shadow under the knob assembly.
    for (int shadow = 5; shadow >= 1; --shadow)
    {
        const auto expansion = static_cast<float> (shadow) * 1.1f;
        g.setColour (juce::Colours::black.withAlpha (0.05f + 0.026f * (5 - shadow)));
        g.fillEllipse (body.expanded (expansion).translated (1.8f + shadow * 0.4f,
                                                              3.6f + shadow * 0.7f));
    }

    const auto bezel = body.expanded (radius * 0.075f);
    fillEllipseGradient (g, bezel, juce::Colour (0xff9a9283), juce::Colour (0xff070809));
    g.setColour (juce::Colours::black.withAlpha (0.88f));
    g.drawEllipse (bezel, 1.1f);

    fillEllipseGradient (g, body, juce::Colour (0xff515251), juce::Colour (0xff0e1011));

    // Knurled edge.
    for (int segment = 0; segment < 72; ++segment)
    {
        const auto a = static_cast<float> (segment) * juce::MathConstants<float>::twoPi / 72.0f;
        const auto p1 = centre.getPointOnCircumference (bodyRadius * 0.87f, a);
        const auto p2 = centre.getPointOnCircumference (bodyRadius * 0.995f, a);
        const auto light = std::sin (a - 0.65f) > 0.0f;
        g.setColour (light ? juce::Colours::white.withAlpha (0.115f)
                           : juce::Colours::black.withAlpha (0.34f));
        g.drawLine ({ p1, p2 }, 0.85f);
    }

    // Turned top face with a warm rim highlight.
    auto top = body.reduced (bodyRadius * 0.14f);
    fillEllipseGradient (g, top, juce::Colour (0xff3f4142), juce::Colour (0xff151718));
    g.setColour (amber().withAlpha (0.18f));
    g.drawEllipse (top.reduced (0.8f), 0.8f);
    g.setColour (juce::Colours::white.withAlpha (0.08f));
    g.drawEllipse (top.reduced (2.3f), 0.6f);

    // Rotating pointer line.
    const auto pointerStart = centre.getPointOnCircumference (bodyRadius * 0.22f, angle);
    const auto pointerEnd = centre.getPointOnCircumference (bodyRadius * 0.86f, angle);
    g.setColour (juce::Colours::black.withAlpha (0.82f));
    g.drawLine ({ pointerStart.translated (1.2f, 1.7f), pointerEnd.translated (1.2f, 1.7f) },
                 juce::jmax (2.2f, radius * 0.06f));
    g.setColour (amber().interpolatedWith (ivory(), 0.25f));
    g.drawLine ({ pointerStart, pointerEnd }, juce::jmax (1.6f, radius * 0.043f));

    // Machined centre cap.
    const auto capRadius = bodyRadius * 0.38f;
    const auto cap = juce::Rectangle<float> (capRadius * 2.0f, capRadius * 2.0f).withCentre (centre);
    g.setColour (juce::Colours::black.withAlpha (0.5f));
    g.fillEllipse (cap.translated (0.8f, 1.8f));
    juce::ColourGradient capGradient (juce::Colour (0xff6a6b66), cap.getTopLeft(),
                                      juce::Colour (0xff232627), cap.getBottomRight(), false);
    capGradient.addColour (0.42, juce::Colour (0xff444746));
    g.setGradientFill (capGradient);
    g.fillEllipse (cap);
    g.setColour (juce::Colours::black.withAlpha (0.62f));
    g.drawEllipse (cap, 0.8f);
    g.setColour (juce::Colours::white.withAlpha (0.18f));
    g.drawEllipse (cap.reduced (1.1f), 0.6f);
    g.setColour (amber().withAlpha (0.55f));
    g.fillEllipse (juce::Rectangle<float> (2.6f, 2.6f).withCentre (centre));

    if (slider.isMouseOverOrDragging())
    {
        g.setColour (amber().withAlpha (0.22f));
        g.drawEllipse (bezel.expanded (1.6f), 1.0f);
    }

    g.setOpacity (1.0f);
}

void LeDigitLookAndFeel::drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height,
                                           float sliderPos, float, float,
                                           juce::Slider::SliderStyle, juce::Slider&)
{
    const auto track = juce::Rectangle<float> (static_cast<float> (x),
                                                static_cast<float> (y) + height * 0.5f - 3.0f,
                                                static_cast<float> (width), 6.0f);
    g.setColour (juce::Colours::black.withAlpha (0.8f));
    g.fillRoundedRectangle (track, 3.0f);
    g.setColour (juce::Colour (0xff6b665e));
    g.drawRoundedRectangle (track, 3.0f, 0.7f);

    const auto fill = track.withRight (sliderPos).reduced (1.5f);
    g.setColour (amber());
    g.fillRoundedRectangle (fill, 1.5f);

    const auto thumb = juce::Rectangle<float> (18.0f, 18.0f).withCentre ({ sliderPos, track.getCentreY() });
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillEllipse (thumb.translated (1.0f, 2.0f));
    fillEllipseGradient (g, thumb, ivory(), juce::Colour (0xff1a1c1d));
    g.setColour (juce::Colours::black.withAlpha (0.7f));
    g.drawEllipse (thumb, 0.8f);
}

void LeDigitLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool,
                                       int, int, int, int, juce::ComboBox& box)
{
    const auto bounds = juce::Rectangle<float> (0.0f, 0.0f, static_cast<float> (width),
                                                 static_cast<float> (height)).reduced (0.5f);
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillRoundedRectangle (bounds.translated (0.0f, 1.0f), 3.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff272b2c), bounds.getTopLeft(),
                                              juce::Colour (0xff121516), bounds.getBottomRight(), false));
    g.fillRoundedRectangle (bounds, 3.0f);
    g.setColour (box.isEnabled() ? juce::Colour (0xff6d665d) : juce::Colour (0xff383c3a));
    g.drawRoundedRectangle (bounds, 3.0f, 0.8f);

    juce::Path arrow;
    const auto ax = width - 13.0f;
    const auto ay = height * 0.5f - 2.0f;
    arrow.addTriangle (ax - 3.0f, ay, ax + 3.0f, ay, ax, ay + 4.0f);
    g.setColour (amber());
    g.fillPath (arrow);
}

juce::Font LeDigitLookAndFeel::getComboBoxFont (juce::ComboBox&)
{
    return font (17.0f, FontWeight::medium);
}

void LeDigitLookAndFeel::positionComboBoxText (juce::ComboBox& box, juce::Label& label)
{
    label.setBounds (7, 1, box.getWidth() - 22, box.getHeight() - 2);
    label.setFont (getComboBoxFont (box));
    label.setJustificationType (juce::Justification::centredLeft);
}

void LeDigitLookAndFeel::drawPopupMenuBackground (juce::Graphics& g, int width, int height)
{
    g.fillAll (findColour (juce::PopupMenu::backgroundColourId));
    g.setColour (juce::Colour (0xff665f55));
    g.drawRect (0, 0, width, height, 1);
}

void LeDigitLookAndFeel::drawLabel (juce::Graphics& g, juce::Label& label)
{
    g.setFont (label.getFont());
    auto colour = label.findColour (juce::Label::textColourId);
    if (! label.isEnabled())
        colour = colour.withAlpha (0.4f);
    g.setColour (colour);
    g.drawFittedText (label.getText(), label.getLocalBounds(), label.getJustificationType(), 1);
}
} // namespace ledigit::ui
