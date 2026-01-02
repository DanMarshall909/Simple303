#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "RotaryDial.h"
#include <array>
#include <memory>

class Simple303Editor : public juce::AudioProcessorEditor,
                        private juce::ComboBox::Listener,
                        private juce::Button::Listener
{
public:
    Simple303Editor(Simple303Processor&);
    ~Simple303Editor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void attachDialToParam(RotaryDial& dial);

    Simple303Processor& processorRef;

    // UI Components
    juce::ComboBox waveformBox;
    juce::ToggleButton slideToggleButton;

    RotaryDial pulseWidthDial;
    RotaryDial filterCutoffDial;
    RotaryDial resonanceDial;
    RotaryDial attackDial;
    RotaryDial releaseDial;
    RotaryDial filterEnvAmountDial;
    RotaryDial slideDial;

    // Labels
    juce::Label waveformLabel;
    juce::Label slideToggleLabel;
    juce::Label titleLabel;

    void comboBoxChanged(juce::ComboBox* comboBox) override;
    void buttonClicked(juce::Button* button) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Simple303Editor)
};
