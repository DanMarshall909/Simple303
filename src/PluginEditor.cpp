#include "PluginEditor.h"

Simple303Editor::Simple303Editor(Simple303Processor& p)
    : AudioProcessorEditor(&p), processorRef(p),
      pulseWidthDial("Pulse Width", 0.1f, 0.9f, 0.5f, 0.5f),
      filterCutoffDial("Filter Cutoff", 100.0f, 15000.0f, 1000.0f, 2000.0f),
      resonanceDial("Resonance", 0.0f, 1.0f, 0.7f, 0.5f),
      attackDial("Attack (ms)", 1.0f, 100.0f, 5.0f, 10.0f),
      releaseDial("Release (ms)", 1.0f, 1000.0f, 100.0f, 100.0f),
      filterEnvAmountDial("Filter Env Amount", 0.0f, 1.0f, 1.0f, 0.5f),
      slideDial("Slide (ms)", 0.0f, 500.0f, 60.0f, 100.0f)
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

    // Set up rotary dials
    auto params = processorRef.getParameters();

    pulseWidthDial.setParameterIndex(1);
    filterCutoffDial.setParameterIndex(2);
    resonanceDial.setParameterIndex(3);
    attackDial.setParameterIndex(4);
    releaseDial.setParameterIndex(5);
    filterEnvAmountDial.setParameterIndex(6);
    slideDial.setParameterIndex(7);

    attachDialToParam(pulseWidthDial);
    attachDialToParam(filterCutoffDial);
    attachDialToParam(resonanceDial);
    attachDialToParam(attackDial);
    attachDialToParam(releaseDial);
    attachDialToParam(filterEnvAmountDial);
    attachDialToParam(slideDial);

    // Initialize values from parameters
    if (params.size() >= 9)
    {
        waveformBox.setSelectedId(dynamic_cast<juce::AudioParameterInt*>(params[0])->get() + 1);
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

    // Control section at top: Waveform and Slide Toggle
    auto controlRow = bounds.removeFromTop(60);
    waveformBox.setBounds(controlRow.removeFromLeft(140));
    controlRow.removeFromLeft(margin);
    slideToggleButton.setBounds(controlRow.removeFromLeft(100));

    bounds.removeFromTop(margin);

    // Dial grid layout (3 columns x 3 rows)
    auto gridBounds = bounds.withTrimmedLeft(20).withTrimmedRight(20);

    auto dialSize = 70;

    // Row 1
    auto row1 = gridBounds.removeFromTop(dialSize + 40);
    pulseWidthDial.setBounds(row1.removeFromLeft(dialSize));
    row1.removeFromLeft(margin);
    filterCutoffDial.setBounds(row1.removeFromLeft(dialSize));
    row1.removeFromLeft(margin);
    resonanceDial.setBounds(row1.removeFromLeft(dialSize));

    gridBounds.removeFromTop(margin);

    // Row 2
    auto row2 = gridBounds.removeFromTop(dialSize + 40);
    attackDial.setBounds(row2.removeFromLeft(dialSize));
    row2.removeFromLeft(margin);
    releaseDial.setBounds(row2.removeFromLeft(dialSize));
    row2.removeFromLeft(margin);
    filterEnvAmountDial.setBounds(row2.removeFromLeft(dialSize));

    gridBounds.removeFromTop(margin);

    // Row 3
    auto row3 = gridBounds.removeFromTop(dialSize + 40);
    slideDial.setBounds(row3.removeFromLeft(dialSize));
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

void Simple303Editor::attachDialToParam(RotaryDial& dial)
{
    auto paramIndex = dial.getParameterIndex();
    auto params = processorRef.getParameters();
    if (paramIndex < 0 || paramIndex >= params.size())
        return;

    if (auto* floatParam = dynamic_cast<juce::AudioParameterFloat*>(params[paramIndex]))
    {
        dial.onValueChange = [floatParam](float value) {
            floatParam->setValueNotifyingHost(value);
        };
        dial.getSlider().setValue(floatParam->get());
    }

    addAndMakeVisible(dial);
}
