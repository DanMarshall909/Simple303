#include "Oscillator.h"
#include <juce_dsp/juce_dsp.h>

float Oscillator::processSawtooth()
{
    // Sawtooth wave: -1 to 1 ramp
    float sample = 2.0f * phase - 1.0f;

    phase += frequency / sampleRate;
    if (phase >= 1.0f)
        phase -= 1.0f;

    return sample;
}

float Oscillator::processSquare()
{
    // Pulse wave
    float sample = phase < pulseWidth ? 1.0f : -1.0f;

    phase += frequency / sampleRate;
    if (phase >= 1.0f)
        phase -= 1.0f;

    return sample;
}

float Oscillator::processSample()
{
    if (waveform < 0.5f)
        return processSawtooth();
    else
        return processSquare();
}
