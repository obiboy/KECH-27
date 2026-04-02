#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>

class LFODisplay : public juce::Component,
                   public juce::AudioProcessorValueTreeState::Listener
{
public:
    LFODisplay(juce::AudioProcessorValueTreeState& apvts_,
               const juce::String& waveformId_,
               const juce::String& rateId_)
        : apvts(apvts_), waveformId(waveformId_), rateId(rateId_)
    {
        apvts.addParameterListener(waveformId, this);
        apvts.addParameterListener(rateId,     this);
    }

    ~LFODisplay() override
    {
        apvts.removeParameterListener(waveformId, this);
        apvts.removeParameterListener(rateId,     this);
    }

    void parameterChanged(const juce::String&, float) override
    {
        repaint();
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(4.0f);
        float w = bounds.getWidth();
        float h = bounds.getHeight();
        float x = bounds.getX();
        float y = bounds.getY();

        // Background
        g.setColour(juce::Colour(0xff111113));
        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(juce::Colour(0xff2a2a2a));
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        // Centre line
        float midY = y + h * 0.5f;
        g.setColour(juce::Colour(0xff2a2a2a));
        g.drawHorizontalLine((int)midY, x, x + w);

        int   waveform = (int)apvts.getRawParameterValue(waveformId)->load();
        float rate     = apvts.getRawParameterValue(rateId)->load();

        // Map rate (0.1 - 20 Hz) to number of visible cycles (0.5 - 6)
        // Use log scale so slow rates show gentle waves and fast rates
        // show many tightly packed cycles
        const float minRate   = 0.1f;
        const float maxRate   = 20.0f;
        const float minCycles = 0.5f;
        const float maxCycles = 6.0f;

        float logRate   = std::log(rate     / minRate);
        float logMax    = std::log(maxRate  / minRate);
        float normRate  = logRate / logMax;  // 0..1
        float numCycles = minCycles + normRate * (maxCycles - minCycles);

        // Draw the wave
        const int numPoints = 256;
        juce::Path wave;
        bool started = false;

        for (int i = 0; i <= numPoints; ++i)
        {
            float t     = (float)i / (float)numPoints;
            float phase = t * numCycles;
            float frac  = phase - std::floor(phase);
            float sample = 0.0f;

            switch (waveform)
            {
                case 0: // Triangle
                    sample = (frac < 0.5f) ? (frac * 4.0f - 1.0f)
                                           : (3.0f - frac * 4.0f);
                    break;
                case 1: // Sine
                    sample = std::sin(frac * juce::MathConstants<float>::twoPi);
                    break;
                case 2: // Square
                    sample = (frac < 0.5f) ? 1.0f : -1.0f;
                    break;
                default:
                    sample = 0.0f;
                    break;
            }

            float px = x + t * w;
            float py = midY - sample * (h * 0.4f);

            if (!started) { wave.startNewSubPath(px, py); started = true; }
            else          { wave.lineTo(px, py); }
        }

        // Filled area under wave
        juce::Path filled = wave;
        filled.lineTo(x + w, midY);
        filled.lineTo(x,     midY);
        filled.closeSubPath();

        juce::ColourGradient fillGrad(
            juce::Colour(0x447b2fbe), x, y,
            juce::Colour(0x087b2fbe), x, y + h,
            false);
        g.setGradientFill(fillGrad);
        g.fillPath(filled);

        // Wave line
        g.setColour(juce::Colour(0xff7b2fbe));
        g.strokePath(wave, juce::PathStrokeType(1.5f,
            juce::PathStrokeType::curved,
            juce::PathStrokeType::rounded));

        // Rate label in top right corner
        g.setFont(juce::Font(juce::FontOptions().withHeight(8.5f)));
        g.setColour(juce::Colour(0xff555555));
        g.drawText(juce::String(rate, 1) + " Hz",
                   (int)x, (int)y, (int)w - 2, 12,
                   juce::Justification::centredRight, false);
    }

private:
    juce::AudioProcessorValueTreeState& apvts;
    juce::String waveformId, rateId;
};