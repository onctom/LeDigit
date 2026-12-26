#include "PluginEditor.h"

#include <cmath>
#include <cstdlib>

namespace ledigit
{
namespace
{
juce::String formatPercent (float value)
{
    return juce::String (juce::roundToInt (juce::jlimit (0.0f, 1.0f, value) * 100.0f)) + "%";
}

juce::String formatRatio (float value)
{
    return juce::String (value, value < 10.0f ? 2 : 1) + "x";
}

juce::String formatTime (float milliseconds)
{
    if (milliseconds >= 1000.0f)
        return juce::String (milliseconds / 1000.0f, 2) + " s";

    if (milliseconds >= 100.0f)
        return juce::String (juce::roundToInt (milliseconds)) + " ms";

    return juce::String (milliseconds, milliseconds < 10.0f ? 1 : 0) + " ms";
}

juce::String opValueText (const OperatorSettings& op, OpParam field)
{
    switch (field)
    {
        case OpParam::ratio:   return formatRatio (op.ratio);
        case OpParam::level:   return formatPercent (op.level);
        case OpParam::attack:  return formatTime (op.attackMs);
        case OpParam::decay:   return formatTime (op.decayMs);
        case OpParam::sustain: return formatPercent (op.sustain);
        case OpParam::release: return formatTime (op.releaseMs);
    }

    return {};
}

void setLabelText (juce::Label& label, const juce::String& text)
{
    if (label.getText() != text)
        label.setText (text, juce::dontSendNotification);
}

juce::Rectangle<int> effectCellBounds (int cellIndex)
{
    const auto start = ui::layout::stripX + 458
                       + juce::roundToInt (static_cast<float> (cellIndex) * 121.6f);
    return { start, 0, 122, 0 };
}
} // namespace

//==============================================================================
LeDigitPanel::LeDigitPanel (LeDigitAudioProcessor& p)
    : processor (p), tooltipWindow (this, 700)
{
    setSize (designWidth, designHeight);
    setLookAndFeel (&lookAndFeel);

    addAndMakeVisible (background);
    background.setBounds (0, 0, designWidth, designHeight);

    // ------------------------------------------------------------ Header
    addAndMakeVisible (brandMark);
    brandMark.setBounds (ui::layout::logoX, ui::layout::logoY, ui::layout::logoW, ui::layout::logoH);

    addStaticLabel ("LeDigit", { 138, 5, 310, 64 }, 60.0f, juce::Justification::centredLeft,
                    ui::FontWeight::semibold, juce::Colour (0xffebe4d2));
    addStaticLabel ("POLYPHONIC SOUND MODULE", { 143, 67, 340, 22 }, 18.0f,
                    juce::Justification::centredLeft, ui::FontWeight::medium,
                    juce::Colour (0xffd0b077), 0.10f);

    addAndMakeVisible (lcd);
    lcd.setBounds (ui::layout::lcdX, ui::layout::lcdY, ui::layout::lcdW, ui::layout::lcdH);

    addAndMakeVisible (powerButton);
    powerButton.setBounds (1024, 18, 52, 52);
    powerButton.onClick = [this]
    {
        processor.setPowered (powerButton.getToggleState());
        updateDisplay();
    };

    addAndMakeVisible (powerLed);
    powerLed.setBounds (1100, 24, 20, 20);
    addAndMakeVisible (signalLed);
    signalLed.setBounds (1140, 24, 20, 20);

    addStaticLabel ("POWER", { 1004, 74, 84, 18 }, 14.0f, juce::Justification::centred,
                    ui::FontWeight::semibold, juce::Colour (0xffc7bfae));
    addStaticLabel ("PWR", { 1088, 47, 44, 15 }, 12.0f, juce::Justification::centred,
                    ui::FontWeight::medium, juce::Colour (0xff9d978b));
    addStaticLabel ("SIG", { 1128, 47, 44, 15 }, 12.0f, juce::Justification::centred,
                    ui::FontWeight::medium, juce::Colour (0xff9d978b));

    configureDynamicLabel (engineStatusLabel, 13.0f, juce::Justification::centred,
                           ui::FontWeight::semibold, juce::Colour (0xffc7bfae));
    engineStatusLabel.setBounds (1092, 66, 132, 18);

    addAndMakeVisible (smallBrandMark);
    smallBrandMark.setBounds (1246, 16, 58, 54);
    addStaticLabel ("oncTom", { 1310, 20, 130, 28 }, 23.0f, juce::Justification::centredLeft,
                    ui::FontWeight::semibold, juce::Colour (0xff7dd0e0));
    addStaticLabel ("AUDIO / 48 kHz", { 1312, 48, 128, 17 }, 13.0f,
                    juce::Justification::centredLeft, ui::FontWeight::medium,
                    juce::Colour (0xffa8c3c8));
    addStaticLabel ("LD-4 SOUND MODULE", { 1312, 66, 128, 15 }, 12.0f,
                    juce::Justification::centredLeft, ui::FontWeight::regular,
                    juce::Colour (0xff8d877b));

    // ------------------------------------------------------------ Program bay
    const auto bayX = ui::layout::bayX;
    const auto bayY = ui::layout::bayY;

    addStaticLabel ("PROGRAM BANK", { bayX + 14, bayY + 8, 160, 20 }, 16.0f,
                    juce::Justification::centredLeft, ui::FontWeight::semibold,
                    juce::Colour (0xffcfc8b8), 0.05f);
    addStaticLabel ("32 SLOTS", { bayX + 200, bayY + 10, 80, 18 }, 12.0f,
                    juce::Justification::centredRight, ui::FontWeight::medium,
                    juce::Colour (0xff8f897d));

    for (int bank = 0; bank < numBanks; ++bank)
    {
        auto button = std::make_unique<ui::RackButton> (ui::RackButton::Style::bank, bankLetter (bank));
        button->setTooltip ("Select bank " + bankLetter (bank) + ": " + bankName (bank));
        button->onClick = [this, bank]
        {
            processor.loadProgram (programIndexFor (bank, 0));
            updateDisplay();
        };
        addAndMakeVisible (*button);
        button->setBounds (bayX + 12 + bank * 69, bayY + 36, 63, 38);
        bankButtons[static_cast<size_t> (bank)] = std::move (button);
    }

    configureDynamicLabel (bankNameLabel, 17.0f, juce::Justification::centred,
                           ui::FontWeight::semibold, juce::Colour (0xffe7b862));
    bankNameLabel.setBounds (bayX + 12, bayY + 78, 270, 22);

    for (int slot = 0; slot < programsPerBank; ++slot)
    {
        auto button = std::make_unique<ui::RackButton> (ui::RackButton::Style::program);
        button->setTooltip ("Load program " + juce::String (slot + 1) + " in the current bank.");
        button->onClick = [this, slot]
        {
            const auto bank = bankForProgram (processor.getCurrentProgram());
            processor.loadProgram (programIndexFor (bank, slot));
            updateDisplay();
        };
        addAndMakeVisible (*button);
        button->setBounds (bayX + 12, bayY + 112 + slot * 49, 270, 44);
        programButtons[static_cast<size_t> (slot)] = std::move (button);
    }

    previousButton = std::make_unique<ui::RackButton> (ui::RackButton::Style::nav, "PREV");
    previousButton->setTooltip ("Load the previous program (wraps across banks).");
    previousButton->onClick = [this]
    {
        processor.stepProgram (-1);
        updateDisplay();
    };
    addAndMakeVisible (*previousButton);
    previousButton->setBounds (bayX + 12, bayY + 515, 132, 44);

    nextButton = std::make_unique<ui::RackButton> (ui::RackButton::Style::nav, "NEXT");
    nextButton->setTooltip ("Load the next program (wraps across banks).");
    nextButton->onClick = [this]
    {
        processor.stepProgram (1);
        updateDisplay();
    };
    addAndMakeVisible (*nextButton);
    nextButton->setBounds (bayX + 150, bayY + 515, 132, 44);

    addStaticLabel ("4-OP FM ENGINE", { bayX + 12, bayY + 574, 270, 22 }, 17.0f,
                    juce::Justification::centred, ui::FontWeight::semibold,
                    juce::Colour (0xffe4ddca), 0.05f);
    addStaticLabel ("16 VOICES / 8 ALGORITHMS", { bayX + 12, bayY + 604, 270, 18 }, 14.0f,
                    juce::Justification::centred, ui::FontWeight::medium,
                    juce::Colour (0xffc9b993));
    addStaticLabel ("32 ORIGINAL PROGRAMS", { bayX + 12, bayY + 635, 270, 18 }, 14.0f,
                    juce::Justification::centred, ui::FontWeight::regular,
                    juce::Colour (0xff9f998c));

    // ------------------------------------------------------------ Global strip
    const auto stripX = ui::layout::stripX;
    const auto stripY = ui::layout::stripY;

    addStaticLabel ("ALGORITHM", { stripX + 8, stripY + 12, 112, 16 }, 14.0f,
                    juce::Justification::centred, ui::FontWeight::semibold,
                    juce::Colour (0xffc7bfae));
    setupRotary (algorithmSlider, ids::algorithm, "algorithm", algorithmAttachment);
    algorithmSlider.setBounds (stripX + 25, stripY + 34, 78, 78);
    algorithmSlider.setTooltip ("Algorithm: selects one of eight four-operator routings. "
                                "Feedback is applied to the operator highlighted in amber.");
    configureDynamicLabel (algorithmValueLabel, 15.0f, juce::Justification::centred,
                           ui::FontWeight::semibold, juce::Colour (0xffe9e2d1));
    algorithmValueLabel.setBounds (stripX + 6, stripY + 113, 116, 18);

    addAndMakeVisible (routing);
    routing.setBounds (stripX + 128, stripY + 10, 320, 136);

    addStaticLabel ("FEEDBACK", { effectCellBounds (0).getX(), stripY + 12, 122, 16 }, 14.0f,
                    juce::Justification::centred, ui::FontWeight::semibold,
                    juce::Colour (0xffc7bfae));
    addStaticLabel ("CHORUS", { effectCellBounds (1).getX(), stripY + 12, 122, 16 }, 14.0f,
                    juce::Justification::centred, ui::FontWeight::semibold,
                    juce::Colour (0xffc7bfae));
    addStaticLabel ("ECHO", { effectCellBounds (2).getX(), stripY + 12, 122, 16 }, 14.0f,
                    juce::Justification::centred, ui::FontWeight::semibold,
                    juce::Colour (0xffc7bfae));
    addStaticLabel ("REVERB", { effectCellBounds (3).getX(), stripY + 12, 122, 16 }, 14.0f,
                    juce::Justification::centred, ui::FontWeight::semibold,
                    juce::Colour (0xffc7bfae));
    addStaticLabel ("MASTER", { effectCellBounds (4).getX(), stripY + 12, 122, 16 }, 14.0f,
                    juce::Justification::centred, ui::FontWeight::semibold,
                    juce::Colour (0xffc7bfae));

    for (int cell = 0; cell < 5; ++cell)
    {
        auto* slider = cell == 0 ? &feedbackSlider
                     : cell == 1 ? &chorusSlider
                     : cell == 2 ? &echoSlider
                     : cell == 3 ? &reverbSlider : &masterSlider;
        auto* attachment = cell == 0 ? &feedbackAttachment
                          : cell == 1 ? &chorusAttachment
                          : cell == 2 ? &echoAttachment
                          : cell == 3 ? &reverbAttachment : &masterAttachment;
        auto* label = cell == 0 ? &feedbackValueLabel
                    : cell == 1 ? &chorusValueLabel
                    : cell == 2 ? &echoValueLabel
                    : cell == 3 ? &reverbValueLabel : &masterValueLabel;

        const auto& id = cell == 0 ? ids::feedback
                       : cell == 1 ? ids::chorus
                       : cell == 2 ? ids::echo
                       : cell == 3 ? ids::reverb : ids::master;

        setupRotary (*slider, id, "global", *attachment);
        slider->setBounds (effectCellBounds (cell).getX() + 22, stripY + 34, 78, 78);
        slider->setTooltip (cell == 0 ? "Feedback amount for the algorithm's feedback operator."
                          : cell == 1 ? "Global chorus depth."
                          : cell == 2 ? "Global echo depth."
                          : cell == 3 ? "Global reverb depth."
                                      : "Master output level.");

        configureDynamicLabel (*label, 15.0f, juce::Justification::centred,
                               ui::FontWeight::semibold,
                               cell == 4 ? juce::Colour (0xffe7b862) : juce::Colour (0xffe9e2d1));
        label->setBounds (effectCellBounds (cell).getX(), stripY + 113, 122, 18);
    }

    // ------------------------------------------------------------ Operator cards
    for (int opIndex = 0; opIndex < numOperators; ++opIndex)
    {
        const auto cardX = ui::layout::cardX (opIndex);
        const auto cardsY = ui::layout::cardsY;

        addStaticLabel ("OP " + juce::String (opIndex + 1),
                        { cardX + 24, cardsY + 8, 64, 38 }, 30.0f,
                        juce::Justification::centredLeft, ui::FontWeight::semibold,
                        juce::Colour (0xffe8e1cf));
        configureDynamicLabel (operatorRoleLabels[static_cast<size_t> (opIndex)], 14.0f,
                               juce::Justification::centredRight, ui::FontWeight::semibold,
                               juce::Colour (0xffe2b25c));
        operatorRoleLabels[static_cast<size_t> (opIndex)].setBounds (cardX + 84, cardsY + 19, 156, 22);

        addStaticLabel ("ENVELOPE", { cardX + 18, cardsY + 356, 120, 16 }, 13.0f,
                        juce::Justification::centredLeft, ui::FontWeight::semibold,
                        juce::Colour (0xffa39c8d), 0.06f);
        addStaticLabel ("ADSR", { cardX + 144, cardsY + 356, 94, 16 }, 12.0f,
                        juce::Justification::centredRight, ui::FontWeight::medium,
                        juce::Colour (0xff7f796d));

        addAndMakeVisible (envelopeViews[static_cast<size_t> (opIndex)]);
        envelopeViews[static_cast<size_t> (opIndex)].setBounds (cardX + 16, cardsY + 378, 224, 108);
    }

    setupOperatorKnobs();

    // ------------------------------------------------------------ Ready
    startTimerHz (30);
    updateDisplay();
}

LeDigitPanel::~LeDigitPanel()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

juce::Label* LeDigitPanel::addStaticLabel (const juce::String& text, juce::Rectangle<int> bounds,
                                           float size, juce::Justification justification,
                                           ui::FontWeight weight, juce::Colour colour,
                                           float kerning)
{
    auto label = std::make_unique<juce::Label>();
    label->setText (text, juce::dontSendNotification);
    label->setBounds (bounds);
    auto font = ui::LeDigitLookAndFeel::font (size, weight);
    if (std::abs (kerning) > 1.0e-6f)
        font = font.withExtraKerningFactor (kerning);
    label->setFont (font);
    label->setJustificationType (justification);
    label->setColour (juce::Label::textColourId, colour);
    label->setInterceptsMouseClicks (false, false);
    addAndMakeVisible (*label);
    staticLabels.push_back (std::move (label));
    return staticLabels.back().get();
}

void LeDigitPanel::configureDynamicLabel (juce::Label& label, float size,
                                          juce::Justification justification,
                                          ui::FontWeight weight, juce::Colour colour)
{
    label.setFont (ui::LeDigitLookAndFeel::font (size, weight));
    label.setJustificationType (justification);
    label.setColour (juce::Label::textColourId, colour);
    label.setInterceptsMouseClicks (false, false);
    addAndMakeVisible (label);
}

void LeDigitPanel::setupRotary (juce::Slider& slider, const juce::String& parameterID,
                                const juce::String& kind,
                                std::unique_ptr<SliderAttachment>& attachment)
{
    slider.getProperties().set ("kind", kind);
    slider.setSliderStyle (juce::Slider::Rotary);
    slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                                juce::MathConstants<float>::pi * 2.75f, true);
    slider.setSliderSnapsToMousePosition (false);
    slider.setMouseDragSensitivity (175);
    slider.setPopupDisplayEnabled (true, true, this);
    slider.setScrollWheelEnabled (true);
    addAndMakeVisible (slider);
    attachment = std::make_unique<SliderAttachment> (processor.valueTreeState(), parameterID, slider);
}

