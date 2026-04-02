#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

class NoiseGenerator
{
public:
    // color: 0=white, 1=pink, 2=brown
    void process(float* left, float* right, int numSamples,
                 float level, int color, float toneCutoff)
    {
        if (level <= 0.0f) return;

        float nyquist   = sr * 0.5f;
        float fc        = juce::jlimit(20.0f, nyquist * 0.95f, toneCutoff);
        float toneCoeff = std::exp(-2.0f * juce::MathConstants<float>::pi * (fc / sr));

        for (int i = 0; i < numSamples; ++i)
        {
            // Generate white noise — uniform random -1..+1
            float white = random.nextFloat() * 2.0f - 1.0f;
            float sample = 0.0f;

            switch (color)
            {
                case 0: // White — flat spectrum
                    sample = white;
                    break;

                case 1: // Pink — -3dB/octave
                    // Paul Kellet's economical pink noise algorithm
                    pinkB[0] = 0.99886f * pinkB[0] + white * 0.0555179f;
                    pinkB[1] = 0.99332f * pinkB[1] + white * 0.0750759f;
                    pinkB[2] = 0.96900f * pinkB[2] + white * 0.1538520f;
                    pinkB[3] = 0.86650f * pinkB[3] + white * 0.3104856f;
                    pinkB[4] = 0.55000f * pinkB[4] + white * 0.5329522f;
                    pinkB[5] = -0.7616f * pinkB[5] - white * 0.0168980f;
                    sample   = (pinkB[0] + pinkB[1] + pinkB[2] + pinkB[3]
                              + pinkB[4] + pinkB[5] + white * 0.5362f) * 0.11f;
                    break;

                case 2: // Brown — -6dB/octave (deeper rumble)
                    brownVal = (brownVal + white * 0.02f) * 0.999f;
                    brownVal = juce::jlimit(-1.0f, 1.0f, brownVal);
                    sample   = brownVal * 3.5f;
                    break;

                default:
                    sample = white;
                    break;
            }

            // One-pole lowpass tone filter
            filterState = sample * (1.0f - toneCoeff)
                        + filterState * toneCoeff;

            float out = filterState * level;

            // Safety net
            if (!std::isfinite(out)) out = 0.0f;

            left[i]  += out;
            right[i] += out;
        }
    }

    void prepare(float sampleRate)
    {
        sr = sampleRate;

        // Reset pink noise state
        for (auto& b : pinkB) b = 0.0f;

        // Reset brown noise state
        brownVal = 0.0f;

        // Reset tone filter state
        filterState = 0.0f;
    }

private:
    float        sr     = 44100.0f;
    juce::Random random;   // seeded once at construction by JUCE's default ctor

    // Pink noise state
    float pinkB[6] = {};

    // Brown noise state
    float brownVal = 0.0f;

    // Tone filter state
    float filterState = 0.0f;
};
