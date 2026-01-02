#include "PluginEditor.h"

Simple303Editor::Simple303Editor(Simple303Processor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    setSize(800, 550);

    // Title
    titleLabel.setText("Simple 303", juce::dontSendNotification);
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setFont(juce::Font(24.0f, juce::Font::bold));
    addAndMakeVisible(titleLabel);

    // Waveform selector
    waveformBox.addItem("Sawtooth", 1);
    waveformBox.addItem("Square", 2);
    waveformBox.setSelectedId(1, juce::dontSendNotification);
    waveformBox.addListener(this);
    addAndMakeVisible(waveformBox);

    waveformLabel.setText("Waveform", juce::dontSendNotification);
    waveformLabel.attachToComponent(&waveformBox, true);

    // Slide toggle button
    slideToggleButton.setButtonText("Slide");
    slideToggleButton.setColour(juce::ToggleButton::tickColourId, juce::Colours::orange);
    slideToggleButton.addListener(this);
    addAndMakeVisible(slideToggleButton);

    slideToggleLabel.setText("Slide Enable", juce::dontSendNotification);
    slideToggleLabel.attachToComponent(&slideToggleButton, true);

    // Initialize all sliders
    initializeSliders();

    // Initialize slider values from parameters
    auto params = processorRef.getParameters();
    if (params.size() >= 9)
    {
        waveformBox.setSelectedId(dynamic_cast<juce::AudioParameterInt*>(params[0])->get() + 1);
        for (size_t i = 0; i < sliders.size(); ++i)
        {
            sliders[i].setValue(dynamic_cast<juce::AudioParameterFloat*>(params[i + 1])->get());
        }
        slideToggleButton.setToggleState(dynamic_cast<juce::AudioParameterBool*>(params[8])->get(),
                                         juce::dontSendNotification);
    }
}

Simple303Editor::~Simple303Editor()
{
}

void Simple303Editor::initializeSliders()
{
    sliderInfo = {{
        {0.1f, 0.9f, 0.5f, 0.5f, "Pulse Width"},
        {100.0f, 15000.0f, 1000.0f, 2000.0f, "Filter Cutoff"},
        {0.0f, 1.0f, 0.7f, 0.5f, "Resonance"},
        {1.0f, 100.0f, 5.0f, 10.0f, "Attack (ms)"},
        {1.0f, 1000.0f, 100.0f, 100.0f, "Release (ms)"},
        {0.0f, 1.0f, 1.0f, 0.5f, "Filter Env Amount"},
        {0.0f, 500.0f, 60.0f, 100.0f, "Slide (ms)"},
    }};

    for (size_t i = 0; i < sliders.size(); ++i)
    {
        auto& slider = sliders[i];
        auto& label = dialLabels[i];
        auto& info = sliderInfo[i];

        // Configure slider
        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setRange(info.minVal, info.maxVal);
        slider.setValue(info.defaultVal);
        slider.addListener(this);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 45, 15);

        // Style the slider
        slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::orange);
        slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::darkgrey);
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
        slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::darkgrey);
        slider.setColour(juce::Slider::thumbColourId, juce::Colours::orange);

        slider.setSkewFactorFromMidPoint(info.skewMidPoint);

        addAndMakeVisible(slider);

        // Configure label
        label.setText(info.name, juce::dontSendNotification);
        label.attachToComponent(&slider, false);
    }
}

void Simple303Editor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1a1a1a));
    g.setColour(juce::Colours::white.withAlpha(0.1f));
    g.drawRect(getLocalBounds(), 1);
}

void Simple303Editor::resized()
{
    auto bounds = getLocalBounds().reduced(15);

    // Title at top
    titleLabel.setBounds(bounds.removeFromTop(50));

    auto margin = 10;

    // Control section at top: Waveform and Slide Toggle
    auto controlRow = bounds.removeFromTop(60);
    waveformBox.setBounds(controlRow.removeFromLeft(140));
    controlRow.removeFromLeft(margin);
    slideToggleButton.setBounds(controlRow.removeFromLeft(100));

    bounds.removeFromTop(margin);

    // Dial grid layout (3 columns x 3 rows)
    auto gridBounds = bounds.withTrimmedLeft(20).withTrimmedRight(20);

    int sliderIndex = 0;
    for (int row = 0; row < 3 && sliderIndex < static_cast<int>(sliders.size()); ++row)
    {
        auto dialSize = 70;
        auto rowBounds = gridBounds.removeFromTop(dialSize + 40);

        for (int col = 0; col < 3 && sliderIndex < static_cast<int>(sliders.size()); ++col)
        {
            sliders[sliderIndex].setBounds(rowBounds.removeFromLeft(dialSize));

            if (col < 2)
                rowBounds.removeFromLeft(margin);

            ++sliderIndex;
        }

        gridBounds.removeFromTop(margin);
    }
}

void Simple303Editor::sliderValueChanged(juce::Slider* slider)
{
    auto params = processorRef.getParameters();

    for (size_t i = 0; i < sliders.size(); ++i)
    {
        if (slider == &sliders[i])
        {
            dynamic_cast<juce::AudioParameterFloat*>(params[i + 1])->setValueNotifyingHost(slider->getValue());
            return;
        }
    }
}

void Simple303Editor::comboBoxChanged(juce::ComboBox* comboBox)
{
    auto params = processorRef.getParameters();

    if (comboBox == &waveformBox)
    {
        int waveformId = waveformBox.getSelectedId();
        if (waveformId > 0)
            dynamic_cast<juce::AudioParameterInt*>(params[0])->setValueNotifyingHost(waveformId - 1);
    }
}

void Simple303Editor::buttonClicked(juce::Button* button)
{
    auto params = processorRef.getParameters();

    if (button == &slideToggleButton)
    {
        dynamic_cast<juce::AudioParameterBool*>(params[8])
            ->setValueNotifyingHost(slideToggleButton.getToggleState());
    }
}
