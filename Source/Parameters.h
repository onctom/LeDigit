#pragma once

#include "Presets.h"

#include <array>

#include <juce_audio_processors/juce_audio_processors.h>

namespace ledigit
{
enum class OpParam : int
{
    ratio = 0,
    level,
    attack,
    decay,
    sustain,
    release
};

constexpr int numOpParams = 6;

namespace ids
{
inline const juce::String program { "program" };
inline const juce::String algorithm { "global.algorithm" };
inline const juce::String feedback { "global.feedback" };
inline const juce::String chorus { "fx.chorus" };
inline const juce::String echo { "fx.echo" };
inline const juce::String reverb { "fx.reverb" };
inline const juce::String master { "master" };

juce::String op (int opIndex, OpParam field);
const char* opFieldSuffix (OpParam field);
const char* opFieldLabel (OpParam field);
} // namespace ids

/**
    Owns the automatable parameter state for LeDigit and provides an allocation-free
    snapshot that the audio thread can read once per block.
*/
class Parameters
{
public:
    explicit Parameters (juce::AudioProcessor& processor);

    juce::AudioProcessorValueTreeState apvts;

    SoundSettings snapshot() const noexcept;

    /** Applies a stored program to the automatable parameters, notifying the host. */
    void applyProgram (int programIndex);

    /** Writes a complete sound into the parameters (program is written last). */
    void applySound (const SoundSettings& sound, int programIndex);

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    static juce::String programParameterName (int programIndex);
    static juce::String algorithmParameterName (int algorithmIndex);

private:
    std::atomic<float>* program = nullptr;
    std::atomic<float>* algorithm = nullptr;
    std::atomic<float>* feedback = nullptr;
    std::atomic<float>* chorus = nullptr;
    std::atomic<float>* echo = nullptr;
    std::atomic<float>* reverb = nullptr;
    std::atomic<float>* master = nullptr;
    std::array<std::array<std::atomic<float>*, numOpParams>, numOperators> operators {};

    JUCE_DECLARE_NON_COPYABLE (Parameters)
};
} // namespace ledigit
