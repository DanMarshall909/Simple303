#include "Filter.h"
#include <cmath>

void Filter::updateCoefficients()
{
    // Normalized cutoff frequency (0 to 1)
    float wc = 2.0f * cutoff / sampleRate;
    wc = juce::jlimit(0.0001f, 0.9f, wc);

    // Simplified ladder filter coefficient
    g = std::tan(3.14159f * wc / 2.0f);

    // Resonance feedback amount
    k = 4.0f * resonance;
}

float Filter::processSample(float input)
{
    updateCoefficients();

    // Moog ladder filter approximation with state variables
    // This gives us the characteristic warm 303 sound

    // Calculate input with feedback
    float x = input - state[3] * k;

    // 4 cascaded one-pole filters
    float s1 = g * (x - state[0]) + state[0];
    float s2 = g * (s1 - state[1]) + state[1];
    float s3 = g * (s2 - state[2]) + state[2];
    float s4 = g * (s3 - state[3]) + state[3];

    state[0] = s1;
    state[1] = s2;
    state[2] = s3;
    state[3] = s4;

    // Output from the last stage
    return s4;
}
