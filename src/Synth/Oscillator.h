#pragma once
#include <juce_core/juce_core.h>

class Oscillator
{
public:
    Oscillator() = default;

    void setSampleRate(float sr) { sampleRate = sr; }
    void setFrequency(float freq) { frequency = freq; }
    void setWaveform(int waveform) { this->waveform = waveform; } // 0 = sawtooth, 1 = square/pulse
    void setPulseWidth(float pw) { pulseWidth = juce::jlimit(0.01f, 0.99f, pw); }

    float processSample();
    void reset() { phase = 0.0f; }

private:
    float sampleRate = 44100.0f;
    float frequency = 440.0f;
    float phase = 0.0f;
    float waveform = 0; // 0 = sawtooth, 1 = square
    float pulseWidth = 0.5f;

    float processSawtooth();
    float processSquare();
};
