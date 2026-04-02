#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include "CustomKnob.h"
#include "SectionPanel.h"
#include "ADSRDisplay.h"
#include "LFODisplay.h"
#include "FilterDisplay.h"
#include "DelayDisplay.h"
#include "ReverbDisplay.h"
#include "SavePresetOverlay.h"

using Attachment       = juce::AudioProcessorValueTreeState::SliderAttachment;
using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
using ComboAttachment  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

// ---------------------------------------------------------------
//  Vertical tab LookAndFeel
// ---------------------------------------------------------------
class VerticalTabLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawButtonBackground(juce::Graphics&, juce::Button&,
                              const juce::Colour&, bool, bool) override;
    void drawButtonText(juce::Graphics&, juce::TextButton&,
                        bool, bool) override;
};

// ---------------------------------------------------------------
//  Editor
// ---------------------------------------------------------------
class Kech27AudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit Kech27AudioProcessorEditor(Kech27AudioProcessor&);
    ~Kech27AudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void paintOverChildren(juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;

private:
    Kech27AudioProcessor& audioProcessor;

    // ---- Save preset overlay ----
    SavePresetOverlay savePresetOverlay;

    // ---- LookAndFeel ----
    VerticalTabLookAndFeel verticalTabLaf;

    // ---- Keyboard ----
    juce::MidiKeyboardComponent keyboard;

    // ---- Section panels ----
    SectionPanel oscFxPanel     { "SUB OSC" };
    SectionPanel ampEnvPanel    { "AMP ENV" };
    SectionPanel filterPanel    { "FILTER" };
    SectionPanel noisePanel     { "NOISE" };
    SectionPanel lfoPanel       { "LFO" };
    SectionPanel filterEnvPanel { "FILTER ENV" };
    SectionPanel fxPanel        { "FX" };

    // ---- Visualizations ----
    ADSRDisplay   ampEnvDisplay;
    ADSRDisplay   filterEnvDisplay;
    LFODisplay    lfoDisplay;
    FilterDisplay filterDisplay;
    DelayDisplay  delayDisplay;
    ReverbDisplay reverbDisplay;

    // ---- FX tab buttons ----
    juce::TextButton fxDelayTabButton;
    juce::TextButton fxReverbTabButton;
    juce::TextButton fxModTabButton;

    // ---- Preset selector ----
    juce::ComboBox   folderBox;
    juce::ComboBox   presetBox;
    juce::TextButton presetPrevButton  { "<" };
    juce::TextButton presetNextButton  { ">" };
    juce::TextButton presetSaveButton  { "Save" };
    juce::TextButton presetFolderButton{ "..." };
    std::unique_ptr<juce::FileChooser> fileChooser;

    // ---- Title bar volume ----
    juce::Slider volumeSlider;
    juce::Label  volumeSliderLabel;
    std::unique_ptr<Attachment> volumeSliderAttach;

    // ---- SUB OSC ----
    CustomKnob  subLevelKnob;
    juce::Label subLevelLabel;
    std::unique_ptr<Attachment> subLevelAttach;

    // ---- Filter ----
    CustomKnob  cutoffKnob, resonanceKnob, filterEnvAmtKnob;
    juce::Label cutoffLabel, resonanceLabel, filterEnvAmtLabel;
    std::unique_ptr<Attachment> cutoffAttach, resonanceAttach, filterEnvAmtAttach;

    // ---- Amp ENV ----
    CustomKnob  ampAttackKnob,  ampDecayKnob,  ampSustainKnob,  ampReleaseKnob;
    juce::Label ampAttackLabel, ampDecayLabel, ampSustainLabel, ampReleaseLabel;
    std::unique_ptr<Attachment> ampAttackAttach, ampDecayAttach,
                                ampSustainAttach, ampReleaseAttach;

    // ---- Filter ENV ----
    CustomKnob  filterAttackKnob,  filterDecayKnob,
                filterSustainKnob, filterReleaseKnob;
    juce::Label filterAttackLabel, filterDecayLabel,
                filterSustainLabel, filterReleaseLabel;
    std::unique_ptr<Attachment> filterAttackAttach, filterDecayAttach,
                                filterSustainAttach, filterReleaseAttach;

    // ---- LFO ----
    CustomKnob     lfoRateKnob, lfoToPitchKnob, lfoToFilterKnob;
    juce::Label    lfoRateLabel, lfoToPitchLabel, lfoToFilterLabel;
    juce::ComboBox lfoWaveformBox;
    juce::Label    lfoWaveformLabel;
    std::unique_ptr<Attachment>      lfoRateAttach, lfoToPitchAttach,
                                     lfoToFilterAttach;
    std::unique_ptr<ComboAttachment> lfoWaveformAttach;

    // ---- Chorus ----
    juce::ToggleButton chorusIButton  { "I" };
    juce::ToggleButton chorusIIButton { "II" };

    // ---- Portamento ----
    CustomKnob         portaTimeKnob;
    juce::Label        portaTimeLabel;
    juce::ToggleButton portaOnButton { "On" };
    std::unique_ptr<Attachment>       portaTimeAttach;
    std::unique_ptr<ButtonAttachment> portaOnAttach;

    // ---- Noise ----
    CustomKnob     noiseLevelKnob, noiseToneKnob;
    juce::Label    noiseLevelLabel, noiseToneLabel;
    juce::ComboBox noiseColorBox;
    juce::Label    noiseColorLabel;
    std::unique_ptr<Attachment>      noiseLevelAttach, noiseToneAttach;
    std::unique_ptr<ComboAttachment> noiseColorAttach;

    // ---- Reverb ----
    CustomKnob  reverbSizeKnob,    reverbDecayKnob,
                reverbDampingKnob, reverbMixKnob;
    juce::Label reverbSizeLabel,   reverbDecayLabel,
                reverbDampingLabel,reverbMixLabel;
    std::unique_ptr<Attachment> reverbSizeAttach,    reverbDecayAttach,
                                reverbDampingAttach, reverbMixAttach;

    // ---- Delay ----
    CustomKnob         delayTimeKnob,     delayFeedbackKnob,
                       delayDampingKnob,  delayMixKnob;
    juce::Label        delayTimeLabel,    delayFeedbackLabel,
                       delayDampingLabel, delayMixLabel;
    juce::ToggleButton delaySyncButton { "Sync" };
    std::unique_ptr<Attachment>       delayTimeAttach,    delayFeedbackAttach,
                                      delayDampingAttach, delayMixAttach;
    std::unique_ptr<ButtonAttachment> delaySyncAttach;

    // ---- Unison ----
    juce::ToggleButton unisonOnButton  { "On" };
    CustomKnob         unisonDetuneKnob;
    juce::Label        unisonDetuneLabel;
    std::unique_ptr<ButtonAttachment> unisonOnAttach;
    std::unique_ptr<Attachment>       unisonDetuneAttach;

    // ---- Bit Crusher ----
    juce::ToggleButton bitCrusherOnButton { "On" };
    CustomKnob         bitDepthKnob;
    juce::Label        bitDepthLabel;
    CustomKnob         bitCrushRateKnob;
    juce::Label        bitCrushRateLabel;
    std::unique_ptr<ButtonAttachment> bitCrusherOnAttach;
    std::unique_ptr<Attachment>       bitDepthAttach;
    std::unique_ptr<Attachment>       bitCrushRateAttach;

    // ---- Performance ----
    CustomKnob  pitchBendRangeKnob;
    juce::Label pitchBendRangeLabel;
    std::unique_ptr<Attachment> pitchBendRangeAttach;

    // ---- Chorus mode listener ----
    struct ChorusModeListener
        : public juce::AudioProcessorValueTreeState::Listener
    {
        Kech27AudioProcessorEditor& editor;
        ChorusModeListener(Kech27AudioProcessorEditor& e) : editor(e) {}
        void parameterChanged(const juce::String&, float) override
        {
            juce::MessageManager::callAsync([this]()
            {
                editor.syncChorusButtons();
            });
        }
    };
    ChorusModeListener chorusModeListener { *this };

    // ---- Stored layout values for paint() / paintOverChildren() ----
    int filterPanelX  = 0;
    int contentYStart = 0;
    int modSectionX   = 0;
    int modSectionY   = 0;
    int modSectionW   = 0;
    int modSectionH   = 0;

    // ---- Helpers ----
    void setupKnob(CustomKnob& knob, juce::Label& label, const juce::String& labelText);
    void layoutKnobColumn(CustomKnob& knob, juce::Label& label, juce::Rectangle<int> area, int maxKnobSize = 60);
    void setupKnobDefault(CustomKnob& knob, const juce::String& paramId);
    void updateFxTabVisibility();
    void refreshFolderBox();
    void refreshPresetBox();
    void syncChorusButtons();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Kech27AudioProcessorEditor)
};