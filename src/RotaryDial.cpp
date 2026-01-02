#include "RotaryDial.h"

RotaryDial::RotaryDial(const juce::String& labelText,
                       float minValue,
                       float maxValue,
                       float defaultValue,
                       float skewMidPoint)
{
    // Configure slider
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setRange(minValue, maxValue);
    slider.setValue(defaultValue);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 45, 15);
    slider.setSkewFactorFromMidPoint(skewMidPoint);
    
    // Style the slider
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::orange);
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::darkgrey);
    slider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::darkgrey);
    slider.setColour(juce::Slider::thumbColourId, juce::Colours::orange);
    
    slider.addListener(this);
    addAndMakeVisible(slider);
    
    // Configure label
    label.setText(labelText, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.attachToComponent(&slider, false);
    addAndMakeVisible(label);
}

RotaryDial::~RotaryDial()
{
}

void RotaryDial::resized()
{
    slider.setBounds(getLocalBounds());
}

void RotaryDial::sliderValueChanged(juce::Slider* s)
{
    if (s == &slider && onValueChange)
    {
        onValueChange(slider.getValue());
    }
}
