#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "Synth/Voice.h"

class Simple303Processor : public juce::AudioProcessor
{
public:
    Simple303Processor();
    ~Simple303Processor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Simple 303"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int index) override {}
    const juce::String getProgramName(int index) override { return "Default"; }
    void changeProgramName(int index, const juce::String& newName) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Parameter accessors
    float getWaveform() const { return *waveformParam; }
    float getPulseWidth() const { return *pulseWidthParam; }
    float getFilterCutoff() const { return *filterCutoffParam; }
    float getFilterResonance() const { return *filterResonanceParam; }
    float getAttack() const { return *attackParam; }
    float getRelease() const { return *releaseParam; }
    float getFilterEnvAmount() const { return *filterEnvAmountParam; }
    float getSlideTime() const { return *slideTimeParam; }

private:
    static const int NUM_VOICES = 1; // 303 is monophonic
    Voice voices[NUM_VOICES];

    // Parameters
    juce::AudioParameterInt* waveformParam;
    juce::AudioParameterFloat* pulseWidthParam;
    juce::AudioParameterFloat* filterCutoffParam;
    juce::AudioParameterFloat* filterResonanceParam;
    juce::AudioParameterFloat* attackParam;
    juce::AudioParameterFloat* releaseParam;
    juce::AudioParameterFloat* filterEnvAmountParam;
    juce::AudioParameterFloat* slideTimeParam;
    juce::AudioParameterBool* slideToggleParam;

    // MIDI CC mappings (industry standard)
    bool slideToggleState = false;
    int lastNoteNumber = -1;
    bool lastNoteIsActive = false;

    static const int SLIDE_TIME_CC = 5;    // CC 5 for slide/portamento time
    static const int SLIDE_CC = 65;        // CC 65 for slide/portamento toggle
    static const int RESONANCE_CC = 71;    // CC 71 for filter resonance
    static const int RELEASE_CC = 72;      // CC 72 for release time
    static const int ATTACK_CC = 73;       // CC 73 for attack time
    static const int CUTOFF_CC = 74;       // CC 74 for filter cutoff

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Simple303Processor)
};
