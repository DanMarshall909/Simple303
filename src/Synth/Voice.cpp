#include "Voice.h"
#include <cmath>

void Voice::setSampleRate(float sr)
{
    sampleRate = sr;
    osc.setSampleRate(sr);
    filter.setSampleRate(sr);
    ampEnv.setSampleRate(sr);
    filterEnv.setSampleRate(sr);
}

float Voice::midiToFrequency(int midiNote)
{
    return 440.0f * std::pow(2.0f, (midiNote - 69.0f) / 12.0f);
}

void Voice::noteOn(int midiNote, float velocity)
{
    midiVelocity = velocity;
    targetFrequency = midiToFrequency(midiNote);

    // Only apply slide if enabled and not first note
    if (!slideEnabled || slideTime <= 0.0f || currentFrequency == 440.0f)
        currentFrequency = targetFrequency;

    ampEnv.noteOn();
    filterEnv.noteOn();

    // Accent increases filter envelope and amplitude based on velocity
    // Velocity provides dynamic accent control
    accent = velocity;
}

void Voice::noteOff()
{
    ampEnv.noteOff();
    filterEnv.noteOff();
}

float Voice::processSample()
{
    // Handle portamento/slide - only when slide is enabled
    if (slideEnabled && currentFrequency != targetFrequency)
    {
        slideSamples = (slideTime / 1000.0f) * sampleRate;
        if (slideSamples < 1.0f)
            slideSamples = 1.0f;

        float diff = targetFrequency - currentFrequency;
        currentFrequency += diff / slideSamples;

        // Snap to target if very close
        if (std::abs(targetFrequency - currentFrequency) < 0.1f)
            currentFrequency = targetFrequency;
    }

    osc.setFrequency(currentFrequency);

    // Process oscillator
    float oscOutput = osc.processSample();

    // Process filter with envelope modulation and accent
    float filterEnvOut = filterEnv.processSample();
    // Accent boosts the filter envelope amount
    float accentAmount = 0.5f + (accent * 0.5f);
    float cutoff = baseFilterCutoff + (filterEnvOut * filterEnvAmount * accentAmount * 5000.0f);
    filter.setCutoff(cutoff);
    float filtered = filter.processSample(oscOutput);

    // Apply amplitude envelope with accent boost
    float ampEnvOut = ampEnv.processSample();
    float accentGain = 0.7f + (accent * 0.3f); // Accent also boosts volume slightly
    float output = filtered * ampEnvOut * accentGain;

    return output;
}
