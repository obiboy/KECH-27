#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

class LFO
{
public:
    enum class Waveform { Triangle, Sine, Square };

    void prepare(double sampleRate)
    {
        sr    = sampleRate;
        phase = 0.0f;
    }

    // Returns one LFO sample in range -1.0 to +1.0
    float tick(float rateHz)
    {
        float out = 0.0f;

        switch (waveform)
        {
            case Waveform::Sine:
                out = std::sin(phase * juce::MathConstants<float>::twoPi);
                break;

            case Waveform::Triangle:
                // Triangle: ramp up 0->1 first half, down 1->0 second half
                out = (phase < 0.5f) ? (phase * 4.0f - 1.0f)
                                     : (3.0f - phase * 4.0f);
                break;

            case Waveform::Square:
                out = (phase < 0.5f) ? 1.0f : -1.0f;
                break;
        }

        phase += rateHz / sr;
        if (phase >= 1.0f) phase -= 1.0f;

        return out;
    }

    Waveform waveform = Waveform::Triangle;  // Juno default

private:
    float  sr    = 44100.0f;
    float  phase = 0.0f;
};