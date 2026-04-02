#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>

class CustomKnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int TEXT_BOX_H = 14;

    juce::Slider::SliderLayout getSliderLayout(juce::Slider& slider) override
    {
        juce::Slider::SliderLayout layout;
        auto bounds = slider.getLocalBounds();
        layout.textBoxBounds = bounds.removeFromBottom(TEXT_BOX_H);
        layout.sliderBounds  = bounds;
        return layout;
    }
};

class CustomKnob : public juce::Slider
{
public:
    CustomKnob()
    {
        setLookAndFeel(&laf);
        setSliderStyle(juce::Slider::RotaryVerticalDrag);
        setTextBoxStyle(juce::Slider::TextBoxBelow, false, 58,
                        CustomKnobLookAndFeel::TEXT_BOX_H);
        setColour(juce::Slider::textBoxTextColourId,
                  juce::Colour(0xff7b2fbe));
        setColour(juce::Slider::textBoxBackgroundColourId,
                  juce::Colour(0xff111113));
        setColour(juce::Slider::textBoxOutlineColourId,
                  juce::Colour(0xff2a2a2a));
        setVelocityBasedMode(false);
        setRotaryParameters(
            juce::MathConstants<float>::pi * 1.25f,
            juce::MathConstants<float>::pi * 2.75f,
            true);
    }

    ~CustomKnob() override
    {
        setLookAndFeel(nullptr);
    }

    void mouseDown(const juce::MouseEvent& e) override
    {
        if (e.mods.isRightButtonDown())
        {
            // Right click — reset to default value
            if (isDoubleClickReturnEnabled())
                setValue(getDoubleClickReturnValue(),
                         juce::sendNotification);
            return;
        }

        juce::Slider::mouseDown(e);
    }

    void paint(juce::Graphics& g) override
    {
        auto layout  = getLookAndFeel().getSliderLayout(*this);
        auto rotary  = layout.sliderBounds.toFloat().reduced(4.0f);

        float cx = rotary.getCentreX();
        float cy = rotary.getCentreY();
        float r  = juce::jmin(rotary.getWidth(), rotary.getHeight()) * 0.5f;

        // --- Outer ring ---
        g.setColour(juce::Colour(0xff1a1a1a));
        g.fillEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f);

        g.setColour(juce::Colour(0xff3a3a3a));
        g.drawEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f, 1.5f);

        // --- Arc track ---
        float startAngle = juce::MathConstants<float>::pi * 1.25f;
        float endAngle   = juce::MathConstants<float>::pi * 2.75f;
        float trackR     = r * 0.82f;

        juce::Path trackArc;
        trackArc.addCentredArc(cx, cy, trackR, trackR,
                               0.0f, startAngle, endAngle, true);
        g.setColour(juce::Colour(0xff111111));
        g.strokePath(trackArc, juce::PathStrokeType(3.0f));

        // --- Value arc ---
        double norm       = getNormalisableRange().convertTo0to1(getValue());
        float  valueAngle = startAngle + (float)norm * (endAngle - startAngle);

        juce::Path valueArc;
        valueArc.addCentredArc(cx, cy, trackR, trackR,
                               0.0f, startAngle, valueAngle, true);

        juce::ColourGradient arcGrad(
            juce::Colour(0xff7b2fbe), cx - trackR, cy,
            juce::Colour(0xff4a1a7a), cx + trackR, cy, false);
        g.setGradientFill(arcGrad);
        g.strokePath(valueArc, juce::PathStrokeType(3.0f,
            juce::PathStrokeType::curved,
            juce::PathStrokeType::rounded));

        // --- Knob body ---
        float bodyR = r * 0.65f;
        juce::ColourGradient bodyGrad(
            juce::Colour(0xff4a4a4a), cx - bodyR * 0.3f, cy - bodyR * 0.3f,
            juce::Colour(0xff1e1e1e), cx + bodyR * 0.5f, cy + bodyR * 0.5f,
            false);
        g.setGradientFill(bodyGrad);
        g.fillEllipse(cx - bodyR, cy - bodyR, bodyR * 2.0f, bodyR * 2.0f);

        g.setColour(juce::Colour(0xff555555));
        g.drawEllipse(cx - bodyR, cy - bodyR, bodyR * 2.0f, bodyR * 2.0f, 1.0f);

        // --- Indicator line ---
        float indicatorR = bodyR * 0.7f;
        float ix = cx + indicatorR * std::sin(valueAngle);
        float iy = cy - indicatorR * std::cos(valueAngle);

        g.setColour(juce::Colour(0xff9b4fd4));
        g.drawLine(cx, cy, ix, iy, 2.0f);

        g.setColour(juce::Colour(0xffffffff));
        g.fillEllipse(ix - 2.0f, iy - 2.0f, 4.0f, 4.0f);
    }

    void mouseEnter(const juce::MouseEvent& e) override
    {
        juce::Slider::mouseEnter(e);
        setTooltip(getTextFromValue(getValue()));
    }

private:
    CustomKnobLookAndFeel laf;
};
