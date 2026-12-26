#include "Parameters.h"

#include <cmath>
#include <vector>

namespace ledigit
{
namespace ids
{
juce::String op (int opIndex, OpParam field)
{
    return "op" + juce::String (opIndex + 1) + "." + opFieldSuffix (field);
}

const char* opFieldSuffix (OpParam field)
{
    switch (field)
    {
        case OpParam::ratio:   return "ratio";
        case OpParam::level:   return "level";
        case OpParam::attack:  return "attack";
        case OpParam::decay:   return "decay";
        case OpParam::sustain: return "sustain";
        case OpParam::release: return "release";
    }

    return "level";
}

const char* opFieldLabel (OpParam field)
{
    switch (field)
    {
        case OpParam::ratio:   return "RATIO";
        case OpParam::level:   return "LEVEL";
        case OpParam::attack:  return "ATTACK";
        case OpParam::decay:   return "DECAY";
        case OpParam::sustain: return "SUSTAIN";
        case OpParam::release: return "RELEASE";
    }

    return "LEVEL";
}
} // namespace ids

namespace
{
constexpr float kMinTimeMs = 0.5f;
constexpr float kMaxTimeMs = 8000.0f;

float load (const std::atomic<float>* value) noexcept
{
    return value != nullptr ? value->load (std::memory_order_relaxed) : 0.0f;
}

juce::NormalisableRange<float> ratioRange()
{
    // Log-ish distribution so 1.00x sits close to the centre of the dial.
    return { 0.25f, 16.0f, 0.0f, 0.30f };
}

juce::NormalisableRange<float> timeRange()
{
    return { kMinTimeMs, kMaxTimeMs,
             [] (float start, float end, float proportion)
             {
                 const auto p = juce::jlimit (0.0f, 1.0f, proportion);
                 return start * std::pow (end / start, p);
             },
             [] (float start, float end, float value)
             {
                 const auto clamped = juce::jlimit (start, end, value);
                 return std::log (clamped / start) / std::log (end / start);
             } };
}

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

std::unique_ptr<juce::RangedAudioParameter> makeFloat (const juce::String& id,
                                                       const juce::String& name,
                                                       juce::NormalisableRange<float> range,
                                                       float defaultValue,
                                                       std::function<juce::String (float)> toText
                                                           = {})
{
    auto attributes = juce::AudioParameterFloatAttributes();

    if (toText != nullptr)
    {
        attributes = attributes.withStringFromValueFunction (
            [toText = std::move (toText)] (float value, int)
            {
                return toText (value);
            });
    }

    return std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { id, 1 }, name, range, defaultValue, attributes);
}

juce::String opDisplayName (int opIndex, OpParam field)
{
    return "Operator " + juce::String (opIndex + 1) + " "
           + juce::String (ids::opFieldLabel (field)).toLowerCase();
}

void setParameterValue (juce::AudioProcessorValueTreeState& apvts,
                        const juce::String& id, float realValue)
{
    if (auto* parameter = apvts.getParameter (id))
    {
        const auto normalised = parameter->getNormalisableRange().convertTo0to1 (realValue);
        parameter->setValueNotifyingHost (normalised);
    }
}
} // namespace

Parameters::Parameters (juce::AudioProcessor& processor)
    : apvts (processor, nullptr, "LeDigitParameters", createLayout())
{
    program = apvts.getRawParameterValue (ids::program);
    algorithm = apvts.getRawParameterValue (ids::algorithm);
    feedback = apvts.getRawParameterValue (ids::feedback);
    chorus = apvts.getRawParameterValue (ids::chorus);
    echo = apvts.getRawParameterValue (ids::echo);
    reverb = apvts.getRawParameterValue (ids::reverb);
    master = apvts.getRawParameterValue (ids::master);

    for (int opIndex = 0; opIndex < numOperators; ++opIndex)
    {
        const auto i = static_cast<size_t> (opIndex);

        operators[i][static_cast<size_t> (OpParam::ratio)] =
            apvts.getRawParameterValue (ids::op (opIndex, OpParam::ratio));
        operators[i][static_cast<size_t> (OpParam::level)] =
            apvts.getRawParameterValue (ids::op (opIndex, OpParam::level));
        operators[i][static_cast<size_t> (OpParam::attack)] =
            apvts.getRawParameterValue (ids::op (opIndex, OpParam::attack));
        operators[i][static_cast<size_t> (OpParam::decay)] =
            apvts.getRawParameterValue (ids::op (opIndex, OpParam::decay));
        operators[i][static_cast<size_t> (OpParam::sustain)] =
            apvts.getRawParameterValue (ids::op (opIndex, OpParam::sustain));
        operators[i][static_cast<size_t> (OpParam::release)] =
            apvts.getRawParameterValue (ids::op (opIndex, OpParam::release));
    }
}

SoundSettings Parameters::snapshot() const noexcept
{
    SoundSettings result;

    result.program = juce::jlimit (0, numPrograms - 1, juce::roundToInt (load (program)));
    result.algorithm = juce::jlimit (0, numAlgorithms - 1, juce::roundToInt (load (algorithm)));
    result.feedback = load (feedback);
    result.reverb = load (reverb);
    result.echo = load (echo);
    result.chorus = load (chorus);
    result.master = load (master);

    for (int opIndex = 0; opIndex < numOperators; ++opIndex)
    {
        const auto i = static_cast<size_t> (opIndex);
        auto& op = result.ops[i];

        op.ratio = load (operators[i][static_cast<size_t> (OpParam::ratio)]);
        op.level = load (operators[i][static_cast<size_t> (OpParam::level)]);
        op.attackMs = load (operators[i][static_cast<size_t> (OpParam::attack)]);
        op.decayMs = load (operators[i][static_cast<size_t> (OpParam::decay)]);
        op.sustain = load (operators[i][static_cast<size_t> (OpParam::sustain)]);
        op.releaseMs = load (operators[i][static_cast<size_t> (OpParam::release)]);
    }

    return result;
}

