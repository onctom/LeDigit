#pragma once

#include "Presets.h"

#include <juce_audio_basics/juce_audio_basics.h>

#include <array>
#include <atomic>
#include <vector>

namespace ledigit
{
/**
    Owns the AMY synthesiser for one plug-in instance.

    AMY is rendered at a fixed 48 kHz in 256-sample blocks. The engine converts
    its stereo output to the host sample rate with a streaming four-point
    (Catmull-Rom) resampler, applies the master gain with a short smoothing
    ramp and a transparent safety limiter, and drives AMY exclusively from the
    audio thread (parameter snapshots and MIDI are applied inside process()).
*/
class SoundEngine
{
public:
    SoundEngine();
    ~SoundEngine();

    SoundEngine (const SoundEngine&) = delete;
    SoundEngine& operator= (const SoundEngine&) = delete;

    void prepare (double sampleRate, int maxBlockSize);
    void release();

    /** Thread-safe request to silence all voices at the start of the next block. */
    void requestPanic() noexcept { panicRequested.store (true, std::memory_order_relaxed); }

    void process (juce::AudioBuffer<float>& output,
                  const juce::MidiBuffer& midi,
                  const SoundSettings& settings);

    float outputPeak() const noexcept { return peak.load (std::memory_order_relaxed); }
    int activeVoiceCount() const noexcept { return activeVoices.load (std::memory_order_relaxed); }
    bool isRunning() const noexcept { return running.load (std::memory_order_relaxed); }
    double preparedSampleRate() const noexcept { return hostSampleRate; }

private:
    void releaseLocked();
    void syncSettings (const SoundSettings& settings);
    void fullReload (const SoundSettings& settings);
    void applyEffects (const SoundSettings& settings);
    void send (const char* format, ...);
    void handleMidi (const juce::MidiMessage& message);
    void noteOn (int note, float velocity);
    void noteOff (int note);
    void releaseSustainedNotes();
    void allNotesOff();
    void updateActiveVoices() noexcept;

    void renderSection (int startSample, int numFrames);
    void resample (float* left, float* right, int numFrames);
    void ensureInput (size_t requiredSamples);
    void compactInput();

    static juce::String buildPatch (const SoundSettings& settings);

    double hostSampleRate = 48000.0;
    double ratio = 1.0;
    std::atomic<bool> running { false };
    bool lastValid = false;
    SoundSettings lastSettings;

    std::vector<float> inputLeft;
    std::vector<float> inputRight;
    size_t validInput = 0;
    double phase = 3.0;

    std::vector<float> scratchLeft;
    std::vector<float> scratchRight;

    std::array<bool, 128> heldNotes {};
    std::array<bool, 128> sustainedRelease {};
    bool sustainPedal = false;
    float currentBend = 0.0f;
    float currentGain = -1.0f;

    std::atomic<float> peak { 0.0f };
    std::atomic<int> activeVoices { 0 };
    std::atomic<bool> panicRequested { false };
};
} // namespace ledigit
