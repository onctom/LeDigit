#include "Parameters.h"
#include "Presets.h"
#include "SoundEngine.h"

#include <cmath>
#include <iostream>
#include <set>

using namespace ledigit;

namespace
{
int failures = 0;

void expect (bool condition, const std::string& message)
{
    if (! condition)
    {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

bool inRange (float value, float low, float high)
{
    return std::isfinite (value) && value >= low && value <= high;
}

class DummyProcessor final : public juce::AudioProcessor
{
public:
    DummyProcessor()
        : juce::AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true))
    {
    }

    const juce::String getName() const override { return "Dummy"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    using juce::AudioProcessor::processBlock;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
    juce::AudioProcessorEditor* createEditor() override { return nullptr; }
    bool hasEditor() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}
};

void testPresets()
{
    const auto& all = presets();
    expect (all.size() == numPrograms, "preset table has 32 programs");
    expect (numPrograms == 32, "32 programs are exported");

    std::set<std::string> names;
    std::set<std::string> fullNames;

    for (size_t index = 0; index < all.size(); ++index)
    {
        const auto& preset = all[index];
        const auto& sound = preset.sound;

        names.insert (preset.name);
        fullNames.insert (programFullName (static_cast<int> (index)).toStdString());

        expect (preset.bankName != nullptr && juce::String (preset.bankName).isNotEmpty(),
                "preset has a bank name");
        expect (preset.name != nullptr && juce::String (preset.name).isNotEmpty(),
                "preset has a program name");
        expect (inRange (sound.feedback, 0.0f, 1.0f), "feedback in range");
        expect (inRange (sound.reverb, 0.0f, 1.0f), "reverb in range");
        expect (inRange (sound.echo, 0.0f, 1.0f), "echo in range");
        expect (inRange (sound.chorus, 0.0f, 1.0f), "chorus in range");
        expect (inRange (sound.master, 0.0f, 1.0f), "master in range");
        expect (sound.algorithm >= 0 && sound.algorithm < numAlgorithms, "algorithm index in range");

        for (const auto& op : sound.ops)
        {
            expect (inRange (op.ratio, 0.25f, 16.0f), "operator ratio in range");
            expect (inRange (op.level, 0.0f, 1.0f), "operator level in range");
            expect (inRange (op.attackMs, 0.5f, 8000.0f), "operator attack in range");
            expect (inRange (op.decayMs, 0.5f, 8000.0f), "operator decay in range");
            expect (inRange (op.sustain, 0.0f, 1.0f), "operator sustain in range");
            expect (inRange (op.releaseMs, 0.5f, 8000.0f), "operator release in range");
        }

        expect (juce::String (preset.bankName) == bankName (bankForProgram (static_cast<int> (index))),
                "preset bank matches index bank");
    }

    expect (names.size() == numPrograms, "all program names are unique");
    expect (fullNames.size() == numPrograms, "all full program names are unique");

    expect (bankLetter (0) == "A" && bankLetter (3) == "D", "bank letters A-D");
    expect (programLabel (0) == "A1", "first program label is A1");
    expect (programLabel (31) == "D8", "last program label is D8");

    for (int index = 0; index < numPrograms; ++index)
    {
        expect (programIndexFor (bankForProgram (index), slotForProgram (index)) == index,
                "program index helpers are inverse");
        expect (sameSound (all[static_cast<size_t> (index)].sound,
                           all[static_cast<size_t> (index)].sound),
                "preset equals itself");
    }

    expect (! sameSound (all[0].sound, all[1].sound), "different presets compare unequal");
}

void testAlgorithms()
{
    const auto& list = algorithms();
    expect (list.size() == numAlgorithms, "eight algorithms are exported");

    std::set<int> amyIds;
    for (size_t index = 0; index < list.size(); ++index)
    {
        const auto& algorithm = list[index];
        expect (algorithm.amyAlgorithm >= 0, "AMY algorithm index is valid");
        expect (algorithm.name != nullptr && algorithm.name[0] != '\0', "algorithm has a name");
        expect (algorithm.formula != nullptr && algorithm.formula[0] != '\0', "algorithm has a formula");
        expect (algorithm.source != nullptr && algorithm.source[0] != '\0', "algorithm has a source map");
        expect (algorithm.description != nullptr, "algorithm has a description");
        amyIds.insert (algorithm.amyAlgorithm);

        int carriers = 0;
        int feedback = 0;
        for (const auto role : algorithm.roles)
        {
            expect ((role & (roleModulator | roleCarrier)) != 0, "operator has a signal role");
            carriers += (role & roleCarrier) != 0 ? 1 : 0;
            feedback += (role & roleFeedback) != 0 ? 1 : 0;
        }

        expect (carriers >= 1, "algorithm has at least one carrier");
        expect (feedback == 1, "algorithm has exactly one feedback operator");
    }

    expect (amyIds.size() == numAlgorithms, "all algorithms use distinct AMY routings");
    expect (operatorRoleText (roleModulator | roleFeedback) == "MOD / FB", "role text format");
    expect (operatorRoleText (roleCarrier) == "CARRIER", "carrier role text");
}

void testFeedbackMapping()
{
    expect (std::abs (feedbackToAmy (0.0f)) < 1.0e-7f, "zero feedback maps to zero");
    expect (std::abs (feedbackToAmy (1.0f) - 0.1f) < 1.0e-4f, "full feedback maps to 0.1");
    expect (feedbackToAmy (0.3f) < feedbackToAmy (0.6f), "feedback mapping is monotonic");
    expect (std::abs (feedbackToAmy (-1.0f)) < 1.0e-7f, "negative feedback clamps");
    expect (std::abs (feedbackToAmy (2.0f) - 0.1f) < 0.001f, "excess feedback clamps");
}

void testParameters()
{
    DummyProcessor processor;
    Parameters parameters (processor);

    expect (processor.getParameters().size() == 31, "parameter layout exposes 31 parameters");

    const auto initial = parameters.snapshot();
    expect (initial.program == 0, "program defaults to 0");
    expect (sameSound (initial, presets()[0].sound), "initial parameters match first preset");

    for (int program = 0; program < numPrograms; ++program)
    {
        parameters.applyProgram (program);
        const auto snapshot = parameters.snapshot();
        expect (snapshot.program == program, "applyProgram sets program number");
        expect (sameSound (snapshot, presets()[static_cast<size_t> (program)].sound),
                "applyProgram loads the stored sound");
    }

    SoundSettings custom = presets()[5].sound;
    custom.program = 7;
    custom.algorithm = 6;
    custom.feedback = 0.63f;
    custom.reverb = 0.25f;
    custom.echo = 0.44f;
    custom.chorus = 0.14f;
    custom.master = 0.55f;
    custom.ops[2].ratio = 3.25f;
    custom.ops[2].level = 0.81f;
    custom.ops[2].attackMs = 123.0f;
    custom.ops[2].decayMs = 2345.0f;
    custom.ops[2].sustain = 0.37f;
    custom.ops[2].releaseMs = 777.0f;

    parameters.applySound (custom, custom.program);
    const auto applied = parameters.snapshot();
    expect (applied.program == 7, "applySound sets program");
    expect (sameSound (applied, custom), "applySound applies every parameter");
    expect (applied.ops[2].ratio > 3.2f && applied.ops[2].ratio < 3.3f, "ratio rounds cleanly");
    expect (std::abs (applied.ops[2].decayMs - 2345.0f) < 0.1f, "decay time rounds cleanly");

    expect (Parameters::programParameterName (0) == "A1  " + programTitle (0),
            "program parameter choice text");
    expect (Parameters::algorithmParameterName (0).contains ("DUAL STACK"),
            "algorithm parameter choice text");
}

void testStateRoundTrip()
{
    DummyProcessor source;
    Parameters sourceParameters (source);

    SoundSettings custom = presets()[24].sound;
    custom.program = 24;
    custom.algorithm = 6;
    custom.feedback = 0.61f;
    custom.reverb = 0.52f;
    custom.echo = 0.31f;
    custom.chorus = 0.22f;
    custom.master = 0.58f;
    custom.ops[1].ratio = 5.5f;
    custom.ops[1].level = 0.77f;
    custom.ops[1].attackMs = 750.0f;
    custom.ops[1].decayMs = 3200.0f;
    custom.ops[1].sustain = 0.41f;
    custom.ops[1].releaseMs = 1800.0f;
    sourceParameters.applySound (custom, custom.program);

    const auto saved = sourceParameters.snapshot();
    const auto state = sourceParameters.apvts.copyState();
    expect (state.isValid(), "value tree state is valid");

    const auto xml = state.createXml();
    expect (xml != nullptr, "value tree state serialises to XML");

    if (xml == nullptr)
        return;

    const auto parsed = juce::ValueTree::fromXml (*xml);

    DummyProcessor restored;
    Parameters restoredParameters (restored);
    expect (parsed.isValid() && parsed.hasType (restoredParameters.apvts.state.getType()),
            "serialised state carries the LeDigit parameters root tag");

    restoredParameters.apvts.replaceState (parsed);
    const auto restoredSnapshot = restoredParameters.snapshot();

    expect (restoredSnapshot.program == saved.program, "state restore keeps the program slot");
    expect (sameSound (restoredSnapshot, saved), "state restore preserves every sound parameter");

    if (const auto* programParam = restored.getParameters()[0])
        expect (programParam->getCurrentValueAsText().contains ("D1"),
                "restored program parameter reports the stored slot");
}

bool bufferIsFinite (const juce::AudioBuffer<float>& buffer)
{
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
    {
        const auto* data = buffer.getReadPointer (channel);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
            if (! std::isfinite (data[sample]) || std::abs (data[sample]) > 1.0001f)
                return false;
    }

    return true;
}

void accumulateEnergy (const juce::AudioBuffer<float>& buffer, double& sumSquares)
{
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
    {
        const auto* data = buffer.getReadPointer (channel);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
            sumSquares += static_cast<double> (data[sample]) * data[sample];
    }
}

void testSoundEngine()
{
    const auto& firstSound = presets()[0].sound;
    const auto& secondSound = presets()[13].sound;

    SoundEngine engine;
    expect (! engine.isRunning(), "engine is stopped before prepare");
    engine.prepare (48000.0, 512);
    expect (engine.isRunning(), "engine is running after prepare");
    expect (std::abs (engine.preparedSampleRate() - 48000.0) < 1.0e-6, "engine reports host sample rate");

    juce::AudioBuffer<float> buffer (2, 512);
    juce::MidiBuffer noteOn;
    noteOn.addEvent (juce::MidiMessage::noteOn (1, 60, 0.9f), 0);
    engine.process (buffer, noteOn, firstSound);

    expect (engine.activeVoiceCount() == 1, "note on increments active notes");
    expect (bufferIsFinite (buffer), "first render is finite and limited");
    expect (engine.outputPeak() > 0.001f, "first render reports output peak");

    double sumSquares = 0.0;
    accumulateEnergy (buffer, sumSquares);

    for (int block = 0; block < 32; ++block)
    {
        juce::MidiBuffer empty;
        engine.process (buffer, empty, firstSound);
        expect (bufferIsFinite (buffer), "steady render stays finite and limited");
        accumulateEnergy (buffer, sumSquares);
    }

    const auto rms = std::sqrt (sumSquares / (2.0 * 33.0 * 512.0));
    expect (rms > 0.0005, "note renders audible energy");

    // Sustain pedal holds note-offs until released.
    juce::MidiBuffer sustainDown;
    sustainDown.addEvent (juce::MidiMessage::controllerEvent (1, 64, 127), 0);
    engine.process (buffer, sustainDown, firstSound);

    juce::MidiBuffer noteOff;
    noteOff.addEvent (juce::MidiMessage::noteOff (1, 60), 0);
    engine.process (buffer, noteOff, firstSound);
    expect (engine.activeVoiceCount() == 1, "sustain pedal holds released notes");

    juce::MidiBuffer sustainUp;
    sustainUp.addEvent (juce::MidiMessage::controllerEvent (1, 64, 0), 0);
    engine.process (buffer, sustainUp, firstSound);
    expect (engine.activeVoiceCount() == 0, "sustain release ends held notes");

    // Pitch bend, note on, then all-notes-off.
    juce::MidiBuffer bendAndNote;
    bendAndNote.addEvent (juce::MidiMessage::pitchWheel (1, 14000), 0);
    bendAndNote.addEvent (juce::MidiMessage::noteOn (1, 67, 0.8f), 10);
    engine.process (buffer, bendAndNote, firstSound);
    expect (engine.activeVoiceCount() == 1, "second note is active");
    expect (bufferIsFinite (buffer), "pitch bend render is finite");

    juce::MidiBuffer allOff;
    allOff.addEvent (juce::MidiMessage::controllerEvent (1, 123, 0), 0);
    engine.process (buffer, allOff, firstSound);
    expect (engine.activeVoiceCount() == 0, "all-notes-off clears active notes");

    // Program reload while silent, then play through the new patch.
    juce::MidiBuffer reloadNote;
    reloadNote.addEvent (juce::MidiMessage::noteOn (1, 72, 0.85f), 0);
    engine.process (buffer, reloadNote, secondSound);
    expect (bufferIsFinite (buffer), "program reload renders cleanly");

    sumSquares = 0.0;
    for (int block = 0; block < 16; ++block)
    {
        juce::MidiBuffer empty;
        engine.process (buffer, empty, secondSound);
        expect (bufferIsFinite (buffer), "reloaded patch stays finite");
        accumulateEnergy (buffer, sumSquares);
    }

    expect (std::sqrt (sumSquares / (2.0 * 16.0 * 512.0)) > 0.0002,
            "reloaded patch produces audio");

    // Panic request silences held notes on the next block.
    expect (engine.activeVoiceCount() == 1, "note is active before panic");
    engine.requestPanic();
    juce::MidiBuffer empty;
    engine.process (buffer, empty, secondSound);
    expect (engine.activeVoiceCount() == 0, "panic clears active notes");

    // Mono output support and non-48 kHz host resampling.
    engine.release();
    expect (! engine.isRunning(), "engine stops after release");
    engine.prepare (44100.0, 256);
    expect (engine.isRunning(), "engine restarts at 44.1 kHz");

    juce::AudioBuffer<float> monoBuffer (1, 256);
    juce::MidiBuffer monoNote;
    monoNote.addEvent (juce::MidiMessage::noteOn (1, 60, 0.8f), 0);
    engine.process (monoBuffer, monoNote, firstSound);
    expect (bufferIsFinite (monoBuffer), "mono render is finite and limited");

    sumSquares = 0.0;
    for (int block = 0; block < 20; ++block)
    {
        juce::MidiBuffer noMidi;
        engine.process (monoBuffer, noMidi, firstSound);
        expect (bufferIsFinite (monoBuffer), "44.1 kHz mono render stays finite");
        accumulateEnergy (monoBuffer, sumSquares);
    }

    expect (std::sqrt (sumSquares / (20.0 * 256.0)) > 0.0002,
            "resampled 44.1 kHz render produces audio");

    engine.release();
    expect (! engine.isRunning(), "engine stops after final release");
}
} // namespace

int main()
{
    testPresets();
    testAlgorithms();
    testFeedbackMapping();
    testParameters();
    testStateRoundTrip();
    testSoundEngine();

    if (failures > 0)
    {
        std::cerr << failures << " test(s) failed.\n";
        return 1;
    }

    std::cout << "All LeDigit checks passed.\n";
    return 0;
}
