#include "SoundEngine.h"

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <mutex>

extern "C"
{
#include "amy.h"
}

namespace ledigit
{
namespace
{
// All AMY calls in the process are serialised through this mutex. AMY keeps its
// synthesiser state in process-wide globals, and the lock also protects the
// start/stop lifecycle against concurrent prepare/process calls.
std::mutex& amyMutex()
{
    static std::mutex mutex;
    return mutex;
}

int amyUsers = 0; // guarded by amyMutex

bool differs (float a, float b) noexcept
{
    return std::abs (a - b) > 1.0e-5f;
}

float masterToGain (float master) noexcept
{
    const auto m = juce::jlimit (0.0f, 1.0f, master);

    if (m <= 0.0001f)
        return 0.0f;

    return 1.8f * std::pow (m, 1.4f);
}

float limitSample (float x) noexcept
{
    constexpr float knee = 0.85f;
    const auto magnitude = std::abs (x);

    if (magnitude <= knee)
        return x;

    const auto excess = (magnitude - knee) / (1.0f - knee);
    const auto shaped = knee + (1.0f - knee) * std::tanh (excess);
    return x < 0.0f ? -shaped : shaped;
}

float cubicSample (const std::vector<float>& buffer, size_t index, float t) noexcept
{
    const auto y0 = buffer[index - 1];
    const auto y1 = buffer[index];
    const auto y2 = buffer[index + 1];
    const auto y3 = buffer[index + 2];

    const auto c0 = y1;
    const auto c1 = 0.5f * (y2 - y0);
    const auto c2 = y0 - 2.5f * y1 + 2.0f * y2 - 0.5f * y3;
    const auto c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);

    return ((c3 * t + c2) * t + c1) * t + c0;
}
} // namespace

SoundEngine::SoundEngine() = default;

SoundEngine::~SoundEngine()
{
    release();
}

void SoundEngine::prepare (double sampleRate, int maxBlockSize)
{
    std::lock_guard<std::mutex> lock (amyMutex());

    if (running)
        releaseLocked();

    hostSampleRate = sampleRate > 0.0 ? sampleRate : 48000.0;
    ratio = 48000.0 / hostSampleRate;

    if (amyUsers == 0)
    {
        auto config = amy_default_config();
        config.audio = AMY_AUDIO_IS_NONE;
        config.midi = AMY_MIDI_IS_NONE;
        config.features.default_synths = 0;
        config.features.startup_bleep = 0;
        config.features.audio_in = 0;
        config.features.partials = 0;
        config.features.custom = 0;
        config.features.reverb = 1;
        config.features.echo = 1;
        config.features.chorus = 1;
        config.max_oscs = 512;
        config.max_buses = 1;
        config.max_voices = 128;
        config.max_synths = 8;
        config.max_memory_patches = 8;
        config.max_sequencer_tags = 4;
        config.overload_threshold = 0.0f;
        config.platform.multicore = 0;
        config.platform.multithread = 0;
        amy_start (config);
    }

    ++amyUsers;
    running = true;

    // Create an initial idle synth so AMY's effect configuration messages have a
    // valid instrument to attach to, then allocate the effects delay lines on
    // this calling thread. A tiny non-zero level makes AMY build the reverb,
    // echo and chorus buffers; the real patch and effect levels are sent with
    // the first audio block.
    {
        const SoundSettings initialSound;
        const auto initialPatch = buildPatch (initialSound);
        send ("i0iv16u%s", initialPatch.toRawUTF8());
    }
    send ("i0h0.0001,0.720,0.350,6500.0");
    send ("i0M0.0001,320.000,700.000,0.350,0.350");
    send ("i0k0.0001,512,0.550,0.450");

    for (int block = 0; block < 2; ++block)
        (void) amy_simple_fill_buffer();

    constexpr size_t initialCapacity = 16384;
    inputLeft.assign (initialCapacity, 0.0f);
    inputRight.assign (initialCapacity, 0.0f);
    validInput = 3;
    phase = 3.0;

    const auto scratchSize = static_cast<size_t> (juce::jmax (maxBlockSize, 512));
    scratchLeft.assign (scratchSize, 0.0f);
    scratchRight.assign (scratchSize, 0.0f);

    heldNotes.fill (false);
    sustainedRelease.fill (false);
    sustainPedal = false;
    currentBend = 0.0f;
    currentGain = -1.0f;
    lastValid = false;
    lastSettings = SoundSettings();
    peak.store (0.0f, std::memory_order_relaxed);
    activeVoices.store (0, std::memory_order_relaxed);
}

void SoundEngine::release()
{
    std::lock_guard<std::mutex> lock (amyMutex());
    releaseLocked();
}

