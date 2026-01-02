#pragma once
#include "Oscillator.h"
#include "Filter.h"
#include "Envelope.h"

class Voice
{
public:
    Voice() = default;

    void setSampleRate(float sr);
    void noteOn(int midiNote, float velocity);
    void noteOff();
    float processSample();
    bool isActive() const { return ampEnv.isFinished() == false; }

    // Parameters
    void setWaveform(int waveform) { osc.setWaveform(waveform); }
    void setPulseWidth(float pw) { osc.setPulseWidth(pw); }
    void setFilterCutoff(float cutoff) { filterEnvAmount = cutoff; }
    void setFilterResonance(float res) { filter.setResonance(res); }
    void setAttack(float ms) { ampEnv.setAttack(ms); filterEnv.setAttack(ms); }
    void setRelease(float ms) { ampEnv.setRelease(ms); filterEnv.setRelease(ms); }
    void setFilterEnvAmount(float amount) { filterEnvAmount = amount; }
    void setAccent(float amount) { accent = juce::jlimit(0.0f, 1.0f, amount); }
    void setSlideTime(float ms) { slideTime = ms; }
    void setSlideEnabled(bool enabled) { slideEnabled = enabled; }
    void setMidiVelocity(float velocity) { midiVelocity = velocity; }

private:
    Oscillator osc;
    Filter filter;
    Envelope ampEnv;
    Envelope filterEnv;

    float sampleRate = 44100.0f;
    float currentFrequency = 440.0f;
    float targetFrequency = 440.0f;
    float slideTime = 60.0f;
    float slideSamples = 1.0f;
    float filterEnvAmount = 1.0f;
    float accent = 0.0f;
    float baseFilterCutoff = 1000.0f;
    bool slideEnabled = false;
    float midiVelocity = 1.0f;

    static float midiToFrequency(int midiNote);
};
