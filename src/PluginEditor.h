#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include <array>

class Simple303Editor : public juce::AudioProcessorEditor,
                        private juce::Slider::Listener,
                        private juce::ComboBox::Listener,
                        private juce::Button::Listener
{
public:
    Simple303Editor(Simple303Processor&);
    ~Simple303Editor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    Simple303Processor& processorRef;

    // UI Components
    juce::ComboBox waveformBox;
    juce::ToggleButton slideToggleButton;
    std::array<juce::Slider, 7> sliders;
    std::array<juce::Label, 7> dialLabels;

    // Labels
    juce::Label waveformLabel;
    juce::Label slideToggleLabel;
    juce::Label titleLabel;

    // Slider metadata
    struct SliderInfo {
        float minVal, maxVal, defaultVal, skewMidPoint;
        const char* name;
    };
    std::array<SliderInfo, 7> sliderInfo;

    void sliderValueChanged(juce::Slider* slider) override;
    void comboBoxChanged(juce::ComboBox* comboBox) override;
    void buttonClicked(juce::Button* button) override;

    void initializeSliders();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Simple303Editor)
};
