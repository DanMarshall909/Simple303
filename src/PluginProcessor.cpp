#include "PluginProcessor.h"
#include "PluginEditor.h"

Simple303Processor::Simple303Processor()
    : AudioProcessor(BusesProperties()
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    addParameter(waveformParam = new juce::AudioParameterInt(
        juce::ParameterID("waveform", 1), "Waveform", 0, 1, 0));

    addParameter(pulseWidthParam = new juce::AudioParameterFloat(
        juce::ParameterID("pulseWidth", 1), "Pulse Width",
        juce::NormalisableRange<float>(0.1f, 0.9f), 0.5f));

    addParameter(filterCutoffParam = new juce::AudioParameterFloat(
        juce::ParameterID("filterCutoff", 1), "Filter Cutoff",
        juce::NormalisableRange<float>(100.0f, 15000.0f), 1000.0f));

    addParameter(filterResonanceParam = new juce::AudioParameterFloat(
        juce::ParameterID("filterResonance", 1), "Filter Resonance",
        juce::NormalisableRange<float>(0.0f, 1.0f), 0.7f));

    addParameter(attackParam = new juce::AudioParameterFloat(
        juce::ParameterID("attack", 1), "Attack",
        juce::NormalisableRange<float>(1.0f, 100.0f), 5.0f));

    addParameter(releaseParam = new juce::AudioParameterFloat(
        juce::ParameterID("release", 1), "Release",
        juce::NormalisableRange<float>(1.0f, 1000.0f), 100.0f));

    addParameter(filterEnvAmountParam = new juce::AudioParameterFloat(
        juce::ParameterID("filterEnvAmount", 1), "Filter Envelope",
        juce::NormalisableRange<float>(0.0f, 1.0f), 1.0f));

    addParameter(slideTimeParam = new juce::AudioParameterFloat(
        juce::ParameterID("slideTime", 1), "Slide Time",
        juce::NormalisableRange<float>(0.0f, 500.0f), 60.0f));

    addParameter(slideToggleParam = new juce::AudioParameterBool(
        juce::ParameterID("slideToggle", 1), "Slide Toggle", false));
}

Simple303Processor::~Simple303Processor()
{
}

void Simple303Processor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    for (int i = 0; i < NUM_VOICES; i++)
    {
        voices[i].setSampleRate(sampleRate);
    }
}

void Simple303Processor::releaseResources()
{
}

