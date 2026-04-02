#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

class JunoDelay
{
public:
    void prepare(double sampleRate)
    {
        sr = sampleRate;

        // Max delay time of 2 seconds
        int maxSamples = (int)(sampleRate * 2.0);
        bufferL.assign((size_t)maxSamples, 0.0f);
        bufferR.assign((size_t)maxSamples, 0.0f);
        writePos = 0;
        bufferSize = maxSamples;
    }

    // timeMs    — delay time in milliseconds (or ignored if synced)
    // feedback  — 0..1 number of repeats
    // mix       — 0..1 dry/wet
    // damping   — 0..1 high frequency rolloff on repeats
    // bpm       — host BPM (used when synced)
    // synced    — if true, snap time to nearest musical division
    void process(float* left, float* right, int numSamples,
                 float timeMs, float feedback, float mix,
                 float damping, float bpm, bool synced)
    {
        if (mix <= 0.0f) return;

        // If synced, snap delay time to nearest musical division:
        // 1/32, 1/16, 1/8, 1/4, 1/2, 1 bar
        float actualTimeMs = timeMs;
        if (synced && bpm > 0.0f)
        {
            float beatMs = 60000.0f / bpm;
            constexpr float kMults[] = { 0.125f, 0.25f, 0.5f, 1.0f, 2.0f, 4.0f };

            float closest = beatMs * kMults[0];
            float minDiff = std::abs(timeMs - closest);
            for (auto mult : kMults)
            {
                float div  = beatMs * mult;
                float diff = std::abs(timeMs - div);
                if (diff < minDiff) { minDiff = diff; closest = div; }
            }
            actualTimeMs = closest;
        }

        // Clamp to buffer size
        float delaySamples = juce::jlimit(1.0f,
                                          (float)(bufferSize - 1),
                                          actualTimeMs * 0.001f * (float)sr);
        int   delayInt  = (int)delaySamples;
        float delayFrac = delaySamples - (float)delayInt;

        float dampCoeff = damping * 0.9f;

        for (int i = 0; i < numSamples; ++i)
        {
            float inL = left[i];
            float inR = right[i];

            // Interpolated read positions
            int readA  = (writePos - delayInt + bufferSize)     % bufferSize;
            int readB  = (writePos - delayInt - 1 + bufferSize) % bufferSize;

            float wetL = bufferL[(size_t)readA] * (1.0f - delayFrac)
                       + bufferL[(size_t)readB] * delayFrac;
            float wetR = bufferR[(size_t)readA] * (1.0f - delayFrac)
                       + bufferR[(size_t)readB] * delayFrac;

            // Apply damping — simple one-pole lowpass on wet signal
            filterL = wetL * (1.0f - dampCoeff) + filterL * dampCoeff;
            filterR = wetR * (1.0f - dampCoeff) + filterR * dampCoeff;

            // Ping-pong — feed left delay into right buffer and vice versa
            bufferL[(size_t)writePos] = inL + filterR * feedback;
            bufferR[(size_t)writePos] = inR + filterL * feedback;

            // Safety net
            if (!std::isfinite(bufferL[(size_t)writePos])) bufferL[(size_t)writePos] = 0.0f;
            if (!std::isfinite(bufferR[(size_t)writePos])) bufferR[(size_t)writePos] = 0.0f;

            // Mix
            left[i]  = inL + filterL * mix;
            right[i] = inR + filterR * mix;

            writePos = (writePos + 1) % bufferSize;
        }
    }

private:
    double sr         = 44100.0;
    int    bufferSize = 0;
    int    writePos   = 0;

    std::vector<float> bufferL, bufferR;

    // Damping filter state
    float filterL = 0.0f;
    float filterR = 0.0f;
};