juce::String Parameters::programParameterName (int programIndex)
{
    return choiceName (juce::jlimit (0, numPrograms - 1, programIndex));
}

juce::String Parameters::algorithmParameterName (int algorithmIndex)
{
    const auto index = juce::jlimit (0, numAlgorithms - 1, algorithmIndex);
    return juce::String (index + 1).paddedLeft ('0', 2) + "  " + algorithms()[static_cast<size_t> (index)].name;
}

juce::AudioProcessorValueTreeState::ParameterLayout Parameters::createLayout()
{
    const auto& defaults = presets()[0].sound;

    std::vector<std::unique_ptr<juce::RangedAudioParameter>> items;

    juce::StringArray programs;

    for (int programIndex = 0; programIndex < numPrograms; ++programIndex)
        programs.add (programParameterName (programIndex));

    juce::StringArray algorithmNames;

    for (int algorithmIndex = 0; algorithmIndex < numAlgorithms; ++algorithmIndex)
        algorithmNames.add (algorithmParameterName (algorithmIndex));

    items.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { ids::program, 1 }, "Program", programs, 0));

    items.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { ids::algorithm, 1 }, "Algorithm", algorithmNames, defaults.algorithm));

    items.push_back (makeFloat (ids::feedback, "Feedback", { 0.0f, 1.0f }, defaults.feedback, formatPercent));
    items.push_back (makeFloat (ids::chorus, "Chorus", { 0.0f, 1.0f }, defaults.chorus, formatPercent));
    items.push_back (makeFloat (ids::echo, "Echo", { 0.0f, 1.0f }, defaults.echo, formatPercent));
    items.push_back (makeFloat (ids::reverb, "Reverb", { 0.0f, 1.0f }, defaults.reverb, formatPercent));
    items.push_back (makeFloat (ids::master, "Master", { 0.0f, 1.0f }, defaults.master, formatPercent));

    for (int opIndex = 0; opIndex < numOperators; ++opIndex)
    {
        const auto& op = defaults.ops[static_cast<size_t> (opIndex)];

        items.push_back (makeFloat (ids::op (opIndex, OpParam::ratio),
                                    opDisplayName (opIndex, OpParam::ratio),
                                    ratioRange(), op.ratio, formatRatio));

        items.push_back (makeFloat (ids::op (opIndex, OpParam::level),
                                    opDisplayName (opIndex, OpParam::level),
                                    { 0.0f, 1.0f }, op.level, formatPercent));

        items.push_back (makeFloat (ids::op (opIndex, OpParam::attack),
                                    opDisplayName (opIndex, OpParam::attack),
                                    timeRange(), op.attackMs, formatTime));

        items.push_back (makeFloat (ids::op (opIndex, OpParam::decay),
                                    opDisplayName (opIndex, OpParam::decay),
                                    timeRange(), op.decayMs, formatTime));

        items.push_back (makeFloat (ids::op (opIndex, OpParam::sustain),
                                    opDisplayName (opIndex, OpParam::sustain),
                                    { 0.0f, 1.0f }, op.sustain, formatPercent));

        items.push_back (makeFloat (ids::op (opIndex, OpParam::release),
                                    opDisplayName (opIndex, OpParam::release),
                                    timeRange(), op.releaseMs, formatTime));
    }

    return { items.begin(), items.end() };
}

void Parameters::applyProgram (int programIndex)
{
    const auto index = juce::jlimit (0, numPrograms - 1, programIndex);
    applySound (presets()[static_cast<size_t> (index)].sound, index);
}

void Parameters::applySound (const SoundSettings& sound, int programIndex)
{
    const auto index = juce::jlimit (0, numPrograms - 1, programIndex);

    setParameterValue (apvts, ids::algorithm, static_cast<float> (juce::jlimit (0, numAlgorithms - 1, sound.algorithm)));
    setParameterValue (apvts, ids::feedback, sound.feedback);
    setParameterValue (apvts, ids::chorus, sound.chorus);
    setParameterValue (apvts, ids::echo, sound.echo);
    setParameterValue (apvts, ids::reverb, sound.reverb);
    setParameterValue (apvts, ids::master, sound.master);

    for (int opIndex = 0; opIndex < numOperators; ++opIndex)
    {
        const auto& op = sound.ops[static_cast<size_t> (opIndex)];

        setParameterValue (apvts, ids::op (opIndex, OpParam::ratio), op.ratio);
        setParameterValue (apvts, ids::op (opIndex, OpParam::level), op.level);
        setParameterValue (apvts, ids::op (opIndex, OpParam::attack), op.attackMs);
        setParameterValue (apvts, ids::op (opIndex, OpParam::decay), op.decayMs);
        setParameterValue (apvts, ids::op (opIndex, OpParam::sustain), op.sustain);
        setParameterValue (apvts, ids::op (opIndex, OpParam::release), op.releaseMs);
    }

    // Program is written last so the audio thread never observes a new program
    // slot paired with stale operator values for longer than one block.
    setParameterValue (apvts, ids::program, static_cast<float> (index));
}
} // namespace ledigit
