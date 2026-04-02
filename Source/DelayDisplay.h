#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>

class DelayDisplay : public juce::Component,
                     public juce::AudioProcessorValueTreeState::Listener
{
public:
    DelayDisplay(juce::AudioProcessorValueTreeState& apvts_,
                 const juce::String& timeId_,
                 const juce::String& feedbackId_,
                 const juce::String& mixId_)
        : apvts(apvts_), timeId(timeId_),
          feedbackId(feedbackId_), mixId(mixId_)
    {
        apvts.addParameterListener(timeId,     this);
        apvts.addParameterListener(feedbackId, this);
        apvts.addParameterListener(mixId,      this);
    }

    ~DelayDisplay() override
    {
        apvts.removeParameterListener(timeId,     this);
        apvts.removeParameterListener(feedbackId, this);
        apvts.removeParameterListener(mixId,      this);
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

        float time     = apvts.getRawParameterValue(timeId)    ->load();
        float feedback = apvts.getRawParameterValue(feedbackId)->load();
        float mix      = apvts.getRawParameterValue(mixId)     ->load();

        if (mix <= 0.001f)
        {
            // No mix — draw flat line
            g.setColour(juce::Colour(0xff2a2a2a));
            g.drawHorizontalLine((int)(y + h * 0.8f), x, x + w);
            return;
        }

        // Draw baseline
        float baselineY = y + h * 0.85f;
        g.setColour(juce::Colour(0xff222224));
        g.drawHorizontalLine((int)baselineY, x, x + w);

        // Time axis — show 4 seconds worth
        const float totalTimeMs = 4000.0f;

        // Draw the dry signal impulse at time 0
        float dryX    = x + 4.0f;
        float dryH    = h * 0.6f;
        drawImpulse(g, dryX, baselineY, dryH,
                    juce::Colour(0xff7b2fbe));

        // Draw echo repeats
        float currentTime  = time;
        float currentLevel = feedback * mix;
        int   maxEchoes    = 12;

        for (int i = 0; i < maxEchoes && currentLevel > 0.02f; ++i)
        {
            float echoX = x + (currentTime / totalTimeMs) * w;

            if (echoX > x + w) break;

            float echoH = dryH * currentLevel;

            // Alternate left/right for ping-pong effect
            juce::Colour echoColor = (i % 2 == 0)
                ? juce::Colour(0xff7b2fbe).withAlpha(currentLevel)
                : juce::Colour(0xff5c2090).withAlpha(currentLevel);

            drawImpulse(g, echoX, baselineY, echoH, echoColor);

            currentTime  += time;
            currentLevel *= feedback;
        }

        // Time label
        g.setFont(juce::Font(juce::FontOptions().withHeight(8.0f)));
        g.setColour(juce::Colour(0xff444444));
        g.drawText(juce::String(time, 0) + "ms",
                   (int)x + 2, (int)y + 2, 50, 10,
                   juce::Justification::centredLeft, false);
    }

private:
    void drawImpulse(juce::Graphics& g, float ix, float baseY,
                     float impH, juce::Colour colour)
    {
        float barW = 4.0f;
        g.setColour(colour);
        g.fillRect(ix - barW * 0.5f, baseY - impH, barW, impH);

        // Glow dot at top
        g.setColour(colour.brighter(0.5f));
        g.fillEllipse(ix - 2.0f, baseY - impH - 2.0f, 4.0f, 4.0f);
    }

    juce::AudioProcessorValueTreeState& apvts;
    juce::String timeId, feedbackId, mixId;
};