void SoundEngine::releaseLocked()
{
    if (! running)
        return;

    running = false;

    --amyUsers;

    if (amyUsers == 0)
        amy_stop();

    lastValid = false;
    inputLeft.clear();
    inputRight.clear();
    scratchLeft.clear();
    scratchRight.clear();
    validInput = 0;
    phase = 3.0;

    heldNotes.fill (false);
    sustainedRelease.fill (false);
    sustainPedal = false;
    currentBend = 0.0f;
    currentGain = -1.0f;
    peak.store (0.0f, std::memory_order_relaxed);
    activeVoices.store (0, std::memory_order_relaxed);
}

void SoundEngine::process (juce::AudioBuffer<float>& output,
                           const juce::MidiBuffer& midi,
                           const SoundSettings& settings)
{
    const auto numSamples = output.getNumSamples();
    const auto numChannels = output.getNumChannels();

    output.clear();

    if (numSamples <= 0)
        return;

    std::lock_guard<std::mutex> lock (amyMutex());

    if (! running)
    {
        peak.store (0.0f, std::memory_order_relaxed);
        return;
    }

    if (static_cast<int> (scratchLeft.size()) < numSamples)
    {
        scratchLeft.resize (static_cast<size_t> (numSamples), 0.0f);
        scratchRight.resize (static_cast<size_t> (numSamples), 0.0f);
    }

    if (panicRequested.exchange (false, std::memory_order_relaxed))
    {
        allNotesOff();
        send ("i0s0.000");
        currentBend = 0.0f;
    }

    syncSettings (settings);

    // Render in sections so MIDI events take effect at their sample position.
    int cursor = 0;

    for (const auto metadata : midi)
    {
        const auto eventPosition = juce::jlimit (0, numSamples, metadata.samplePosition);

        if (eventPosition > cursor)
        {
            renderSection (cursor, eventPosition - cursor);
            cursor = eventPosition;
        }

        handleMidi (metadata.getMessage());
    }

    if (cursor < numSamples)
        renderSection (cursor, numSamples - cursor);

    // Master gain, smoothing, safety limiting and metering.
    const auto targetGain = masterToGain (settings.master);

    if (currentGain < 0.0f)
        currentGain = targetGain;

    const auto smoothing = 1.0f - std::exp (-1.0f / static_cast<float> (0.015 * hostSampleRate));
    auto blockPeak = 0.0f;

    auto* out0 = output.getWritePointer (0);
    auto* out1 = numChannels > 1 ? output.getWritePointer (1) : nullptr;

    for (int i = 0; i < numSamples; ++i)
    {
        currentGain += (targetGain - currentGain) * smoothing;

        const auto l = limitSample (scratchLeft[static_cast<size_t> (i)] * currentGain);
        const auto r = limitSample (scratchRight[static_cast<size_t> (i)] * currentGain);

        if (out1 != nullptr)
        {
            out0[i] = l;
            out1[i] = r;
        }
        else
        {
            out0[i] = 0.5f * (l + r);
        }

        blockPeak = juce::jmax (blockPeak, juce::jmax (std::abs (l), std::abs (r)));
    }

    for (int channel = 2; channel < numChannels; ++channel)
        output.clear (channel, 0, numSamples);

    peak.store (blockPeak, std::memory_order_relaxed);
}

void SoundEngine::renderSection (int startSample, int numFrames)
{
    if (numFrames <= 0)
        return;

    resample (scratchLeft.data() + startSample, scratchRight.data() + startSample, numFrames);
}

void SoundEngine::ensureInput (size_t requiredSamples)
{
    while (validInput < requiredSamples)
    {
        if (inputLeft.size() < validInput + static_cast<size_t> (AMY_BLOCK_SIZE))
        {
            const auto grown = juce::jmax (validInput + static_cast<size_t> (AMY_BLOCK_SIZE),
                                           inputLeft.size() * 2 + 1024);
            inputLeft.resize (grown, 0.0f);
            inputRight.resize (grown, 0.0f);
        }

        const auto* block = amy_simple_fill_buffer();
        constexpr auto scale = 1.0f / 32768.0f;

        for (int i = 0; i < AMY_BLOCK_SIZE; ++i)
        {
            inputLeft[validInput + static_cast<size_t> (i)] = static_cast<float> (block[2 * i]) * scale;
            inputRight[validInput + static_cast<size_t> (i)] = static_cast<float> (block[2 * i + 1]) * scale;
        }

        validInput += static_cast<size_t> (AMY_BLOCK_SIZE);
    }
}

void SoundEngine::compactInput()
{
    if (phase < 3.0)
        return;

    const auto keepFrom = static_cast<size_t> (std::floor (phase) - 2.0);

    if (keepFrom >= validInput)
        return;

    const auto remaining = validInput - keepFrom;

    std::memmove (inputLeft.data(), inputLeft.data() + keepFrom, remaining * sizeof (float));
    std::memmove (inputRight.data(), inputRight.data() + keepFrom, remaining * sizeof (float));

    validInput = remaining;
    phase -= static_cast<double> (keepFrom);
}

