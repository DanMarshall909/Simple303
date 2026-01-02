#pragma once
#include <juce_core/juce_core.h>

class Filter
{
public:
    Filter() = default;

    void setSampleRate(float sr) { sampleRate = sr; }
    void setCutoff(float cutoffFreq) { cutoff = cutoffFreq; }
    void setResonance(float res) { resonance = juce::jlimit(0.0f, 1.0f, res); }

    float processSample(float input);
    void reset()
    {
        state[0] = state[1] = state[2] = state[3] = 0.0f;
    }

private:
    float sampleRate = 44100.0f;
    float cutoff = 1000.0f;
    float resonance = 0.0f;
    float state[4] = {0.0f, 0.0f, 0.0f, 0.0f}; // State variables for ladder filter

    void updateCoefficients();
    float g = 0.0f;  // Filter coefficient
    float k = 0.0f;  // Resonance coefficient
};
