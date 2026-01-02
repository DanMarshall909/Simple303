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

    // Pulse Width
    setupSlider(pulseWidthSlider, 0.1f, 0.9f, 0.5f, pulseWidthLabel, "Pulse Width");

    // Filter Cutoff
    setupSlider(filterCutoffSlider, 100.0f, 15000.0f, 1000.0f, filterCutoffLabel, "Filter Cutoff");
    filterCutoffSlider.setSkewFactorFromMidPoint(2000.0f);

    // Filter Resonance
    setupSlider(filterResonanceSlider, 0.0f, 1.0f, 0.7f, filterResonanceLabel, "Resonance");

    // Attack
    setupSlider(attackSlider, 1.0f, 100.0f, 5.0f, attackLabel, "Attack (ms)");
    attackSlider.setSkewFactorFromMidPoint(10.0f);

    // Release
    setupSlider(releaseSlider, 1.0f, 1000.0f, 100.0f, releaseLabel, "Release (ms)");
    releaseSlider.setSkewFactorFromMidPoint(100.0f);

    // Filter Envelope Amount
    setupSlider(filterEnvAmountSlider, 0.0f, 1.0f, 1.0f, filterEnvAmountLabel,
                "Filter Env Amount");

    // Slide Time
    setupSlider(slideTimeSlider, 0.0f, 500.0f, 60.0f, slideTimeLabel, "Slide (ms)");
    slideTimeSlider.setSkewFactorFromMidPoint(100.0f);

    // Initialize slider values from parameters
    auto params = processorRef.getParameters();
    if (params.size() >= 9)
    {
        waveformBox.setSelectedId(dynamic_cast<juce::AudioParameterInt*>(params[0])->get() + 1);
        pulseWidthSlider.setValue(dynamic_cast<juce::AudioParameterFloat*>(params[1])->get());
        filterCutoffSlider.setValue(dynamic_cast<juce::AudioParameterFloat*>(params[2])->get());
        filterResonanceSlider.setValue(dynamic_cast<juce::AudioParameterFloat*>(params[3])->get());
        attackSlider.setValue(dynamic_cast<juce::AudioParameterFloat*>(params[4])->get());
        releaseSlider.setValue(dynamic_cast<juce::AudioParameterFloat*>(params[5])->get());
        filterEnvAmountSlider.setValue(dynamic_cast<juce::AudioParameterFloat*>(params[6])->get());
        slideTimeSlider.setValue(dynamic_cast<juce::AudioParameterFloat*>(params[7])->get());
        slideToggleButton.setToggleState(dynamic_cast<juce::AudioParameterBool*>(params[8])->get(),
                                         juce::dontSendNotification);
    }
}

Simple303Editor::~Simple303Editor()
{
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
    auto dialSize = 70;
    auto labelHeight = 15;
    auto cellHeight = dialSize + labelHeight + margin;

    // Control section at top: Waveform and Slide Toggle
    auto controlRow = bounds.removeFromTop(60);
    waveformBox.setBounds(controlRow.removeFromLeft(140));
    controlRow.removeFromLeft(margin);
    slideToggleButton.setBounds(controlRow.removeFromLeft(100));

    bounds.removeFromTop(margin);

    // Dial grid layout (3 columns x 3 rows) with labels above
    auto gridBounds = bounds.withTrimmedLeft(20).withTrimmedRight(20);

    // Row 1: Pulse Width, Filter Cutoff, Filter Resonance
    auto row1 = gridBounds.removeFromTop(cellHeight);
    auto col1 = row1.removeFromLeft(dialSize);
    pulseWidthLabel.setBounds(col1.removeFromTop(labelHeight));
    pulseWidthSlider.setBounds(col1);
    row1.removeFromLeft(margin);

    auto col2 = row1.removeFromLeft(dialSize);
    filterCutoffLabel.setBounds(col2.removeFromTop(labelHeight));
    filterCutoffSlider.setBounds(col2);
    row1.removeFromLeft(margin);

    auto col3 = row1.removeFromLeft(dialSize);
    filterResonanceLabel.setBounds(col3.removeFromTop(labelHeight));
    filterResonanceSlider.setBounds(col3);

    gridBounds.removeFromTop(margin);

    // Row 2: Attack, Release, Filter Envelope Amount
    auto row2 = gridBounds.removeFromTop(cellHeight);
    auto col4 = row2.removeFromLeft(dialSize);
    attackLabel.setBounds(col4.removeFromTop(labelHeight));
    attackSlider.setBounds(col4);
    row2.removeFromLeft(margin);

    auto col5 = row2.removeFromLeft(dialSize);
    releaseLabel.setBounds(col5.removeFromTop(labelHeight));
    releaseSlider.setBounds(col5);
    row2.removeFromLeft(margin);

    auto col6 = row2.removeFromLeft(dialSize);
    filterEnvAmountLabel.setBounds(col6.removeFromTop(labelHeight));
    filterEnvAmountSlider.setBounds(col6);

    gridBounds.removeFromTop(margin);

    // Row 3: Slide Time
    auto row3 = gridBounds.removeFromTop(cellHeight);
    auto col7 = row3.removeFromLeft(dialSize);
    slideTimeLabel.setBounds(col7.removeFromTop(labelHeight));
    slideTimeSlider.setBounds(col7);
}

void Simple303Editor::sliderValueChanged(juce::Slider* slider)
{
    auto params = processorRef.getParameters();

    if (slider == &pulseWidthSlider)
        dynamic_cast<juce::AudioParameterFloat*>(params[1])->setValueNotifyingHost(pulseWidthSlider.getValue());
    else if (slider == &filterCutoffSlider)
        dynamic_cast<juce::AudioParameterFloat*>(params[2])->setValueNotifyingHost(filterCutoffSlider.getValue());
    else if (slider == &filterResonanceSlider)
        dynamic_cast<juce::AudioParameterFloat*>(params[3])->setValueNotifyingHost(filterResonanceSlider.getValue());
    else if (slider == &attackSlider)
        dynamic_cast<juce::AudioParameterFloat*>(params[4])->setValueNotifyingHost(attackSlider.getValue());
    else if (slider == &releaseSlider)
        dynamic_cast<juce::AudioParameterFloat*>(params[5])->setValueNotifyingHost(releaseSlider.getValue());
    else if (slider == &filterEnvAmountSlider)
        dynamic_cast<juce::AudioParameterFloat*>(params[6])->setValueNotifyingHost(filterEnvAmountSlider.getValue());
    else if (slider == &slideTimeSlider)
        dynamic_cast<juce::AudioParameterFloat*>(params[7])->setValueNotifyingHost(slideTimeSlider.getValue());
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

void Simple303Editor::setupSlider(juce::Slider& slider, float min, float max,
                                  float defaultValue, juce::Label& label,
                                  const juce::String& labelText)
{
    // Use rotary/radial dial style
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setRange(min, max);
    slider.setValue(defaultValue);
    slider.addListener(this);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 45, 15);

    // Style the dial
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::orange);
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::darkgrey);
    slider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::darkgrey);
    slider.setColour(juce::Slider::thumbColourId, juce::Colours::orange);

    addAndMakeVisible(slider);

    // Label above the control
    label.setText(labelText, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::Font(10.0f));
    label.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(label);
}
