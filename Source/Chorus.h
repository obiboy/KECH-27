#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

// Juno-106 BBD Chorus
// The original used a Matsushita MN3009 BBD chip with two delay lines.
// Chorus I  = one LFO modulating one delay line
// Chorus II = two LFOs modulating two delay lines (richer/wider)
// Both ON   = combined mode (thick, almost ensemble-like)

class JunoChorus
{
public:
    JunoChorus() = default;

    void prepare(double sampleRate)
    {
        sr = (float)sampleRate;

        // Delay buffer — 100ms max is plenty for chorus
        int maxDelaySamples = (int)(sampleRate * 0.1);
        delayBufferL.assign((size_t)maxDelaySamples, 0.0f);
        delayBufferR.assign((size_t)maxDelaySamples, 0.0f);
        delayBufferL2.assign((size_t)maxDelaySamples, 0.0f);
        delayBufferR2.assign((size_t)maxDelaySamples, 0.0f);

        bufferSize = maxDelaySamples;
        writePos = 0;

        // LFO phases — offset R by 90 degrees for stereo width
        lfo1PhaseL = 0.0f;
        lfo1PhaseR = 0.25f;  // 90 degrees out of phase
        lfo2PhaseL = 0.0f;
        lfo2PhaseR = 0.25f;
    }

    // mode: 0=off, 1=chorus I, 2=chorus II, 3=both
    void process(float* left, float* right, int numSamples, int mode)
    {
        if (mode == 0) return;

        for (int i = 0; i < numSamples; ++i)
        {
            float inL = left[i];
            float inR = right[i];

            // Write dry signal into the delay buffers that this mode uses
            if (mode == 1 || mode == 3)
            {
                delayBufferL [(size_t)writePos] = inL;
                delayBufferR [(size_t)writePos] = inR;
            }
            if (mode == 2 || mode == 3)
            {
                delayBufferL2[(size_t)writePos] = inL;
                delayBufferR2[(size_t)writePos] = inR;
            }

            float outL = inL;
            float outR = inR;

            if (mode == 1 || mode == 3)
            {
                // --- Chorus I ---
                // LFO rate: ~0.5 Hz, delay centre: ~7ms, depth: ~2ms
                constexpr float rate1  = 0.513f;   // Hz — matches original hardware
                constexpr float centre = 0.007f;   // seconds
                constexpr float depth  = 0.002f;   // seconds

                float lfo1L = std::sin(lfo1PhaseL * juce::MathConstants<float>::twoPi);
                float lfo1R = std::sin(lfo1PhaseR * juce::MathConstants<float>::twoPi);

                outL += readDelayBuffer(delayBufferL, centre + depth * lfo1L) * 0.7f;
                outR += readDelayBuffer(delayBufferR, centre + depth * lfo1R) * 0.7f;

                // Advance LFO phases
                float inc1  = rate1 / sr;
                lfo1PhaseL += inc1;
                lfo1PhaseR += inc1;
                if (lfo1PhaseL >= 1.0f) lfo1PhaseL -= 1.0f;
                if (lfo1PhaseR >= 1.0f) lfo1PhaseR -= 1.0f;
            }

            if (mode == 2 || mode == 3)
            {
                // --- Chorus II ---
                // Slightly faster LFO, slightly longer delay — sounds wider
                constexpr float rate2  = 0.863f;   // Hz
                constexpr float centre = 0.008f;
                constexpr float depth  = 0.003f;

                float lfo2L = std::sin(lfo2PhaseL * juce::MathConstants<float>::twoPi);
                float lfo2R = std::sin(lfo2PhaseR * juce::MathConstants<float>::twoPi);

                outL += readDelayBuffer(delayBufferL2, centre + depth * lfo2L) * 0.7f;
                outR += readDelayBuffer(delayBufferR2, centre + depth * lfo2R) * 0.7f;

                float inc2  = rate2 / sr;
                lfo2PhaseL += inc2;
                lfo2PhaseR += inc2;
                if (lfo2PhaseL >= 1.0f) lfo2PhaseL -= 1.0f;
                if (lfo2PhaseR >= 1.0f) lfo2PhaseR -= 1.0f;
            }

            // Normalise — adding wet signal increases loudness
            float norm = (mode == 3) ? 0.4f : 0.6f;
            left[i]  = outL * norm;
            right[i] = outR * norm;

            // Advance write position
            writePos = (writePos + 1) % bufferSize;
        }
    }

private:
    // Linear interpolation read from a delay buffer
    // delaySeconds — how far back to read
    float readDelayBuffer(const std::vector<float>& buffer, float delaySeconds)
    {
        float delaySamples = sr * delaySeconds;
        int   delayInt     = (int)delaySamples;
        float frac         = delaySamples - (float)delayInt;

        int readA = (writePos - delayInt + bufferSize)     % bufferSize;
        int readB = (writePos - delayInt - 1 + bufferSize) % bufferSize;

        // Interpolate between the two nearest samples
        return buffer[(size_t)readA] * (1.0f - frac) + buffer[(size_t)readB] * frac;
    }

    float sr         = 44100.0f;
    int   bufferSize = 0;
    int   writePos   = 0;

    std::vector<float> delayBufferL,  delayBufferR;   // Chorus I
    std::vector<float> delayBufferL2, delayBufferR2;  // Chorus II

    float lfo1PhaseL = 0.0f, lfo1PhaseR = 0.25f;
    float lfo2PhaseL = 0.0f, lfo2PhaseR = 0.25f;
};
