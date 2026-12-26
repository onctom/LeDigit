#pragma once

#include "PluginProcessor.h"
#include "ui/Controls.h"
#include "ui/LeDigitLookAndFeel.h"

#include <juce_audio_processors/juce_audio_processors.h>

namespace ledigit
{
class LeDigitPanel final : public juce::Component, private juce::Timer
{
public:
    static constexpr int designWidth = ui::layout::designWidth;
    static constexpr int designHeight = ui::layout::designHeight;

    explicit LeDigitPanel (LeDigitAudioProcessor&);
    ~LeDigitPanel() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    LeDigitAudioProcessor& processor;
    ui::LeDigitLookAndFeel lookAndFeel;
    juce::TooltipWindow tooltipWindow;

    ui::MetalBackground background;
    ui::BrandMark brandMark;
    ui::BrandMark smallBrandMark;
    ui::LcdDisplay lcd;
    ui::RoutingDiagram routing;
    ui::LedIndicator powerLed { juce::Colour (0xffff9b2f) };
    ui::LedIndicator signalLed { juce::Colour (0xff4fd4e8) };
    ui::PowerButton powerButton;

    std::array<std::unique_ptr<ui::RackButton>, numBanks> bankButtons;
    std::array<std::unique_ptr<ui::RackButton>, programsPerBank> programButtons;
    std::unique_ptr<ui::RackButton> previousButton;
    std::unique_ptr<ui::RackButton> nextButton;

    juce::Slider algorithmSlider;
    juce::Slider feedbackSlider;
    juce::Slider chorusSlider;
    juce::Slider echoSlider;
    juce::Slider reverbSlider;
    juce::Slider masterSlider;

    std::unique_ptr<SliderAttachment> algorithmAttachment;
    std::unique_ptr<SliderAttachment> feedbackAttachment;
    std::unique_ptr<SliderAttachment> chorusAttachment;
    std::unique_ptr<SliderAttachment> echoAttachment;
    std::unique_ptr<SliderAttachment> reverbAttachment;
    std::unique_ptr<SliderAttachment> masterAttachment;

    std::array<std::array<juce::Slider, numOpParams>, numOperators> operatorSliders;
    std::array<std::array<std::unique_ptr<SliderAttachment>, numOpParams>, numOperators> operatorAttachments;
    std::array<std::array<juce::Label, numOpParams>, numOperators> operatorValueLabels;
    std::array<juce::Label, numOperators> operatorRoleLabels;
    std::array<ui::EnvelopeView, numOperators> envelopeViews;

    juce::Label bankNameLabel;
    juce::Label algorithmValueLabel;
    juce::Label feedbackValueLabel;
    juce::Label chorusValueLabel;
    juce::Label echoValueLabel;
    juce::Label reverbValueLabel;
    juce::Label masterValueLabel;
    juce::Label engineStatusLabel;

    std::vector<std::unique_ptr<juce::Label>> staticLabels;
    int displayedBank = -1;
    float signalDisplay = 0.0f;

    juce::Label* addStaticLabel (const juce::String& text, juce::Rectangle<int> bounds,
                                 float size = 16.0f,
                                 juce::Justification justification = juce::Justification::centred,
                                 ui::FontWeight weight = ui::FontWeight::medium,
                                 juce::Colour colour = juce::Colour (0xffd8d2c3),
                                 float kerning = 0.0f);
    void configureDynamicLabel (juce::Label&, float size, juce::Justification,
                                ui::FontWeight, juce::Colour);
    void setupRotary (juce::Slider&, const juce::String& parameterID, const juce::String& kind,
                      std::unique_ptr<SliderAttachment>& attachment);
    void setupOperatorKnobs();
    void updateDisplay();
    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LeDigitPanel)
};

class LeDigitAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit LeDigitAudioProcessorEditor (LeDigitAudioProcessor&);
    ~LeDigitAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    LeDigitPanel panel;
    juce::ComponentBoundsConstrainer constrainer;
    juce::ResizableCornerComponent resizer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LeDigitAudioProcessorEditor)
};
} // namespace ledigit