void SoundEngine::resample (float* left, float* right, int numFrames)
{
    int done = 0;

    while (done < numFrames)
    {
        const auto chunk = juce::jmin (numFrames - done, 512);
        const auto lastPosition = phase + static_cast<double> (chunk - 1) * ratio;

        ensureInput (static_cast<size_t> (std::floor (lastPosition)) + 3);

        for (int i = 0; i < chunk; ++i)
        {
            const auto index = static_cast<size_t> (std::floor (phase));
            const auto t = static_cast<float> (phase - static_cast<double> (index));

            left[done + i] = cubicSample (inputLeft, index, t);
            right[done + i] = cubicSample (inputRight, index, t);

            phase += ratio;
        }

        done += chunk;

        // Pull the samples needed by the next read position, then discard the
        // consumed history so the input buffer stays small and cache-friendly.
        ensureInput (static_cast<size_t> (std::floor (phase)) + 3);
        compactInput();
    }
}

juce::String SoundEngine::buildPatch (const SoundSettings& settings)
{
    const auto algorithmIndex = juce::jlimit (0, numAlgorithms - 1, settings.algorithm);
    const auto& algorithm = algorithms()[static_cast<size_t> (algorithmIndex)];

    char buffer[1024];
    int written = std::snprintf (buffer, sizeof (buffer),
                                 "v0w8o%db%.4fO%sa1,0,1,0",
                                 algorithm.amyAlgorithm,
                                 static_cast<double> (feedbackToAmy (settings.feedback)),
                                 algorithm.source);

    if (written <= 0 || static_cast<size_t> (written) >= sizeof (buffer))
        return {};

    size_t length = static_cast<size_t> (written);

    for (int opIndex = 0; opIndex < numOperators; ++opIndex)
    {
        const auto& op = settings.ops[static_cast<size_t> (opIndex)];

        written = std::snprintf (buffer + length, sizeof (buffer) - length,
                                 "Zv%dw0P0.25I%.4fa%.4f,0,0,1A%.2f,1,%.2f,%.4f,%.2f,0",
                                 opIndex + 1,
                                 static_cast<double> (op.ratio),
                                 static_cast<double> (juce::jlimit (0.0f, 1.0f, op.level)),
                                 static_cast<double> (op.attackMs),
                                 static_cast<double> (op.decayMs),
                                 static_cast<double> (juce::jlimit (0.0f, 1.0f, op.sustain)),
                                 static_cast<double> (op.releaseMs));

        if (written <= 0 || static_cast<size_t> (written) >= sizeof (buffer) - length)
            break;

        length += static_cast<size_t> (written);
    }

    return juce::String::fromUTF8 (buffer, static_cast<int> (length));
}

void SoundEngine::send (const char* format, ...)
{
    char message[1024];
    va_list arguments;
    va_start (arguments, format);
    const int length = std::vsnprintf (message, sizeof (message), format, arguments);
    va_end (arguments);

    if (length <= 0 || static_cast<size_t> (length) >= sizeof (message))
    {
        jassertfalse;
        return;
    }

    amy_add_message (message);
}

void SoundEngine::applyEffects (const SoundSettings& settings)
{
    const auto reverbLevel = juce::jlimit (0.0f, 0.9f, settings.reverb * 0.85f);
    const auto echoLevel = juce::jlimit (0.0f, 0.85f, settings.echo * 0.80f);
    const auto chorusLevel = juce::jlimit (0.0f, 0.85f, settings.chorus * 0.85f);

    send ("i0h%.3f,0.720,0.350,6500.0", static_cast<double> (reverbLevel));
    send ("i0M%.3f,320.000,700.000,0.350,0.350", static_cast<double> (echoLevel));
    send ("i0k%.3f,512,0.550,0.450", static_cast<double> (chorusLevel));
}

void SoundEngine::fullReload (const SoundSettings& settings)
{
    // Stop our note bookkeeping first so no stale note-off can reach the new patch.
    allNotesOff();

    const auto patch = buildPatch (settings);
    send ("i0iv16u%s", patch.toRawUTF8());
    send ("i0s0.000");
    currentBend = 0.0f;

    applyEffects (settings);
}

