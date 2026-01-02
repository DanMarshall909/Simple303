#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

class RotaryDial : public juce::Component,
                   private juce::Slider::Listener
{
public:
    RotaryDial(const juce::String& labelText,
               float minValue,
               float maxValue,
               float defaultValue,
               float skewMidPoint = 0.5f);
    
    ~RotaryDial() override;
    
    void resized() override;
    
    // Get the slider to attach listeners or get values
    juce::Slider& getSlider() { return slider; }

    void setParameterIndex(int index) { parameterIndex = index; }
    int getParameterIndex() const { return parameterIndex; }
    
    // Set a callback for value changes
    std::function<void(float)> onValueChange;
    
private:
    juce::Slider slider;
    juce::Label label;
    int parameterIndex {-1};
    
    void sliderValueChanged(juce::Slider* s) override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RotaryDial)
};
