#pragma once
#include <juce_core/juce_core.h>

class Envelope
{
public:
    Envelope() = default;

    void setSampleRate(float sr) { sampleRate = sr; }
    void setAttack(float timeMs) { attackTime = timeMs; }
    void setRelease(float timeMs) { releaseTime = timeMs; }

    void noteOn() { isActive = true; phase = 0.0f; value = 0.0f; }
    void noteOff() { isReleasing = true; }

    float processSample();
    bool isFinished() const { return !isActive && !isReleasing; }
    void reset()
    {
        isActive = false;
        isReleasing = false;
        phase = 0.0f;
        value = 0.0f;
    }

private:
    float sampleRate = 44100.0f;
    float attackTime = 5.0f;   // ms
    float releaseTime = 100.0f; // ms
    float value = 0.0f;

    bool isActive = false;
    bool isReleasing = false;
    float phase = 0.0f;
};
