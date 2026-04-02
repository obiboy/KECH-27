#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

// Schroeder reverb — 4 parallel comb filters feeding 2 series allpass filters
// This is the same basic topology used in most 80s digital reverb units

class JunoReverb
{
public:
    void prepare(double sampleRate)
    {
        // Comb filter delay times in ms — prime-ish numbers to avoid
        // flutter echo and metallic coloration
        const float combTimes[4] = { 29.7f, 37.1f, 41.1f, 43.7f };

        for (int i = 0; i < 4; ++i)
        {
            int size = (int)(combTimes[i] * 0.001f * sampleRate);
            combBufferL[i].assign((size_t)size, 0.0f);
            combBufferR[i].assign((size_t)size, 0.0f);
            combWritePos[i] = 0;
            combSize[i]     = size;
            combFilterL[i]  = 0.0f;
            combFilterR[i]  = 0.0f;
        }

        // Allpass delay times
        const float allpassTimes[2] = { 5.0f, 1.7f };

        for (int i = 0; i < 2; ++i)
        {
            int size = (int)(allpassTimes[i] * 0.001f * sampleRate);
            allpassBufferL[i].assign((size_t)size, 0.0f);
            allpassBufferR[i].assign((size_t)size, 0.0f);
            allpassWritePos[i] = 0;
            allpassSize[i]     = size;
        }
    }

    void process(float* left, float* right, int numSamples,
                 float size, float decay, float damping, float mix)
    {
        if (mix <= 0.0f) return;

        // Scale parameters to usable ranges
        // size    0..1 -> delay scaling 0.5..1.5
        // decay   0..1 -> comb feedback 0.5..0.95
        // damping 0..1 -> lowpass coefficient

        float delayScale = 0.5f + size;
        float feedback   = 0.5f + decay * 0.45f;
        float damp       = 1.0f - damping * 0.9f;

        // Pre-compute per-comb sizes (constant for the whole buffer)
        int combCap[4], scaledCombSize[4];
        for (int c = 0; c < 4; ++c)
        {
            combCap[c]        = (int)combBufferL[c].size();
            scaledCombSize[c] = juce::jlimit(1, combCap[c],
                                             (int)(combSize[c] * delayScale));
        }

        int allpassCap[2];
        for (int a = 0; a < 2; ++a)
            allpassCap[a] = (int)allpassBufferL[a].size();

        for (int i = 0; i < numSamples; ++i)
        {
            float inL = left[i];
            float inR = right[i];

            // --- 4 parallel comb filters ---
            float outL = 0.0f;
            float outR = 0.0f;

            for (int c = 0; c < 4; ++c)
            {
                int readPos = (combWritePos[c] - scaledCombSize[c] + combCap[c])
                              % combCap[c];

                // Lowpass filtered feedback (damping)
                combFilterL[c] = combBufferL[c][(size_t)readPos] * (1.0f - damp)
                               + combFilterL[c] * damp;
                combFilterR[c] = combBufferR[c][(size_t)readPos] * (1.0f - damp)
                               + combFilterR[c] * damp;

                combBufferL[c][(size_t)combWritePos[c]] = inL + combFilterL[c] * feedback;
                combBufferR[c][(size_t)combWritePos[c]] = inR + combFilterR[c] * feedback;

                outL += combFilterL[c];
                outR += combFilterR[c];

                if (++combWritePos[c] >= combCap[c])
                    combWritePos[c] = 0;
            }

            // Scale down comb output
            outL *= 0.25f;
            outR *= 0.25f;

            // --- 2 series allpass filters ---
            for (int a = 0; a < 2; ++a)
            {
                int readPos = (allpassWritePos[a] - allpassSize[a] + allpassCap[a])
                              % allpassCap[a];

                float bufL = allpassBufferL[a][(size_t)readPos];
                float bufR = allpassBufferR[a][(size_t)readPos];

                allpassBufferL[a][(size_t)allpassWritePos[a]] = outL + bufL * 0.5f;
                allpassBufferR[a][(size_t)allpassWritePos[a]] = outR + bufR * 0.5f;

                outL = bufL - outL * 0.5f;
                outR = bufR - outR * 0.5f;

                if (++allpassWritePos[a] >= allpassCap[a])
                    allpassWritePos[a] = 0;
            }

            // Safety net
            if (!std::isfinite(outL)) outL = 0.0f;
            if (!std::isfinite(outR)) outR = 0.0f;

            // Mix dry and wet
            left[i]  = inL * (1.0f - mix) + outL * mix;
            right[i] = inR * (1.0f - mix) + outR * mix;
        }
    }

private:
    // Comb filters
    std::vector<float> combBufferL[4], combBufferR[4];
    int   combWritePos[4] = {};
    int   combSize[4]     = {};
    float combFilterL[4]  = {};
    float combFilterR[4]  = {};

    // Allpass filters
    std::vector<float> allpassBufferL[2], allpassBufferR[2];
    int allpassWritePos[2] = {};
    int allpassSize[2]     = {};
};
