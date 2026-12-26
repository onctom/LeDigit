#pragma once

#include "Parameters.h"
#include "SoundEngine.h"

#include <juce_audio_processors/juce_audio_processors.h>

namespace ledigit
{
class LeDigitAudioProcessor final : public juce::AudioProcessor
{
public:
    LeDigitAudioProcessor();
    ~LeDigitAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void reset() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    using juce::AudioProcessor::processBlock;
    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "LeDigit"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    int getNumPrograms() override { return numPrograms; }
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& valueTreeState() noexcept { return parameters.apvts; }
    Parameters& parameterState() noexcept { return parameters; }
    const Parameters& parameterState() const noexcept { return parameters; }
    SoundSettings snapshot() const noexcept { return parameters.snapshot(); }

    /** Loads one of the 32 internal programs and notifies host automatable parameters. */
    void loadProgram (int programIndex);
    void stepProgram (int delta);

    /** Front-panel power switch. When off, MIDI is ignored and the output is silent. */
    void setPowered (bool shouldBePowered) noexcept;
    bool isPowered() const noexcept { return powered.load (std::memory_order_relaxed); }

    float outputPeak() const noexcept
    {
        return isPowered() ? engine.outputPeak() : 0.0f;
    }

    int activeVoiceCount() const noexcept
    {
        return isPowered() ? engine.activeVoiceCount() : 0;
    }

    bool engineRunning() const noexcept { return engine.isRunning(); }

private:
    Parameters parameters;
    SoundEngine engine;
    std::atomic<bool> powered { true };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LeDigitAudioProcessor)
};
} // namespace ledigit
