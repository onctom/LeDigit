#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace ledigit::ui
{
enum class FontWeight { regular, medium, semibold };

/** Rack-hardware look and feel: knurled knobs, amber accents and engraved labels. */
class LeDigitLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    LeDigitLookAndFeel();

    static juce::Font font (float height, FontWeight weight = FontWeight::medium);

    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider&) override;
    void drawLinearSlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPos, float minSliderPos, float maxSliderPos,
                           juce::Slider::SliderStyle, juce::Slider&) override;
    void drawComboBox (juce::Graphics&, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    void drawPopupMenuBackground (juce::Graphics&, int width, int height) override;
    void drawLabel (juce::Graphics&, juce::Label&) override;
};
} // namespace ledigit::ui
