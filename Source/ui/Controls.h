#pragma once

#include "Layout.h"

#include <juce_gui_basics/juce_gui_basics.h>

namespace ledigit::ui
{
/** Procedurally brushed graphite rack chassis with engraved panels and screws. */
class MetalBackground final : public juce::Component
{
public:
    MetalBackground();
    void paint (juce::Graphics&) override;

    static void drawScrew (juce::Graphics&, juce::Point<float> centre, float radius,
                           float slotAngle = 0.0f);

private:
    juce::Image texture;
    void rebuildTexture();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MetalBackground)
};

/** oncTom brand artwork loaded from the embedded PNG asset. */
class BrandMark final : public juce::Component
{
public:
    BrandMark();
    void paint (juce::Graphics&) override;

private:
    juce::Image logo;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BrandMark)
};

/** Round panel lamp with a glass lens and an optional peak-driven glow. */
class LedIndicator final : public juce::Component
{
public:
    explicit LedIndicator (juce::Colour colour);

    void setLit (bool shouldBeLit);
    void setLevel (float normalisedLevel);
    bool isLit() const noexcept { return lit; }

    void paint (juce::Graphics&) override;

private:
    juce::Colour lampColour;
    bool lit = false;
    float level = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LedIndicator)
};

/** Illuminated amber program display. */
class LcdDisplay final : public juce::Component
{
public:
    struct State
    {
        juce::String slot;
        juce::String title;
        juce::String bank;
        juce::String algorithm;
        juce::String formula;
        int voices = 0;
        bool edited = false;
        bool powered = true;

        bool operator== (const State& other) const noexcept
        {
            return slot == other.slot && title == other.title && bank == other.bank
                   && algorithm == other.algorithm && formula == other.formula
                   && voices == other.voices && edited == other.edited
                   && powered == other.powered;
        }
    };

    LcdDisplay();
    void setState (const State& newState);
    void paint (juce::Graphics&) override;

private:
    State state;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LcdDisplay)
};

/** Draws the four-operator signal topology for the selected algorithm. */
class RoutingDiagram final : public juce::Component
{
public:
    RoutingDiagram();
    void setAlgorithm (int algorithmIndex);
    void paint (juce::Graphics&) override;

private:
    int algorithm = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RoutingDiagram)
};

/** Small backlit ADSR curve display set into each operator card. */
class EnvelopeView final : public juce::Component
{
public:
    EnvelopeView();
    void setShape (float attackMs, float decayMs, float sustain, float releaseMs);
    void paint (juce::Graphics&) override;

private:
    float attack = 10.0f;
    float decay = 500.0f;
    float sustainLevel = 0.4f;
    float release = 500.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EnvelopeView)
};

/** Hardware-style momentary/toggle button used for banks, programs and navigation. */
class RackButton final : public juce::Button
{
public:
    enum class Style { bank, program, nav };

    RackButton (Style buttonStyle, const juce::String& text = {});

    void setContent (const juce::String& code, const juce::String& title);
    void setActive (bool shouldBeActive);
    bool isActive() const noexcept { return active; }

    void paintButton (juce::Graphics&, bool highlighted, bool down) override;

private:
    Style style;
    juce::String codeText;
    juce::String titleText;
    bool active = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RackButton)
};

/** Chunky illuminated power switch with a drawn power symbol. */
class PowerButton final : public juce::Button
{
public:
    PowerButton();
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PowerButton)
};
} // namespace ledigit::ui