void Simple303Processor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    buffer.clear();

    // Update parameters
    for (int i = 0; i < NUM_VOICES; i++)
    {
        voices[i].setWaveform(static_cast<int>(*waveformParam));
        voices[i].setPulseWidth(*pulseWidthParam);
        voices[i].setFilterCutoff(*filterCutoffParam);
        voices[i].setFilterResonance(*filterResonanceParam);
        voices[i].setAttack(*attackParam);
        voices[i].setRelease(*releaseParam);
        voices[i].setFilterEnvAmount(*filterEnvAmountParam);
        voices[i].setSlideTime(*slideTimeParam);
        voices[i].setSlideEnabled(*slideToggleParam);
    }

    // Process MIDI
    int voiceIndex = 0;
    for (auto metadata : midiMessages)
    {
        auto msg = metadata.getMessage();

        if (msg.isNoteOn())
        {
            // Legato slide detection: if previous note is still active, enable slide
            bool legatoSlide = lastNoteIsActive;

            if (legatoSlide)
                voices[voiceIndex].setSlideEnabled(true);
            else
                voices[voiceIndex].setSlideEnabled(*slideToggleParam);

            voices[voiceIndex].noteOn(msg.getNoteNumber(), msg.getVelocity() / 127.0f);

            lastNoteNumber = msg.getNoteNumber();
            lastNoteIsActive = true;
        }
        else if (msg.isNoteOff())
        {
            if (msg.getNoteNumber() == lastNoteNumber)
                lastNoteIsActive = false;

            voices[voiceIndex].noteOff();
        }
        else if (msg.isController())
        {
            int cc = msg.getControllerNumber();
            float value = msg.getControllerValue() / 127.0f; // Normalize 0-127 to 0-1

            if (cc == SLIDE_TIME_CC)
            {
                // CC 5: Portamento Time (0-500ms)
                float slideMs = value * 500.0f;
                slideTimeParam->setValueNotifyingHost(slideMs);
            }
            else if (cc == SLIDE_CC)
            {
                // CC 65: Slide toggle (value >= 64 enables slide)
                slideToggleState = value >= 0.5f;
                slideToggleParam->setValueNotifyingHost(slideToggleState);
                // Only apply if legato is not active
                if (!lastNoteIsActive)
                    voices[voiceIndex].setSlideEnabled(slideToggleState);
            }
            else if (cc == ATTACK_CC)
            {
                // CC 73: Attack Time (1-100ms)
                float attackMs = 1.0f + (value * 99.0f);
                attackParam->setValueNotifyingHost(attackMs);
            }
            else if (cc == RELEASE_CC)
            {
                // CC 72: Release Time (1-1000ms)
                float releaseMs = 1.0f + (value * 999.0f);
                releaseParam->setValueNotifyingHost(releaseMs);
            }
            else if (cc == CUTOFF_CC)
            {
                // CC 74: Filter Cutoff (100Hz-15kHz)
                float modCutoff = 100.0f + (value * 14900.0f);
                filterCutoffParam->setValueNotifyingHost(modCutoff);
            }
            else if (cc == RESONANCE_CC)
            {
                // CC 71: Filter Resonance (0.0-1.0)
                filterResonanceParam->setValueNotifyingHost(value);
            }
        }
    }

    // Process audio
    auto* channelL = buffer.getWritePointer(0);
    auto* channelR = buffer.getWritePointer(1);

    for (int sample = 0; sample < buffer.getNumSamples(); sample++)
    {
        float output = 0.0f;
        for (int i = 0; i < NUM_VOICES; i++)
        {
            output += voices[i].processSample();
        }
        output *= 0.5f; // Prevent clipping

        channelL[sample] = output;
        channelR[sample] = output;
    }
}

juce::AudioProcessorEditor* Simple303Processor::createEditor()
{
    return new Simple303Editor(*this);
}

void Simple303Processor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = std::make_unique<juce::XmlElement>("Simple303");

    state->setAttribute("waveform", (int)*waveformParam);
    state->setAttribute("pulseWidth", (double)*pulseWidthParam);
    state->setAttribute("filterCutoff", (double)*filterCutoffParam);
    state->setAttribute("filterResonance", (double)*filterResonanceParam);
    state->setAttribute("attack", (double)*attackParam);
    state->setAttribute("release", (double)*releaseParam);
    state->setAttribute("filterEnvAmount", (double)*filterEnvAmountParam);
    state->setAttribute("slideTime", (double)*slideTimeParam);
    state->setAttribute("slideToggle", (bool)*slideToggleParam);

    copyXmlToBinary(*state, destData);
}

void Simple303Processor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr && xmlState->hasTagName("Simple303"))
    {
        *waveformParam = xmlState->getIntAttribute("waveform", 0);
        *pulseWidthParam = static_cast<float>(xmlState->getDoubleAttribute("pulseWidth", 0.5));
        *filterCutoffParam = static_cast<float>(xmlState->getDoubleAttribute("filterCutoff", 1000.0));
        *filterResonanceParam = static_cast<float>(xmlState->getDoubleAttribute("filterResonance", 0.7));
        *attackParam = static_cast<float>(xmlState->getDoubleAttribute("attack", 5.0));
        *releaseParam = static_cast<float>(xmlState->getDoubleAttribute("release", 100.0));
        *filterEnvAmountParam = static_cast<float>(xmlState->getDoubleAttribute("filterEnvAmount", 1.0));
        *slideTimeParam = static_cast<float>(xmlState->getDoubleAttribute("slideTime", 60.0));
        *slideToggleParam = xmlState->getBoolAttribute("slideToggle", false);
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Simple303Processor();
}