void LeDigitPanel::setupOperatorKnobs()
{
    static const std::array<const char*, numOpParams> tooltips {
        "Frequency multiplier relative to the played note.",
        "Output level of this operator.",
        "Envelope attack time.",
        "Envelope decay time.",
        "Envelope sustain level.",
        "Envelope release time."
    };

    for (int opIndex = 0; opIndex < numOperators; ++opIndex)
    {
        const auto cardX = ui::layout::cardX (opIndex);
        const auto cardsY = ui::layout::cardsY;

        for (int col = 0; col < 3; ++col)
        {
            for (int row = 0; row < 2; ++row)
            {
                const auto field = static_cast<OpParam> (row * 3 + col);
                const auto fieldIndex = static_cast<size_t> (field);
                const auto op = static_cast<size_t> (opIndex);
                const auto x = cardX + 8 + col * 80;
                const auto knobY = cardsY + (row == 0 ? 64 : 208);
                const auto labelY = cardsY + (row == 0 ? 147 : 292);
                const auto valueY = cardsY + (row == 0 ? 164 : 309);

                auto& slider = operatorSliders[op][fieldIndex];
                setupRotary (slider, ids::op (opIndex, field), "operator",
                             operatorAttachments[op][fieldIndex]);
                slider.setBounds (x, knobY, 80, 80);
                slider.setTooltip ("OP" + juce::String (opIndex + 1) + " "
                                   + juce::String (ids::opFieldLabel (field)).toLowerCase()
                                   + ". " + tooltips[fieldIndex]);

                addStaticLabel (ids::opFieldLabel (field), { x, labelY, 80, 16 }, 13.0f,
                                juce::Justification::centred, ui::FontWeight::semibold,
                                juce::Colour (0xffa39c8d), 0.04f);

                auto& value = operatorValueLabels[op][fieldIndex];
                configureDynamicLabel (value, 17.0f, juce::Justification::centred,
                                       ui::FontWeight::medium, juce::Colour (0xffe9e2d1));
                value.setBounds (x, valueY, 80, 20);
            }
        }
    }
}

