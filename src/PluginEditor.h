#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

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
    juce::Slider pulseWidthSlider;
    juce::Slider filterCutoffSlider;
    juce::Slider filterResonanceSlider;
    juce::Slider attackSlider;
    juce::Slider releaseSlider;
    juce::Slider filterEnvAmountSlider;
    juce::Slider slideTimeSlider;

    // Labels
    juce::Label waveformLabel;
    juce::Label slideToggleLabel;
    juce::Label pulseWidthLabel;
    juce::Label filterCutoffLabel;
    juce::Label filterResonanceLabel;
    juce::Label attackLabel;
    juce::Label releaseLabel;
    juce::Label filterEnvAmountLabel;
    juce::Label slideTimeLabel;
    juce::Label titleLabel;

    void sliderValueChanged(juce::Slider* slider) override;
    void comboBoxChanged(juce::ComboBox* comboBox) override;
    void buttonClicked(juce::Button* button) override;

    void setupSlider(juce::Slider& slider, float min, float max, float defaultValue,
                     juce::Label& label, const juce::String& labelText);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Simple303Editor)
};