void SoundEngine::syncSettings (const SoundSettings& settings)
{
    if (! lastValid || settings.program != lastSettings.program)
    {
        fullReload (settings);
        lastSettings = settings;
        lastValid = true;
        return;
    }

    if (settings.algorithm != lastSettings.algorithm)
    {
        const auto algorithmIndex = juce::jlimit (0, numAlgorithms - 1, settings.algorithm);
        const auto& algorithm = algorithms()[static_cast<size_t> (algorithmIndex)];

        send ("i0v0O%s", algorithm.source);
        send ("i0v0o%d", algorithm.amyAlgorithm);
        send ("i0v0b%.4f", static_cast<double> (feedbackToAmy (settings.feedback)));
    }
    else if (differs (settings.feedback, lastSettings.feedback))
    {
        send ("i0v0b%.4f", static_cast<double> (feedbackToAmy (settings.feedback)));
    }

    for (int opIndex = 0; opIndex < numOperators; ++opIndex)
    {
        const auto& now = settings.ops[static_cast<size_t> (opIndex)];
        const auto& before = lastSettings.ops[static_cast<size_t> (opIndex)];
        const int osc = opIndex + 1;

        if (differs (now.ratio, before.ratio))
            send ("i0v%dI%.4f", osc, static_cast<double> (now.ratio));

        if (differs (now.level, before.level))
            send ("i0v%da%.4f,0,0,1", osc, static_cast<double> (juce::jlimit (0.0f, 1.0f, now.level)));

        if (differs (now.attackMs, before.attackMs) || differs (now.decayMs, before.decayMs)
            || differs (now.sustain, before.sustain) || differs (now.releaseMs, before.releaseMs))
        {
            send ("i0v%dA%.2f,1,%.2f,%.4f,%.2f,0",
                  osc,
                  static_cast<double> (now.attackMs),
                  static_cast<double> (now.decayMs),
                  static_cast<double> (juce::jlimit (0.0f, 1.0f, now.sustain)),
                  static_cast<double> (now.releaseMs));
        }
    }

    if (differs (settings.reverb, lastSettings.reverb)
        || differs (settings.echo, lastSettings.echo)
        || differs (settings.chorus, lastSettings.chorus))
    {
        applyEffects (settings);
    }

    lastSettings = settings;
}

void SoundEngine::updateActiveVoices() noexcept
{
    int count = 0;

    for (const auto active : heldNotes)
        if (active)
            ++count;

    activeVoices.store (count, std::memory_order_relaxed);
}

void SoundEngine::noteOn (int note, float velocity)
{
    if (note < 0 || note > 127)
        return;

    const auto index = static_cast<size_t> (note);

    sustainedRelease[index] = false;
    heldNotes[index] = true;

    // AMY uses 0..1 note velocity, and a velocity of exactly zero is a note-off.
    const auto clamped = juce::jlimit (0.01f, 1.0f, velocity);
    send ("i0n%dl%.4f", note, static_cast<double> (clamped));
    updateActiveVoices();
}

void SoundEngine::noteOff (int note)
{
    if (note < 0 || note > 127)
        return;

    const auto index = static_cast<size_t> (note);

    if (! heldNotes[index])
        return;

    if (sustainPedal)
    {
        sustainedRelease[index] = true;
        return;
    }

    heldNotes[index] = false;
    sustainedRelease[index] = false;
    send ("i0n%dl0", note);
    updateActiveVoices();
}

void SoundEngine::releaseSustainedNotes()
{
    for (size_t note = 0; note < heldNotes.size(); ++note)
    {
        if (! sustainedRelease[note])
            continue;

        heldNotes[note] = false;
        sustainedRelease[note] = false;
        send ("i0n%dl0", static_cast<int> (note));
    }

    updateActiveVoices();
}

void SoundEngine::allNotesOff()
{
    heldNotes.fill (false);
    sustainedRelease.fill (false);
    sustainPedal = false;
    send ("i0l0");
    updateActiveVoices();
}

void SoundEngine::handleMidi (const juce::MidiMessage& message)
{
    if (message.isNoteOn())
    {
        noteOn (message.getNoteNumber(), message.getFloatVelocity());
    }
    else if (message.isNoteOff())
    {
        noteOff (message.getNoteNumber());
    }
    else if (message.isPitchWheel())
    {
        const auto bend = (static_cast<float> (message.getPitchWheelValue()) - 8192.0f)
                          / 8192.0f * (2.0f / 12.0f);

        if (std::abs (bend - currentBend) > 1.0e-4f)
        {
            currentBend = bend;
            send ("i0s%.4f", static_cast<double> (currentBend));
        }
    }
    else if (message.isController())
    {
        const auto controller = message.getControllerNumber();
        const auto value = message.getControllerValue();

        if (controller == 64)
        {
            const bool down = value >= 64;

            if (down != sustainPedal)
            {
                sustainPedal = down;

                if (! sustainPedal)
                    releaseSustainedNotes();
            }
        }
        else if (controller == 120 || controller == 123)
        {
            allNotesOff();
        }
    }
    else if (message.isAllNotesOff() || message.isAllSoundOff())
    {
        allNotesOff();
    }
}
} // namespace ledigit