void LeDigitPanel::updateDisplay()
{
    const auto settings = processor.snapshot();
    const auto programIndex = processor.getCurrentProgram();
    const auto bank = bankForProgram (programIndex);
    const auto slot = slotForProgram (programIndex);
    const auto& info = algorithms()[static_cast<size_t> (
        juce::jlimit (0, numAlgorithms - 1, settings.algorithm))];

    // Bank and program buttons.
    if (displayedBank != bank)
    {
        displayedBank = bank;
        setLabelText (bankNameLabel, bankName (bank));

        for (int index = 0; index < programsPerBank; ++index)
        {
            const auto indexOfProgram = programIndexFor (bank, index);
            auto& button = *programButtons[static_cast<size_t> (index)];
            button.setContent (programLabel (indexOfProgram), programTitle (indexOfProgram));
            button.setTooltip (programFullName (indexOfProgram));
        }
    }

    for (int index = 0; index < numBanks; ++index)
        bankButtons[static_cast<size_t> (index)]->setActive (index == bank);

    for (int index = 0; index < programsPerBank; ++index)
        programButtons[static_cast<size_t> (index)]->setActive (index == slot);

    // Operator role captions, values and envelope previews.
    for (int opIndex = 0; opIndex < numOperators; ++opIndex)
    {
        const auto op = static_cast<size_t> (opIndex);
        setLabelText (operatorRoleLabels[op], operatorRoleText (info.roles[op]));

        const auto& opSettings = settings.ops[op];
        for (int fieldIndex = 0; fieldIndex < numOpParams; ++fieldIndex)
        {
            setLabelText (operatorValueLabels[op][static_cast<size_t> (fieldIndex)],
                          opValueText (opSettings, static_cast<OpParam> (fieldIndex)));
        }

        envelopeViews[op].setShape (opSettings.attackMs, opSettings.decayMs,
                                    opSettings.sustain, opSettings.releaseMs);
    }

    // Global values.
    setLabelText (algorithmValueLabel,
                  "ALG " + juce::String (settings.algorithm + 1).paddedLeft ('0', 2));
    setLabelText (feedbackValueLabel, formatPercent (settings.feedback));
    setLabelText (chorusValueLabel, formatPercent (settings.chorus));
    setLabelText (echoValueLabel, formatPercent (settings.echo));
    setLabelText (reverbValueLabel, formatPercent (settings.reverb));
    setLabelText (masterValueLabel, formatPercent (settings.master));

    routing.setAlgorithm (settings.algorithm);

    // Power, status and activity lamps.
    const auto powered = processor.isPowered();

    if (powerButton.getToggleState() != powered)
        powerButton.setToggleState (powered, juce::dontSendNotification);

    powerLed.setLit (powered);

    const auto rawLevel = powered
                              ? juce::jlimit (0.0f, 1.0f, processor.outputPeak() * 1.7f)
                              : 0.0f;
    signalDisplay = juce::jmax (rawLevel, signalDisplay * 0.78f);
    if (signalDisplay < 0.004f)
        signalDisplay = 0.0f;
    signalLed.setLevel (signalDisplay);

    const auto engineActive = processor.engineRunning();
    setLabelText (engineStatusLabel,
                  ! powered ? "POWER OFF"
                            : (engineActive ? "ENGINE ACTIVE" : "ENGINE IDLE"));
    engineStatusLabel.setColour (juce::Label::textColourId,
                                 powered ? juce::Colour (0xffc7bfae) : juce::Colour (0xff8b6a2a));

    // Backlit program display.
    ui::LcdDisplay::State lcdState;
    lcdState.slot = programLabel (programIndex);
    lcdState.title = programTitle (programIndex);
    lcdState.bank = bankName (bank);
    lcdState.algorithm = Parameters::algorithmParameterName (settings.algorithm);
    lcdState.formula = info.formula;
    lcdState.voices = processor.activeVoiceCount();
    lcdState.edited = ! sameSound (settings, presets()[static_cast<size_t> (programIndex)].sound);
    lcdState.powered = powered;
    lcd.setState (lcdState);
}

