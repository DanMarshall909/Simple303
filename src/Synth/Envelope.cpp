#include "Envelope.h"
#include <cmath>

float Envelope::processSample()
{
    if (!isActive && !isReleasing)
        return 0.0f;

    if (isActive)
    {
        // Attack phase
        float attackSamples = (attackTime / 1000.0f) * sampleRate;
        phase += 1.0f / attackSamples;

        if (phase >= 1.0f)
        {
            phase = 1.0f;
            isActive = false;
        }

        value = phase; // Linear attack
    }
    else if (isReleasing)
    {
        // Release phase
        float releaseSamples = (releaseTime / 1000.0f) * sampleRate;
        phase -= 1.0f / releaseSamples;

        if (phase <= 0.0f)
        {
            phase = 0.0f;
            isReleasing = false;
        }

        value = std::max(0.0f, phase);
    }

    return value;
}
