#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>

class ReverbDisplay : public juce::Component,
                      public juce::AudioProcessorValueTreeState::Listener
{
public:
    ReverbDisplay(juce::AudioProcessorValueTreeState& apvts_,
                  const juce::String& sizeId_,
                  const juce::String& decayId_,
                  const juce::String& mixId_,
                  const juce::String& dampingId_)
        : apvts(apvts_), sizeId(sizeId_), decayId(decayId_),
          mixId(mixId_), dampingId(dampingId_)
    {
        apvts.addParameterListener(sizeId,    this);
        apvts.addParameterListener(decayId,   this);
        apvts.addParameterListener(mixId,     this);
        apvts.addParameterListener(dampingId, this);
    }

    ~ReverbDisplay() override
    {
        apvts.removeParameterListener(sizeId,    this);
        apvts.removeParameterListener(decayId,   this);
        apvts.removeParameterListener(mixId,     this);
        apvts.removeParameterListener(dampingId, this);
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

        float size    = apvts.getRawParameterValue(sizeId)   ->load();
        float decay   = apvts.getRawParameterValue(decayId)  ->load();
        float mix     = apvts.getRawParameterValue(mixId)    ->load();
        float damping = apvts.getRawParameterValue(dampingId)->load();

        if (mix <= 0.001f)
        {
            g.setColour(juce::Colour(0xff2a2a2a));
            g.drawHorizontalLine((int)(y + h * 0.8f), x, x + w);
            return;
        }

        // Pre-delay based on room size
        float preDelayX = x + size * w * 0.12f;

        // Decay envelope — longer decay = slower falloff
        // Damping affects how quickly high frequencies die
        float decayLength  = 0.2f + decay * 0.75f;  // 0.2 to 0.95 of width
        float decayEndX    = preDelayX + decayLength * (w - preDelayX - 4.0f);

        // Build reverb tail shape
        // Left channel (top half)
        float midY      = y + h * 0.5f;
        float maxAmpTop = midY - y - 4.0f;
        float maxAmpBot = y + h - midY - 4.0f;

        juce::Path tailTop, tailBottom;

        // Attack — instant rise after pre-delay
        tailTop   .startNewSubPath(x,          midY);
        tailTop   .lineTo(preDelayX,            midY);
        tailTop   .lineTo(preDelayX,            midY - maxAmpTop * mix);

        tailBottom.startNewSubPath(x,           midY);
        tailBottom.lineTo(preDelayX,            midY);
        tailBottom.lineTo(preDelayX,            midY + maxAmpBot * mix);

        // Decay — exponential falloff with noise texture
        const int numPoints = 120;
        juce::Random rng(42);  // fixed seed for consistent look
        float smoothedNoise = 0.0f;

        for (int i = 1; i <= numPoints; ++i)
        {
            float t    = (float)i / (float)numPoints;
            float px   = preDelayX + t * (decayEndX - preDelayX);

            // Exponential decay envelope
            float env  = std::exp(-t * (1.0f + (1.0f - decay) * 4.0f));

            // Damping reduces high frequency content — simulated by
            // smoothing the noise over time
            float noise = rng.nextFloat() * 2.0f - 1.0f;
            float smoothing = 0.3f + damping * 0.6f;
            smoothedNoise = smoothedNoise * smoothing
                          + noise * (1.0f - smoothing);

            float ampTop = maxAmpTop * mix * env
                         * (0.6f + 0.4f * std::abs(smoothedNoise));
            float ampBot = maxAmpBot * mix * env
                         * (0.6f + 0.4f * std::abs(smoothedNoise));

            tailTop   .lineTo(px, midY - ampTop);
            tailBottom.lineTo(px, midY + ampBot);
        }

        // Close to baseline
        tailTop   .lineTo(decayEndX, midY);
        tailTop   .lineTo(x,         midY);
        tailBottom.lineTo(decayEndX, midY);
        tailBottom.lineTo(x,         midY);

        tailTop   .closeSubPath();
        tailBottom.closeSubPath();

        // Fill tails
        juce::ColourGradient fillGrad(
            juce::Colour(0x447b2fbe), x, y,
            juce::Colour(0x0500c8c8), x + w, y,
            false);
        g.setGradientFill(fillGrad);
        g.fillPath(tailTop);
        g.fillPath(tailBottom);

        // Outline
        g.setColour(juce::Colour(0xff7b2fbe));
        g.strokePath(tailTop,    juce::PathStrokeType(1.2f));
        g.strokePath(tailBottom, juce::PathStrokeType(1.2f));

        // Centre baseline
        g.setColour(juce::Colour(0xff2a2a2a));
        g.drawHorizontalLine((int)midY, x, x + w);

        // Pre-delay marker
        if (size > 0.05f)
        {
            g.setColour(juce::Colour(0x3300c8c8));
            g.drawVerticalLine((int)preDelayX, y, y + h);
        }

        // Labels
        g.setFont(juce::Font(juce::FontOptions().withHeight(8.0f)));
        g.setColour(juce::Colour(0xff444444));
        g.drawText("SIZE " + juce::String(size, 1),
                   (int)x + 2, (int)y + 2, 50, 10,
                   juce::Justification::centredLeft, false);
    }

private:
    juce::AudioProcessorValueTreeState& apvts;
    juce::String sizeId, decayId, mixId, dampingId;
};