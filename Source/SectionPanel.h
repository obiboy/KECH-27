#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>

class SectionPanel : public juce::Component
{
public:
    explicit SectionPanel(const juce::String& sectionTitle)
        : title(sectionTitle) {}

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(2.0f);

        // Dark panel background
        g.setColour(juce::Colour(0xff1c1c1e));
        g.fillRoundedRectangle(bounds, 6.0f);

        // Subtle border
        g.setColour(juce::Colour(0xff3a3a3a));
        g.drawRoundedRectangle(bounds, 6.0f, 1.0f);

        // Title bar at top
        juce::Rectangle<float> titleBar(bounds.getX(), bounds.getY(),
                                        bounds.getWidth(), 20.0f);
        g.setColour(juce::Colour(0xff252528));
        g.fillRoundedRectangle(titleBar, 6.0f);
        // Square off bottom corners of title bar
        g.fillRect(titleBar.getX(), titleBar.getY() + 10.0f,
                   titleBar.getWidth(), 10.0f);

        // Title text
        g.setColour(juce::Colour(0xff7b2fbe));
        g.setFont(juce::Font(juce::FontOptions().withHeight(10.5f).withStyle("Bold")));
        g.drawText(title, titleBar.toNearestInt(),
                   juce::Justification::centred, false);
    }

private:
    juce::String title;
};