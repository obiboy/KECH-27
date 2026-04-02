#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>

// Draws a live ADSR curve that updates when parameters change.
// Attach it to the four ADSR parameters and it repaints automatically.

class ADSRDisplay : public juce::Component,
                    public juce::AudioProcessorValueTreeState::Listener
{
public:
    ADSRDisplay(juce::AudioProcessorValueTreeState& apvts_,
                const juce::String& attackId_,
                const juce::String& decayId_,
                const juce::String& sustainId_,
                const juce::String& releaseId_)
        : apvts(apvts_),
          attackId(attackId_), decayId(decayId_),
          sustainId(sustainId_), releaseId(releaseId_)
    {
        // Listen for parameter changes so we repaint automatically
        apvts.addParameterListener(attackId,  this);
        apvts.addParameterListener(decayId,   this);
        apvts.addParameterListener(sustainId, this);
        apvts.addParameterListener(releaseId, this);
    }

    ~ADSRDisplay() override
    {
        apvts.removeParameterListener(attackId,  this);
        apvts.removeParameterListener(decayId,   this);
        apvts.removeParameterListener(sustainId, this);
        apvts.removeParameterListener(releaseId, this);
    }

    void parameterChanged(const juce::String&, float) override
    {
        // Called on audio thread — use repaint() which is thread-safe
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

        // Read current parameter values
        float attack  = apvts.getRawParameterValue(attackId) ->load();
        float decay   = apvts.getRawParameterValue(decayId)  ->load();
        float sustain = apvts.getRawParameterValue(sustainId)->load();
        float release = apvts.getRawParameterValue(releaseId)->load();

        // Normalize times to 0..1 for display purposes
        // Use square root so short times are still visible
        const float maxTime = 5000.0f;
        float aN = std::sqrt(attack  / maxTime);
        float dN = std::sqrt(decay   / maxTime);
        float rN = std::sqrt(release / maxTime);
        float sN = sustain;  // already 0..1

        // Divide the width into four segments proportionally
        // Sustain segment is fixed width since it has no time component
        float totalTime = aN + dN + 0.3f + rN;  // 0.3 = sustain hold width
        float aW = (aN / totalTime) * w;
        float dW = (dN / totalTime) * w;
        float sW = (0.3f / totalTime) * w;
        float rW = (rN / totalTime) * w;

        // Segment x positions
        float x0 = x;              // start
        float x1 = x0 + aW;        // end of attack
        float x2 = x1 + dW;        // end of decay
        float x3 = x2 + sW;        // end of sustain
        float x4 = x3 + rW;        // end of release

        // Y positions (0 = bottom, 1 = top in our coord space)
        float yBottom  = y + h;
        float yTop     = y + 2.0f;
        float ySustain = y + h - (sN * (h - 2.0f));

        // Build the ADSR path
        juce::Path curve;
        curve.startNewSubPath(x0, yBottom);          // start at zero
        curve.lineTo(x1, yTop);                      // attack to peak
        curve.lineTo(x2, ySustain);                  // decay to sustain level
        curve.lineTo(x3, ySustain);                  // sustain hold
        curve.lineTo(x4, yBottom);                   // release to zero

        // Draw filled area under curve
        juce::Path filled = curve;
        filled.lineTo(x4, yBottom);
        filled.lineTo(x0, yBottom);
        filled.closeSubPath();

        juce::ColourGradient fillGrad(
            juce::Colour(0x447b2fbe), x, yTop,
            juce::Colour(0x087b2fbe), x, yBottom,
            false);
        g.setGradientFill(fillGrad);
        g.fillPath(filled);

        // Draw the curve line on top
        g.setColour(juce::Colour(0xff7b2fbe));
        g.strokePath(curve, juce::PathStrokeType(1.5f,
            juce::PathStrokeType::curved,
            juce::PathStrokeType::rounded));

        // Draw segment divider dots at key points
        g.setColour(juce::Colour(0xff9b4fd4));
        float dotR = 2.5f;
        g.fillEllipse(x1 - dotR, yTop      - dotR, dotR * 2, dotR * 2);
        g.fillEllipse(x2 - dotR, ySustain  - dotR, dotR * 2, dotR * 2);
        g.fillEllipse(x3 - dotR, ySustain  - dotR, dotR * 2, dotR * 2);
    }

private:
    juce::AudioProcessorValueTreeState& apvts;
    juce::String attackId, decayId, sustainId, releaseId;
};