void LeDigitPanel::timerCallback()
{
    updateDisplay();
}

//==============================================================================
LeDigitAudioProcessorEditor::LeDigitAudioProcessorEditor (LeDigitAudioProcessor& p)
    : juce::AudioProcessorEditor (p), panel (p), resizer (this, &constrainer)
{
    setOpaque (true);
    setResizable (true, false);
    constrainer.setFixedAspectRatio (static_cast<double> (LeDigitPanel::designWidth)
                                     / LeDigitPanel::designHeight);
    constrainer.setSizeLimits (960, 538, 2400, 1344);
    setResizeLimits (960, 538, 2400, 1344);

    panel.setSize (LeDigitPanel::designWidth, LeDigitPanel::designHeight);
    addAndMakeVisible (panel);
    addAndMakeVisible (resizer);
    setSize (1040, 582);
}

void LeDigitAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff08090a));
}

void LeDigitAudioProcessorEditor::resized()
{
    const auto scale = juce::jmin (static_cast<float> (getWidth()) / LeDigitPanel::designWidth,
                                   static_cast<float> (getHeight()) / LeDigitPanel::designHeight);
    const auto offsetX = (static_cast<float> (getWidth()) - LeDigitPanel::designWidth * scale) * 0.5f;
    const auto offsetY = (static_cast<float> (getHeight()) - LeDigitPanel::designHeight * scale) * 0.5f;

    panel.setBounds (0, 0, LeDigitPanel::designWidth, LeDigitPanel::designHeight);
    panel.setTransform (juce::AffineTransform::scale (scale).translated (offsetX, offsetY));
    resizer.setBounds (getWidth() - 24, getHeight() - 24, 22, 22);
}
} // namespace ledigit
