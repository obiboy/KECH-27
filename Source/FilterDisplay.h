#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>

class FilterDisplay : public juce::Component,
                      public juce::AudioProcessorValueTreeState::Listener
{
public:
    FilterDisplay(juce::AudioProcessorValueTreeState& apvts_,
                  const juce::String& cutoffId_,
                  const juce::String& resonanceId_)
        : apvts(apvts_),
          cutoffId(cutoffId_),
          resonanceId(resonanceId_)
    {
        apvts.addParameterListener(cutoffId,    this);
        apvts.addParameterListener(resonanceId, this);
    }

    ~FilterDisplay() override
    {
        apvts.removeParameterListener(cutoffId,    this);
        apvts.removeParameterListener(resonanceId, this);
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

        float cutoff    = apvts.getRawParameterValue(cutoffId)   ->load();
        float resonance = apvts.getRawParameterValue(resonanceId)->load();

        // Subtle grid lines
        g.setColour(juce::Colour(0xff1e1e20));
        const float gridFreqs[] = { 100.f, 500.f, 1000.f, 5000.f, 10000.f };
        for (float freq : gridFreqs)
            g.drawVerticalLine((int)freqToX(freq, w, x), y, y + h);

        // Passband line
        float passbandY  = y + h * 0.15f;
        float stopbandY  = y + h * 0.95f;
        float cutoffX    = freqToX(cutoff, w, x);

        // Resonance peak height — lifts above passband line
        float peakHeight = resonance * h * 0.35f;
        float peakY      = passbandY - peakHeight;
        peakY            = juce::jlimit(y + 2.0f, passbandY, peakY);

        // Build the lowpass shape:
        // flat passband → resonance peak at cutoff → steep rolloff → stopband
        juce::Path curve;

        // Start at left edge at passband level
        curve.startNewSubPath(x, passbandY);

        // Flat passband up to just before cutoff
        float preX = cutoffX - w * 0.06f;
        curve.lineTo(preX, passbandY);

        // Resonance peak at cutoff
        curve.quadraticTo(cutoffX, peakY,
                          cutoffX, passbandY);

        // Steep rolloff after cutoff — 24dB/oct slope
        // Control point pulls the curve down sharply
        float rolloffX = cutoffX + w * 0.08f;
        float rolloffY = passbandY + (stopbandY - passbandY) * 0.7f;
        curve.quadraticTo(rolloffX, rolloffY,
                          cutoffX + w * 0.15f, stopbandY);

        // Flat stopband to right edge
        curve.lineTo(x + w, stopbandY);

        // Fill under curve
        juce::Path filled = curve;
        filled.lineTo(x + w, y + h);
        filled.lineTo(x,     y + h);
        filled.closeSubPath();

        juce::ColourGradient fillGrad(
            juce::Colour(0x447b2fbe), x, y,
            juce::Colour(0x087b2fbe), x, y + h,
            false);
        g.setGradientFill(fillGrad);
        g.fillPath(filled);

        // Curve line
        g.setColour(juce::Colour(0xff7b2fbe));
        g.strokePath(curve, juce::PathStrokeType(1.5f,
            juce::PathStrokeType::curved,
            juce::PathStrokeType::rounded));

        // Cutoff marker
        g.setColour(juce::Colour(0x557b2fbe));
        g.drawVerticalLine((int)cutoffX, y, y + h);

        // Frequency labels
        g.setFont(juce::Font(juce::FontOptions().withHeight(8.0f)));
        g.setColour(juce::Colour(0xff444444));
        const float labelFreqs[] = { 100.f, 1000.f, 10000.f };
        const char* labelTexts[] = { "100", "1k", "10k" };
        for (int i = 0; i < 3; ++i)
        {
            float lx = freqToX(labelFreqs[i], w, x);
            g.drawText(labelTexts[i],
                       (int)lx - 10, (int)(y + h - 12),
                       20, 10,
                       juce::Justification::centred, false);
        }
    }

private:
    float freqToX(float freq, float w, float xOffset) const
    {
        // Log scale 20Hz to 20kHz
        float logMin = std::log10(20.0f);
        float logMax = std::log10(20000.0f);
        float norm   = (std::log10(freq) - logMin) / (logMax - logMin);
        return xOffset + norm * w;
    }

    juce::AudioProcessorValueTreeState& apvts;
    juce::String cutoffId, resonanceId;
};
