#include "PluginProcessor.h"

#include "PluginEditor.h"

namespace ledigit
{
LeDigitAudioProcessor::LeDigitAudioProcessor()
    : juce::AudioProcessor (BusesProperties()
                                .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this)
{
}

void LeDigitAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    engine.prepare (sampleRate, samplesPerBlock);
}

void LeDigitAudioProcessor::releaseResources()
{
    engine.release();
}

void LeDigitAudioProcessor::reset()
{
    engine.requestPanic();
}

bool LeDigitAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (! layouts.getMainInputChannelSet().isDisabled())
        return false;

    const auto output = layouts.getMainOutputChannelSet();
    return output == juce::AudioChannelSet::mono()
           || output == juce::AudioChannelSet::stereo();
}

void LeDigitAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                          juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    if (isPowered())
    {
        engine.process (buffer, midiMessages, parameters.snapshot());
    }
    else
    {
        // Keep the AMY render clock alive so effects and envelopes do not jump
        // when power returns, but ignore incoming notes and silence the output.
        const juce::MidiBuffer noMidi;
        engine.process (buffer, noMidi, parameters.snapshot());
        buffer.clear();
    }

    // This instrument does not generate MIDI output.
    midiMessages.clear();
}

void LeDigitAudioProcessor::setPowered (bool shouldBePowered) noexcept
{
    const bool next = shouldBePowered;
    const bool previous = powered.exchange (next, std::memory_order_relaxed);

    if (previous && ! next)
        engine.requestPanic();
}

juce::AudioProcessorEditor* LeDigitAudioProcessor::createEditor()
{
    return new LeDigitAudioProcessorEditor (*this);
}

int LeDigitAudioProcessor::getCurrentProgram()
{
    const auto* value = parameters.apvts.getRawParameterValue (ids::program);

    if (value == nullptr)
        return 0;

    return juce::jlimit (0, numPrograms - 1, juce::roundToInt (value->load (std::memory_order_relaxed)));
}

void LeDigitAudioProcessor::setCurrentProgram (int index)
{
    loadProgram (index);
}

const juce::String LeDigitAudioProcessor::getProgramName (int index)
{
    return programFullName (index);
}

void LeDigitAudioProcessor::changeProgramName (int, const juce::String&)
{
}

void LeDigitAudioProcessor::loadProgram (int programIndex)
{
    if (programIndex < 0 || programIndex >= numPrograms)
        return;

    parameters.applyProgram (programIndex);
}

void LeDigitAudioProcessor::stepProgram (int delta)
{
    const auto next = (getCurrentProgram() + delta + numPrograms) % numPrograms;
    loadProgram (next);
}

void LeDigitAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto state = parameters.apvts.copyState(); state.isValid())
        if (auto xml = state.createXml())
            copyXmlToBinary (*xml, destData);
}

void LeDigitAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
    {
        if (xml->hasTagName (parameters.apvts.state.getType()))
            parameters.apvts.replaceState (juce::ValueTree::fromXml (*xml));
    }

    engine.requestPanic();
}
} // namespace ledigit

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ledigit::LeDigitAudioProcessor();
}
