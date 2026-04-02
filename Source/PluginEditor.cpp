#include "PluginEditor.h"

// ---------------------------------------------------------------
//  Helpers
// ---------------------------------------------------------------
// ---------------------------------------------------------------
//  setupKnob
// ---------------------------------------------------------------
void Kech27AudioProcessorEditor::setupKnob(CustomKnob& knob,
                                              juce::Label& label,
                                              const juce::String& text)
{
    addAndMakeVisible(knob);

    label.setText(text, juce::dontSendNotification);
    label.setFont(juce::Font(juce::FontOptions().withHeight(9.0f)));
    label.setColour(juce::Label::textColourId, juce::Colour(0xff888888));
    label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label);
}

void Kech27AudioProcessorEditor::setupKnobDefault(CustomKnob& knob,
                                                    const juce::String& paramId)
{
    auto* param = audioProcessor.apvts.getParameter(paramId);
    if (param != nullptr)
    {
        float defaultVal = param->getDefaultValue();
        float start      = knob.getMinimum();
        float end        = knob.getMaximum();
        float realDefault = start + defaultVal * (end - start);
        knob.setDoubleClickReturnValue(true, realDefault);
    }
}

// ---------------------------------------------------------------
//  layoutKnobColumn
// ---------------------------------------------------------------
void Kech27AudioProcessorEditor::layoutKnobColumn(CustomKnob& knob,
                                                     juce::Label& label,
                                                     juce::Rectangle<int> area,
                                                     int maxKnobSize)
{
    const int labelH = 13;
    int knobH  = juce::jmin(area.getHeight() - labelH, maxKnobSize);
    int totalH = labelH + knobH;
    int startY = area.getY() + (area.getHeight() - totalH) / 2;

    label.setBounds(area.getX(), startY,
                    area.getWidth(), labelH);

    knob.setBounds(area.getX(),     startY + labelH,
                   area.getWidth(), knobH);
}

// ---------------------------------------------------------------
//  FX tab visibility
// ---------------------------------------------------------------
void Kech27AudioProcessorEditor::updateFxTabVisibility()
{
    bool showDelay  = fxDelayTabButton .getToggleState();
    bool showReverb = fxReverbTabButton.getToggleState();
    bool showMod    = fxModTabButton   .getToggleState();

    // Delay
    delayDisplay      .setVisible(showDelay);
    delayTimeKnob     .setVisible(showDelay);
    delayTimeLabel    .setVisible(showDelay);
    delayFeedbackKnob .setVisible(showDelay);
    delayFeedbackLabel.setVisible(showDelay);
    delayDampingKnob  .setVisible(showDelay);
    delayDampingLabel .setVisible(showDelay);
    delayMixKnob      .setVisible(showDelay);
    delayMixLabel     .setVisible(showDelay);
    delaySyncButton   .setVisible(showDelay);

    // Reverb
    reverbDisplay      .setVisible(showReverb);
    reverbSizeKnob     .setVisible(showReverb);
    reverbSizeLabel    .setVisible(showReverb);
    reverbDecayKnob    .setVisible(showReverb);
    reverbDecayLabel   .setVisible(showReverb);
    reverbDampingKnob  .setVisible(showReverb);
    reverbDampingLabel .setVisible(showReverb);
    reverbMixKnob      .setVisible(showReverb);
    reverbMixLabel     .setVisible(showReverb);

    // Mod
    chorusIButton      .setVisible(showMod);
    chorusIIButton     .setVisible(showMod);
    unisonOnButton     .setVisible(showMod);
    unisonDetuneKnob   .setVisible(showMod);
    unisonDetuneLabel  .setVisible(showMod);
    bitCrusherOnButton .setVisible(showMod);
    bitDepthKnob       .setVisible(showMod);
    bitDepthLabel      .setVisible(showMod);
    bitCrushRateKnob   .setVisible(showMod);
    bitCrushRateLabel  .setVisible(showMod);
    portaTimeKnob      .setVisible(showMod);
    portaTimeLabel     .setVisible(showMod);
    portaOnButton      .setVisible(showMod);
    pitchBendRangeKnob .setVisible(showMod);
    pitchBendRangeLabel.setVisible(showMod);

    repaint();
}

// ---------------------------------------------------------------
//  Preset box
// ---------------------------------------------------------------
void Kech27AudioProcessorEditor::refreshFolderBox()
{
    folderBox.clear(juce::dontSendNotification);
    auto& pm    = audioProcessor.presetManager;
    auto& names = pm.getFolderNames();

    for (int i = 0; i < names.size(); ++i)
        folderBox.addItem(names[i], i + 1);

    int idx = pm.getCurrentFolderIndex();
    folderBox.setSelectedItemIndex(
        juce::jmax(0, idx),
        juce::dontSendNotification);
}

void Kech27AudioProcessorEditor::refreshPresetBox()
{
    presetBox.clear(juce::dontSendNotification);
    auto& pm    = audioProcessor.presetManager;
    auto& names = pm.getPresetNames();

    for (int i = 0; i < names.size(); ++i)
        presetBox.addItem(names[i], i + 1);

    presetBox.setSelectedItemIndex(
        juce::jmax(0, pm.getCurrentPresetIndex()),
        juce::dontSendNotification);

    if (names.isEmpty())
        presetBox.setText("No Presets", juce::dontSendNotification);
}

// ---------------------------------------------------------------
//  Visibility changed
// ---------------------------------------------------------------
void Kech27AudioProcessorEditor::visibilityChanged()
{
    if (isVisible())
        updateFxTabVisibility();
}
// ---------------------------------------------------------------
//  VerticalTabLookAndFeel
// ---------------------------------------------------------------
void VerticalTabLookAndFeel::drawButtonBackground(juce::Graphics& g,
                                                   juce::Button& button,
                                                   const juce::Colour&,
                                                   bool isHighlighted,
                                                   bool isDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);
    bool isOn   = button.getToggleState();

    if (isOn)
        g.setColour(juce::Colour(0xff2d1050));
    else if (isHighlighted || isDown)
        g.setColour(juce::Colour(0xff2a2a2e));
    else
        g.setColour(juce::Colour(0xff1c1c1e));

    g.fillRoundedRectangle(bounds, 4.0f);

    g.setColour(isOn ? juce::Colour(0xff7b2fbe)
                     : juce::Colour(0xff3a3a3a));
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
}

void VerticalTabLookAndFeel::drawButtonText(juce::Graphics& g,
                                             juce::TextButton& button,
                                             bool, bool)
{
    bool isOn = button.getToggleState();
    g.setColour(isOn ? juce::Colour(0xff7b2fbe)
                     : juce::Colour(0xff888888));
    g.setFont(juce::Font(juce::FontOptions().withHeight(10.0f)
                                            .withStyle("Bold")));

    auto bounds = button.getLocalBounds().toFloat();
    g.saveState();
    g.addTransform(juce::AffineTransform::rotation(
        -juce::MathConstants<float>::halfPi,
        bounds.getCentreX(),
        bounds.getCentreY()));

    juce::Rectangle<float> rotatedBounds(
        bounds.getCentreX() - bounds.getHeight() * 0.5f,
        bounds.getCentreY() - bounds.getWidth()  * 0.5f,
        bounds.getHeight(),
        bounds.getWidth());

    g.drawFittedText(button.getButtonText(),
                     rotatedBounds.toNearestInt(),
                     juce::Justification::centred, 1);
    g.restoreState();
}

void Kech27AudioProcessorEditor::syncChorusButtons()
{
    int mode = (int)audioProcessor.apvts
                   .getRawParameterValue("chorusMode")->load();

    chorusIButton .setToggleState(mode == 1 || mode == 3,
                                  juce::dontSendNotification);
    chorusIIButton.setToggleState(mode == 2 || mode == 3,
                                  juce::dontSendNotification);
}

// ---------------------------------------------------------------
//  Constructor
// ---------------------------------------------------------------
Kech27AudioProcessorEditor::Kech27AudioProcessorEditor(Kech27AudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p),
      keyboard(p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard),
      ampEnvDisplay   (p.apvts, "ampAttack",    "ampDecay",    "ampSustain",    "ampRelease"),
      filterEnvDisplay(p.apvts, "filterAttack", "filterDecay", "filterSustain", "filterRelease"),
      lfoDisplay      (p.apvts, "lfoWaveform",  "lfoRate"),
      filterDisplay   (p.apvts, "cutoff",       "resonance"),
      delayDisplay    (p.apvts, "delayTime",     "delayFeedback", "delayMix"),
      reverbDisplay   (p.apvts, "reverbSize",    "reverbDecay",   "reverbMix", "reverbDamping")
{
    setSize(1000, 570);

    auto& apvts = audioProcessor.apvts;

    // ---- Keyboard ----
    keyboard.setAvailableRange(36, 96);
    keyboard.setOctaveForMiddleC(4);
    keyboard.setScrollButtonsVisible(false);
    keyboard.setColour(juce::MidiKeyboardComponent::whiteNoteColourId,
                       juce::Colour(0xffe8e8e8));
    keyboard.setColour(juce::MidiKeyboardComponent::blackNoteColourId,
                       juce::Colour(0xff1a1a1a));
    keyboard.setColour(juce::MidiKeyboardComponent::keyDownOverlayColourId,
                       juce::Colour(0xff7b2fbe));
    keyboard.setColour(juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId,
                       juce::Colour(0x447b2fbe));
    keyboard.setColour(juce::MidiKeyboardComponent::upDownButtonArrowColourId,
                       juce::Colour(0xff7b2fbe));
    keyboard.setColour(juce::MidiKeyboardComponent::upDownButtonBackgroundColourId,
                       juce::Colour(0xff1c1c1e));
    addAndMakeVisible(keyboard);

    // ---- Section panels ----
    addAndMakeVisible(oscFxPanel);
    addAndMakeVisible(ampEnvPanel);
    addAndMakeVisible(filterPanel);
    addAndMakeVisible(noisePanel);
    addAndMakeVisible(lfoPanel);
    addAndMakeVisible(filterEnvPanel);
    addAndMakeVisible(fxPanel);

    // ---- Visualizations ----
    addAndMakeVisible(ampEnvDisplay);
    addAndMakeVisible(filterEnvDisplay);
    addAndMakeVisible(lfoDisplay);
    addAndMakeVisible(filterDisplay);
    addAndMakeVisible(delayDisplay);
    addAndMakeVisible(reverbDisplay);

    // ---- SUB OSC ----
    setupKnob(subLevelKnob, subLevelLabel, "SUB");
    subLevelAttach = std::make_unique<Attachment>(apvts, "subLevel", subLevelKnob);
    setupKnobDefault(subLevelKnob, "subLevel");

    // ---- Filter ----
    setupKnob(cutoffKnob,       cutoffLabel,       "CUTOFF");
    setupKnob(resonanceKnob,    resonanceLabel,    "RESO");
    setupKnob(filterEnvAmtKnob, filterEnvAmtLabel, "ENV AMT");
    cutoffAttach       = std::make_unique<Attachment>(apvts, "cutoff",       cutoffKnob);
    resonanceAttach    = std::make_unique<Attachment>(apvts, "resonance",    resonanceKnob);
    filterEnvAmtAttach = std::make_unique<Attachment>(apvts, "filterEnvAmt", filterEnvAmtKnob);
    setupKnobDefault(cutoffKnob,       "cutoff");
    setupKnobDefault(resonanceKnob,    "resonance");
    setupKnobDefault(filterEnvAmtKnob, "filterEnvAmt");

    // ---- Amp ENV ----
    setupKnob(ampAttackKnob,  ampAttackLabel,  "ATK");
    setupKnob(ampDecayKnob,   ampDecayLabel,   "DCY");
    setupKnob(ampSustainKnob, ampSustainLabel, "SUS");
    setupKnob(ampReleaseKnob, ampReleaseLabel, "REL");
    ampAttackAttach  = std::make_unique<Attachment>(apvts, "ampAttack",  ampAttackKnob);
    ampDecayAttach   = std::make_unique<Attachment>(apvts, "ampDecay",   ampDecayKnob);
    ampSustainAttach = std::make_unique<Attachment>(apvts, "ampSustain", ampSustainKnob);
    ampReleaseAttach = std::make_unique<Attachment>(apvts, "ampRelease", ampReleaseKnob);
    setupKnobDefault(ampAttackKnob,  "ampAttack");
    setupKnobDefault(ampDecayKnob,   "ampDecay");
    setupKnobDefault(ampSustainKnob, "ampSustain");
    setupKnobDefault(ampReleaseKnob, "ampRelease");

    // ---- Filter ENV ----
    setupKnob(filterAttackKnob,  filterAttackLabel,  "ATK");
    setupKnob(filterDecayKnob,   filterDecayLabel,   "DCY");
    setupKnob(filterSustainKnob, filterSustainLabel, "SUS");
    setupKnob(filterReleaseKnob, filterReleaseLabel, "REL");
    filterAttackAttach  = std::make_unique<Attachment>(apvts, "filterAttack",  filterAttackKnob);
    filterDecayAttach   = std::make_unique<Attachment>(apvts, "filterDecay",   filterDecayKnob);
    filterSustainAttach = std::make_unique<Attachment>(apvts, "filterSustain", filterSustainKnob);
    filterReleaseAttach = std::make_unique<Attachment>(apvts, "filterRelease", filterReleaseKnob);
    setupKnobDefault(filterAttackKnob,  "filterAttack");
    setupKnobDefault(filterDecayKnob,   "filterDecay");
    setupKnobDefault(filterSustainKnob, "filterSustain");
    setupKnobDefault(filterReleaseKnob, "filterRelease");

    // ---- LFO ----
    setupKnob(lfoRateKnob,     lfoRateLabel,     "RATE");
    setupKnob(lfoToPitchKnob,  lfoToPitchLabel,  "-> PITCH");
    setupKnob(lfoToFilterKnob, lfoToFilterLabel, "-> FILTER");
    lfoWaveformLabel.setVisible(false);
    lfoWaveformBox.addItem("Triangle", 1);
    lfoWaveformBox.addItem("Sine",     2);
    lfoWaveformBox.addItem("Square",   3);
    lfoWaveformBox.setColour(juce::ComboBox::backgroundColourId,
                             juce::Colour(0xff252528));
    lfoWaveformBox.setColour(juce::ComboBox::textColourId,
                             juce::Colour(0xff7b2fbe));
    lfoWaveformBox.setColour(juce::ComboBox::outlineColourId,
                             juce::Colour(0xff3a3a3a));
    addAndMakeVisible(lfoWaveformBox);
    lfoRateAttach      = std::make_unique<Attachment>(apvts, "lfoRate",      lfoRateKnob);
    lfoToPitchAttach   = std::make_unique<Attachment>(apvts, "lfoToPitch",   lfoToPitchKnob);
    lfoToFilterAttach  = std::make_unique<Attachment>(apvts, "lfoToFilter",  lfoToFilterKnob);
    lfoWaveformAttach  = std::make_unique<ComboAttachment>(apvts, "lfoWaveform",
                                                           lfoWaveformBox);
    setupKnobDefault(lfoRateKnob,     "lfoRate");
    setupKnobDefault(lfoToPitchKnob,  "lfoToPitch");
    setupKnobDefault(lfoToFilterKnob, "lfoToFilter");

    // ---- Noise ----
    setupKnob(noiseLevelKnob, noiseLevelLabel, "LEVEL");
    setupKnob(noiseToneKnob,  noiseToneLabel,  "TONE");
    noiseColorLabel.setVisible(false);
    noiseColorBox.addItem("White", 1);
    noiseColorBox.addItem("Pink",  2);
    noiseColorBox.addItem("Brown", 3);
    noiseColorBox.setColour(juce::ComboBox::backgroundColourId,
                            juce::Colour(0xff252528));
    noiseColorBox.setColour(juce::ComboBox::textColourId,
                            juce::Colour(0xff7b2fbe));
    noiseColorBox.setColour(juce::ComboBox::outlineColourId,
                            juce::Colour(0xff3a3a3a));
    addAndMakeVisible(noiseColorBox);
    noiseLevelAttach = std::make_unique<Attachment>(apvts, "noiseLevel", noiseLevelKnob);
    noiseToneAttach  = std::make_unique<Attachment>(apvts, "noiseTone",  noiseToneKnob);
    noiseColorAttach = std::make_unique<ComboAttachment>(apvts, "noiseColor",
                                                         noiseColorBox);
    setupKnobDefault(noiseLevelKnob, "noiseLevel");
    setupKnobDefault(noiseToneKnob,  "noiseTone");

    // ---- Chorus ----
    auto styleToggle = [](juce::ToggleButton& btn)
    {
        btn.setColour(juce::ToggleButton::textColourId,
                      juce::Colour(0xffaaaaaa));
        btn.setColour(juce::ToggleButton::tickColourId,
                      juce::Colour(0xff7b2fbe));
        btn.setColour(juce::ToggleButton::tickDisabledColourId,
                      juce::Colour(0xff444444));
    };

    styleToggle(chorusIButton);
    styleToggle(chorusIIButton);
    addAndMakeVisible(chorusIButton);
    addAndMakeVisible(chorusIIButton);
    chorusIButton.setToggleState(true, juce::dontSendNotification);

    auto updateChorusMode = [this]()
    {
        bool i  = chorusIButton .getToggleState();
        bool ii = chorusIIButton.getToggleState();
        int mode = 0;
        if  (i && !ii) mode = 1;
        if (!i &&  ii) mode = 2;
        if  (i &&  ii) mode = 3;
        audioProcessor.apvts.getParameter("chorusMode")
            ->setValueNotifyingHost(
                audioProcessor.apvts.getParameter("chorusMode")
                    ->convertTo0to1((float)mode));
    };

    chorusIButton .onClick = updateChorusMode;
    chorusIIButton.onClick = updateChorusMode;

    // ---- Portamento ----
    setupKnob(portaTimeKnob, portaTimeLabel, "TIME");
    styleToggle(portaOnButton);
    addAndMakeVisible(portaOnButton);
    portaTimeAttach = std::make_unique<Attachment>(apvts, "portaTime", portaTimeKnob);
    portaOnAttach   = std::make_unique<ButtonAttachment>(apvts, "portaOn", portaOnButton);
    setupKnobDefault(portaTimeKnob, "portaTime");

    // ---- Reverb ----
    setupKnob(reverbSizeKnob,    reverbSizeLabel,    "SIZE");
    setupKnob(reverbDecayKnob,   reverbDecayLabel,   "DECAY");
    setupKnob(reverbDampingKnob, reverbDampingLabel, "DAMP");
    setupKnob(reverbMixKnob,     reverbMixLabel,     "MIX");
    reverbSizeAttach    = std::make_unique<Attachment>(apvts, "reverbSize",    reverbSizeKnob);
    reverbDecayAttach   = std::make_unique<Attachment>(apvts, "reverbDecay",   reverbDecayKnob);
    reverbDampingAttach = std::make_unique<Attachment>(apvts, "reverbDamping", reverbDampingKnob);
    reverbMixAttach     = std::make_unique<Attachment>(apvts, "reverbMix",     reverbMixKnob);
    setupKnobDefault(reverbSizeKnob,    "reverbSize");
    setupKnobDefault(reverbDecayKnob,   "reverbDecay");
    setupKnobDefault(reverbDampingKnob, "reverbDamping");
    setupKnobDefault(reverbMixKnob,     "reverbMix");

    // ---- Delay ----
    setupKnob(delayTimeKnob,     delayTimeLabel,     "TIME");
    setupKnob(delayFeedbackKnob, delayFeedbackLabel, "FDBK");
    setupKnob(delayDampingKnob,  delayDampingLabel,  "DAMP");
    setupKnob(delayMixKnob,      delayMixLabel,      "MIX");
    styleToggle(delaySyncButton);
    addAndMakeVisible(delaySyncButton);
    delayTimeAttach     = std::make_unique<Attachment>(apvts, "delayTime",     delayTimeKnob);
    delayFeedbackAttach = std::make_unique<Attachment>(apvts, "delayFeedback", delayFeedbackKnob);
    delayDampingAttach  = std::make_unique<Attachment>(apvts, "delayDamping",  delayDampingKnob);
    delayMixAttach      = std::make_unique<Attachment>(apvts, "delayMix",      delayMixKnob);
    delaySyncAttach     = std::make_unique<ButtonAttachment>(apvts, "delaySync", delaySyncButton);
    setupKnobDefault(delayTimeKnob,     "delayTime");
    setupKnobDefault(delayFeedbackKnob, "delayFeedback");
    setupKnobDefault(delayDampingKnob,  "delayDamping");
    setupKnobDefault(delayMixKnob,      "delayMix");

    // ---- Unison ----
    styleToggle(unisonOnButton);
    addAndMakeVisible(unisonOnButton);
    setupKnob(unisonDetuneKnob, unisonDetuneLabel, "DETUNE");
    unisonOnAttach     = std::make_unique<ButtonAttachment>(apvts, "unisonOn",
                                                            unisonOnButton);
    unisonDetuneAttach = std::make_unique<Attachment>(apvts, "unisonDetune",
                                                      unisonDetuneKnob);
    setupKnobDefault(unisonDetuneKnob, "unisonDetune");

    // ---- Bit Crusher ----
    styleToggle(bitCrusherOnButton);
    addAndMakeVisible(bitCrusherOnButton);
    setupKnob(bitDepthKnob,     bitDepthLabel,     "DEPTH");
    setupKnob(bitCrushRateKnob, bitCrushRateLabel, "RATE");
    bitCrusherOnAttach = std::make_unique<ButtonAttachment>(apvts, "bitCrusherOn",
                                                            bitCrusherOnButton);
    bitDepthAttach     = std::make_unique<Attachment>(apvts, "bitDepth",     bitDepthKnob);
    bitCrushRateAttach = std::make_unique<Attachment>(apvts, "bitCrushRate", bitCrushRateKnob);
    setupKnobDefault(bitDepthKnob,     "bitDepth");
    setupKnobDefault(bitCrushRateKnob, "bitCrushRate");

    // ---- Pitch Bend Range ----
    setupKnob(pitchBendRangeKnob, pitchBendRangeLabel, "P.BEND");
    pitchBendRangeAttach = std::make_unique<Attachment>(apvts, "pitchBendRange",
                                                        pitchBendRangeKnob);
    setupKnobDefault(pitchBendRangeKnob, "pitchBendRange");

    // ---- Volume slider ----
    volumeSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    volumeSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 40, 16);
    volumeSlider.setColour(juce::Slider::trackColourId,
                           juce::Colour(0xff7b2fbe));
    volumeSlider.setColour(juce::Slider::backgroundColourId,
                           juce::Colour(0xff252528));
    volumeSlider.setColour(juce::Slider::thumbColourId,
                           juce::Colour(0xff9b4fd4));
    volumeSlider.setColour(juce::Slider::textBoxTextColourId,
                           juce::Colour(0xff7b2fbe));
    volumeSlider.setColour(juce::Slider::textBoxBackgroundColourId,
                           juce::Colour(0xff0d0d0f));
    volumeSlider.setColour(juce::Slider::textBoxOutlineColourId,
                           juce::Colour(0xff0d0d0f));
    addAndMakeVisible(volumeSlider);
    volumeSliderLabel.setText("VOL", juce::dontSendNotification);
    volumeSliderLabel.setFont(juce::Font(juce::FontOptions().withHeight(10.0f)));
    volumeSliderLabel.setColour(juce::Label::textColourId,
                                juce::Colour(0xff888888));
    volumeSliderLabel.setJustificationType(juce::Justification::centredRight);
    addAndMakeVisible(volumeSliderLabel);
    volumeSliderAttach = std::make_unique<Attachment>(apvts, "volume", volumeSlider);

    // ---- FX tab buttons ----
    auto styleTabBtn = [](juce::TextButton& btn)
    {
        btn.setColour(juce::TextButton::buttonColourId,
                      juce::Colour(0xff252528));
        btn.setColour(juce::TextButton::buttonOnColourId,
                      juce::Colour(0xff2d1050));
        btn.setColour(juce::TextButton::textColourOffId,
                      juce::Colour(0xff888888));
        btn.setColour(juce::TextButton::textColourOnId,
                      juce::Colour(0xff7b2fbe));
    };

    fxDelayTabButton .setButtonText("DELAY");
    fxReverbTabButton.setButtonText("REVERB");
    fxModTabButton   .setButtonText("MOD");

    fxDelayTabButton .setRadioGroupId(2);
    fxReverbTabButton.setRadioGroupId(2);
    fxModTabButton   .setRadioGroupId(2);

    fxDelayTabButton .setClickingTogglesState(true);
    fxReverbTabButton.setClickingTogglesState(true);
    fxModTabButton   .setClickingTogglesState(true);

    fxDelayTabButton .setToggleState(true,  juce::dontSendNotification);
    fxReverbTabButton.setToggleState(false, juce::dontSendNotification);
    fxModTabButton   .setToggleState(false, juce::dontSendNotification);

    styleTabBtn(fxDelayTabButton);
    styleTabBtn(fxReverbTabButton);
    styleTabBtn(fxModTabButton);

    fxDelayTabButton .setLookAndFeel(&verticalTabLaf);
    fxReverbTabButton.setLookAndFeel(&verticalTabLaf);
    fxModTabButton   .setLookAndFeel(&verticalTabLaf);

    addAndMakeVisible(fxDelayTabButton);
    addAndMakeVisible(fxReverbTabButton);
    addAndMakeVisible(fxModTabButton);

    fxDelayTabButton .onClick = [this]() { updateFxTabVisibility(); };
    fxReverbTabButton.onClick = [this]() { updateFxTabVisibility(); };
    fxModTabButton   .onClick = [this]() { updateFxTabVisibility(); };

    // ---- Preset selector ----
    auto styleCombo = [](juce::ComboBox& box)
    {
        box.setColour(juce::ComboBox::backgroundColourId,
                      juce::Colour(0xff1c1c1e));
        box.setColour(juce::ComboBox::textColourId,
                      juce::Colour(0xff7b2fbe));
        box.setColour(juce::ComboBox::outlineColourId,
                      juce::Colour(0xff3a3a3a));
        box.setColour(juce::ComboBox::arrowColourId,
                      juce::Colour(0xff7b2fbe));
    };

    styleCombo(folderBox);
    styleCombo(presetBox);
    addAndMakeVisible(folderBox);
    addAndMakeVisible(presetBox);

    auto stylePresetBtn = [](juce::TextButton& btn)
    {
        btn.setColour(juce::TextButton::buttonColourId,
                      juce::Colour(0xff1c1c1e));
        btn.setColour(juce::TextButton::buttonOnColourId,
                      juce::Colour(0xff2d1050));
        btn.setColour(juce::TextButton::textColourOffId,
                      juce::Colour(0xff7b2fbe));
        btn.setColour(juce::TextButton::textColourOnId,
                      juce::Colour(0xff7b2fbe));
    };

    stylePresetBtn(presetPrevButton);
    stylePresetBtn(presetNextButton);
    stylePresetBtn(presetSaveButton);
    stylePresetBtn(presetFolderButton);

    addAndMakeVisible(presetPrevButton);
    addAndMakeVisible(presetNextButton);
    addAndMakeVisible(presetSaveButton);
    addAndMakeVisible(presetFolderButton);

    refreshFolderBox();
    refreshPresetBox();

    folderBox.onChange = [this]()
    {
        int idx = folderBox.getSelectedItemIndex();
        if (idx >= 0)
        {
            audioProcessor.presetManager.selectFolder(idx);
            refreshPresetBox();
        }
    };

    presetBox.onChange = [this]()
    {
        int idx = presetBox.getSelectedItemIndex();
        if (idx >= 0)
            audioProcessor.presetManager.loadPreset(idx);
    };

    presetPrevButton.onClick = [this]()
    {
        audioProcessor.presetManager.loadPrevious();
        refreshPresetBox();
    };

    presetNextButton.onClick = [this]()
    {
        audioProcessor.presetManager.loadNext();
        refreshPresetBox();
    };

    presetSaveButton.onClick = [this]()
    {
        savePresetOverlay.setPresetName(
            audioProcessor.presetManager.getCurrentPresetName());
        savePresetOverlay.setBounds(getLocalBounds());
        savePresetOverlay.setVisible(true);
        savePresetOverlay.toFront(true);
    };

    presetFolderButton.onClick = [this]()
    {
        auto& pm = audioProcessor.presetManager;
        fileChooser = std::make_unique<juce::FileChooser>(
            "Select Preset Root Folder", pm.getRootDirectory());

        auto browserFlags = juce::FileBrowserComponent::openMode
                          | juce::FileBrowserComponent::canSelectDirectories;

        fileChooser->launchAsync(browserFlags,
            [this](const juce::FileChooser& fc)
            {
                auto result = fc.getResult();
                if (result.isDirectory())
                {
                    audioProcessor.presetManager.setRootDirectory(result);
                    refreshFolderBox();
                    refreshPresetBox();
                }
            });
    };

    // ---- Save preset overlay ----
    addChildComponent(savePresetOverlay);

    savePresetOverlay.onSave = [this](const juce::String& folder,
                                      const juce::String& name)
    {
        if (name.isNotEmpty())
        {
            audioProcessor.presetManager.savePreset(name, folder);
            refreshFolderBox();
            refreshPresetBox();
        }
        savePresetOverlay.setVisible(false);
    };

    savePresetOverlay.onCancel = [this]()
    {
        savePresetOverlay.setVisible(false);
    };

    // ---- Chorus mode listener ----
    audioProcessor.apvts.addParameterListener("chorusMode",
                                               &chorusModeListener);

    syncChorusButtons();
    updateFxTabVisibility();
}
// ---------------------------------------------------------------
//  Destructor
// ---------------------------------------------------------------
Kech27AudioProcessorEditor::~Kech27AudioProcessorEditor()
{
    audioProcessor.apvts.removeParameterListener("chorusMode", &chorusModeListener);
    fxDelayTabButton .setLookAndFeel(nullptr);
    fxReverbTabButton.setLookAndFeel(nullptr);
    fxModTabButton   .setLookAndFeel(nullptr);
}

// ---------------------------------------------------------------
//  Paint — background + title
// ---------------------------------------------------------------
void Kech27AudioProcessorEditor::paint(juce::Graphics& g)
{
    // ---------------------------------------------------------------
    //  Background
    // ---------------------------------------------------------------
    g.fillAll(juce::Colour(0xff141416));

    for (int y = 0; y < getHeight(); y += 2)
    {
        g.setColour(juce::Colour(0x08ffffff));
        g.drawHorizontalLine(y, 0.0f, (float)getWidth());
    }

    // ---------------------------------------------------------------
    //  Title bar
    // ---------------------------------------------------------------
    juce::Rectangle<int> titleBar(0, 0, getWidth(), 28);
    g.setColour(juce::Colour(0xff0d0d0f));
    g.fillRect(titleBar);

    // ---------------------------------------------------------------
    //  Filter panel label
    // ---------------------------------------------------------------
    g.setFont(juce::Font(juce::FontOptions().withHeight(9.0f)));
    g.setColour(juce::Colour(0xff7b2fbe));
    g.drawText("VCF",
               filterPanelX + 6, contentYStart + 24,
               60, 12,
               juce::Justification::centredLeft, false);
}

// ---------------------------------------------------------------
//  Paint over children
// ---------------------------------------------------------------
void Kech27AudioProcessorEditor::paintOverChildren(juce::Graphics& g)
{
    if (modSectionW > 0 && fxModTabButton.getToggleState())
    {
        int halfW = modSectionW / 2;
        int halfH = modSectionH / 2;

        // Grid lines
        g.setColour(juce::Colour(0xff3a3a3a));
        g.drawVerticalLine(modSectionX + halfW,
                           (float)modSectionY,
                           (float)(modSectionY + modSectionH));
        g.drawHorizontalLine(modSectionY + halfH,
                             (float)modSectionX,
                             (float)(modSectionX + modSectionW));

        // Section labels
        g.setFont(juce::Font(juce::FontOptions().withHeight(9.0f)
                                                .withStyle("Bold")));
        g.setColour(juce::Colour(0xff7b2fbe));

        g.drawText("CHORUS",
                   modSectionX + 4,         modSectionY + 4,
                   halfW - 8, 12,
                   juce::Justification::centredLeft, false);

        g.drawText("UNISON",
                   modSectionX + halfW + 4, modSectionY + 4,
                   halfW - 8, 12,
                   juce::Justification::centredLeft, false);

        g.drawText("BIT CRUSH",
                   modSectionX + 4,         modSectionY + halfH + 4,
                   halfW - 8, 12,
                   juce::Justification::centredLeft, false);

        g.drawText("PORTA",
                   modSectionX + halfW + 4, modSectionY + halfH + 4,
                   halfW - 8, 12,
                   juce::Justification::centredLeft, false);
    }
}

void Kech27AudioProcessorEditor::resized()
{
    const int titleH    = 28;
    const int keyboardH = 93;
    const int pad       = 5;
    const int rowGap    = 6;

    // ---- Title bar elements ----
    const int volLabelW   = 30;
    const int volSliderW  = 140;
    const int presetBtnW  = 20;
    const int presetBoxW  = 160;
    const int presetSaveW = 36;
    const int presetY     = 4;
    const int presetH     = 20;
    // Preset selector — left side
    const int folderBoxW   = 120;
    const int presetFolderW = 24;
   
    presetPrevButton  .setBounds(6,
                                 presetY, presetBtnW, presetH);
    folderBox         .setBounds(6 + presetBtnW + 2,
                                 presetY, folderBoxW, presetH);
    presetBox         .setBounds(6 + presetBtnW + 2 + folderBoxW + 2,
                                 presetY, presetBoxW, presetH);
    presetNextButton  .setBounds(6 + presetBtnW + 2 + folderBoxW + 2
                                 + presetBoxW + 2,
                                 presetY, presetBtnW, presetH);
    presetSaveButton  .setBounds(6 + presetBtnW + 2 + folderBoxW + 2
                                 + presetBoxW + 2 + presetBtnW + 4,
                                 presetY, presetSaveW, presetH);
    presetFolderButton.setBounds(6 + presetBtnW + 2 + folderBoxW + 2
                                 + presetBoxW + 2 + presetBtnW + 4
                                 + presetSaveW + 4,
                                 presetY, presetFolderW, presetH);

    // Volume slider — right side
    volumeSliderLabel.setBounds(getWidth() - volSliderW - volLabelW - 8,
                                presetY + 10, volLabelW, presetH);
    volumeSlider     .setBounds(getWidth() - volSliderW - 8,
                                presetY + 10, volSliderW, presetH);

    // Master tune knob — left of volume
    /*masterTuneKnob .setBounds(getWidth() - volSliderW - volLabelW
                              - tuneKnobW - 14,
                              knobY, tuneKnobW, knobH);
    masterTuneLabel.setBounds(getWidth() - volSliderW - volLabelW
                              - tuneKnobW - 14,
                              knobY + knobH - 4, tuneKnobW, 12);*/

    // ---- Content area ----
    contentYStart = titleH + pad;
    int totalContentH = getHeight() - titleH - keyboardH - pad * 2 - rowGap;
    int row1H         = (int)(totalContentH * 0.48f);
    int row2H         = totalContentH - row1H;
    int contentH      = row1H;
    int contentY1     = titleH + pad;
    int contentY2     = contentY1 + row1H + rowGap;
    int totalW        = getWidth() - pad * 2;

    // ---- Row 1 widths ----
    const int oscFxW  = 120;
    const int ampEnvW = 350;
    const int noiseW  = 140;
    const int filterW = totalW - oscFxW - ampEnvW - noiseW - pad * 3;

    // ---- Row 2 widths ----
    const int fxW        = 310;
    const int filterEnvW = 370;
    const int lfoW       = totalW - fxW - filterEnvW - pad * 2;

    // ================================================================
    // ROW 1
    // ================================================================
    int x = pad;

    // --- SUB OSC panel ---
    oscFxPanel.setBounds(x, contentY1, oscFxW, contentH);
    {
        int kw    = 105;
        int kh    = 105 + 13;
        int kx    = x + (oscFxW - kw) / 2;
        int knobY = contentY1 + (contentH - kh) / 2;
        layoutKnobColumn(subLevelKnob, subLevelLabel,
                         { kx, knobY, kw, kh }, 105);
    }
    x += oscFxW + pad;

    // --- Amp ENV panel ---
    ampEnvPanel.setBounds(x, contentY1, ampEnvW, contentH);
    {
        int maxKnobH   = 60;
        int labelH     = 13;
        int dispH      = 110;
        int knobBlockH = labelH + maxKnobH;
        int kw         = (ampEnvW - 12) / 4;

        int knobY = contentY1 + contentH - knobBlockH - 4;
        int dispY = contentY1 + 22;

        ampEnvDisplay.setBounds(x + 6, dispY, ampEnvW - 12, dispH);

        layoutKnobColumn(ampAttackKnob,  ampAttackLabel,
            { x + 6,          knobY, kw, knobBlockH });
        layoutKnobColumn(ampDecayKnob,   ampDecayLabel,
            { x + 6 + kw,     knobY, kw, knobBlockH });
        layoutKnobColumn(ampSustainKnob, ampSustainLabel,
            { x + 6 + kw * 2, knobY, kw, knobBlockH });
        layoutKnobColumn(ampReleaseKnob, ampReleaseLabel,
            { x + 6 + kw * 3, knobY, kw, knobBlockH });
    }
    x += ampEnvW + pad;

    // --- Filter panel ---
    filterPanel.setBounds(x, contentY1, filterW, contentH);
    filterPanelX = x;
    {
        int maxKnobH    = 60;
        int labelH      = 13;
        int dispH       = 110;
        int knobBlockH  = labelH + maxKnobH;
        int pad2        = 4;
        int filterKnobY = contentY1 + contentH - knobBlockH - pad2;
        int filterKw    = (filterW - 12) / 3;
        int dispY       = contentY1 + 22;

        filterDisplay.setBounds(x + 6, dispY, filterW - 12, dispH);

        layoutKnobColumn(cutoffKnob,       cutoffLabel,
            { x + 6,              filterKnobY, filterKw, knobBlockH });
        layoutKnobColumn(resonanceKnob,    resonanceLabel,
            { x + 6 + filterKw,   filterKnobY, filterKw, knobBlockH });
        layoutKnobColumn(filterEnvAmtKnob, filterEnvAmtLabel,
            { x + 6 + filterKw*2, filterKnobY, filterKw, knobBlockH });
    }
    x += filterW + pad;

    // --- Noise panel ---
    noisePanel.setBounds(x, contentY1, noiseW, contentH);
    {
        int maxKnobH   = 60;
        int labelH     = 13;
        int knobBlockH = labelH + maxKnobH;
        int kw         = (noiseW - 12) / 2;
        int knobY      = contentY1 + contentH - knobBlockH - 4;
        int comboY     = knobY - 26;

        layoutKnobColumn(noiseLevelKnob, noiseLevelLabel,
            { x + 6,      knobY, kw, knobBlockH });
        layoutKnobColumn(noiseToneKnob,  noiseToneLabel,
            { x + 6 + kw, knobY, kw, knobBlockH });

        noiseColorLabel.setVisible(false);
        noiseColorBox.setBounds(x + 6, comboY, noiseW - 12, 22);
    }
    x += noiseW + pad;

    // ================================================================
    // ROW 2
    // ================================================================
    x = pad;

    // --- LFO panel ---
    lfoPanel.setBounds(x, contentY2, lfoW, row2H);
    {
        int maxKnobH   = 60;
        int labelH     = 13;
        int dispH      = 97;
        int knobBlockH = labelH + maxKnobH;
        int kw         = (lfoW - 8) / 3;
        int comboH     = 22;

        int knobY  = contentY2 + row2H - knobBlockH - 4;
        int comboY = knobY - comboH - 4;
        int dispY  = comboY - dispH - 4;

        lfoDisplay.setBounds(x + 4, dispY, lfoW - 8, dispH);

        layoutKnobColumn(lfoRateKnob,     lfoRateLabel,
            { x + 4,          knobY, kw, knobBlockH });
        layoutKnobColumn(lfoToPitchKnob,  lfoToPitchLabel,
            { x + 4 + kw,     knobY, kw, knobBlockH });
        layoutKnobColumn(lfoToFilterKnob, lfoToFilterLabel,
            { x + 4 + kw * 2, knobY, kw, knobBlockH });

        lfoWaveformLabel.setVisible(false);
        lfoWaveformBox.setBounds(x + 6, comboY, lfoW - 12, comboH);
    }
    x += lfoW + pad;

    // --- Filter ENV panel ---
    filterEnvPanel.setBounds(x, contentY2, filterEnvW, row2H);
    {
        int maxKnobH   = 60;
        int labelH     = 13;
        int dispH      = 125;
        int knobBlockH = labelH + maxKnobH;
        int kw         = (filterEnvW - 12) / 4;

        int knobY = contentY2 + row2H - knobBlockH - 4;
        int dispY = knobY - dispH - 2;

        filterEnvDisplay.setBounds(x + 6, dispY, filterEnvW - 12, dispH);

        layoutKnobColumn(filterAttackKnob,  filterAttackLabel,
            { x + 6,          knobY, kw, knobBlockH });
        layoutKnobColumn(filterDecayKnob,   filterDecayLabel,
            { x + 6 + kw,     knobY, kw, knobBlockH });
        layoutKnobColumn(filterSustainKnob, filterSustainLabel,
            { x + 6 + kw * 2, knobY, kw, knobBlockH });
        layoutKnobColumn(filterReleaseKnob, filterReleaseLabel,
            { x + 6 + kw * 3, knobY, kw, knobBlockH });
    }
    x += filterEnvW + pad;

    // --- FX panel ---
    fxPanel.setBounds(x, contentY2, fxW, row2H);
    {
        int tabW       = 28;
        int maxKnobH   = 50;
        int labelH     = 13;
        int knobBlockH = labelH + maxKnobH;
        int syncBtnH   = 18;
        int dispH      = 100;
        int kw         = (fxW - tabW - 16) / 4;
        int contentX   = x + tabW + 6;
        int contentW   = fxW - tabW - 12;

        int tabAreaTop    = contentY2 + 22;
        int tabAreaBottom = contentY2 + row2H - 2;
        int tabAreaH      = tabAreaBottom - tabAreaTop;
        int tabH          = tabAreaH / 3;

        fxDelayTabButton .setBounds(x + 2, tabAreaTop,
                                    tabW,  tabH);
        fxReverbTabButton.setBounds(x + 2, tabAreaTop + tabH,
                                    tabW,  tabH);
        fxModTabButton   .setBounds(x + 2, tabAreaTop + tabH * 2,
                                    tabW,  tabAreaBottom - (tabAreaTop + tabH * 2));

        int panelBottom = contentY2 + row2H - 4;

        // Always calculate mod coords for paint()
        int modTop    = tabAreaTop;
        int modBottom = panelBottom;
        int modH      = modBottom - modTop;
        int modW      = contentW;

        modSectionX = contentX;
        modSectionY = modTop;
        modSectionW = modW;
        modSectionH = modH;

        // --- Delay ---
        int delayKnobY  = panelBottom - knobBlockH;
        int delaySyncY  = tabAreaTop + 4;
        int delayDispY  = delayKnobY - labelH - dispH - 2;

        delayDisplay    .setBounds(contentX,   delayDispY, contentW, dispH);
        delaySyncButton .setBounds(contentX,   delaySyncY, contentW, syncBtnH);

        delayTimeKnob    .setBounds(contentX,          delayKnobY, kw, knobBlockH);
        delayTimeLabel   .setBounds(contentX,          delayKnobY - labelH, kw, labelH);
        delayFeedbackKnob.setBounds(contentX + kw,     delayKnobY, kw, knobBlockH);
        delayFeedbackLabel.setBounds(contentX + kw,    delayKnobY - labelH, kw, labelH);
        delayDampingKnob .setBounds(contentX + kw*2,   delayKnobY, kw, knobBlockH);
        delayDampingLabel.setBounds(contentX + kw*2,   delayKnobY - labelH, kw, labelH);
        delayMixKnob     .setBounds(contentX + kw*3,   delayKnobY, kw, knobBlockH);
        delayMixLabel    .setBounds(contentX + kw*3,   delayKnobY - labelH, kw, labelH);

        // --- Reverb ---
        int reverbKnobY = panelBottom - knobBlockH;
        int reverbDispY = reverbKnobY - labelH - dispH - 2;

        reverbDisplay   .setBounds(contentX,   reverbDispY, contentW, dispH);

        reverbSizeKnob   .setBounds(contentX,        reverbKnobY, kw, knobBlockH);
        reverbSizeLabel  .setBounds(contentX,        reverbKnobY - labelH, kw, labelH);
        reverbDecayKnob  .setBounds(contentX + kw,   reverbKnobY, kw, knobBlockH);
        reverbDecayLabel .setBounds(contentX + kw,   reverbKnobY - labelH, kw, labelH);
        reverbDampingKnob.setBounds(contentX + kw*2, reverbKnobY, kw, knobBlockH);
        reverbDampingLabel.setBounds(contentX + kw*2,reverbKnobY - labelH, kw, labelH);
        reverbMixKnob    .setBounds(contentX + kw*3, reverbKnobY, kw, knobBlockH);
        reverbMixLabel   .setBounds(contentX + kw*3, reverbKnobY - labelH, kw, labelH);

        // --- MOD ---
        int halfModW  = modW / 2;
        int halfModH  = modH / 2;

        // Top left — Chorus
        int chorusButtonY = modTop + 22;
        chorusIButton .setBounds(contentX + 4,              chorusButtonY,
                                 halfModW - 8, 24);
        chorusIIButton.setBounds(contentX + 4,              chorusButtonY + 28,
                                 halfModW - 8, 24);

        // Top right — Unison
        int unisonAreaX = contentX + halfModW;
        int unisonAreaY = modTop;
        unisonOnButton.setBounds(unisonAreaX + halfModW * 0.65,
                                 unisonAreaY + 4,
                                 halfModW / 2 - 4, 20);
        int unisonKnobW = juce::jmin(halfModW - 16, 50);
        int unisonKnobX = unisonAreaX + (halfModW - unisonKnobW) / 2;
        int unisonKnobY = unisonAreaY + halfModH - 13 - unisonKnobW - 4;
        layoutKnobColumn(unisonDetuneKnob, unisonDetuneLabel,
            { unisonKnobX, unisonKnobY, unisonKnobW, unisonKnobW + 13 });

        // Bottom left — Bit Crusher
        int crushAreaX = contentX;
        int crushAreaY = modTop + halfModH;
        bitCrusherOnButton.setBounds(crushAreaX + halfModW * 0.65,
                                     crushAreaY + 4,
                                     halfModW / 2 - 4, 20);
        int crushKnobW  = juce::jmin((halfModW - 16) / 2, 45);
        int crushKnobY  = crushAreaY + halfModH - 13 - crushKnobW - 4;
        int crushSpaceX = (halfModW - crushKnobW * 2 - 8) / 3;
        layoutKnobColumn(bitDepthKnob,     bitDepthLabel,
            { crushAreaX + crushSpaceX + 4,
              crushKnobY, crushKnobW, crushKnobW + 13 });
        layoutKnobColumn(bitCrushRateKnob, bitCrushRateLabel,
            { crushAreaX + crushSpaceX * 2 + crushKnobW + 4,
              crushKnobY, crushKnobW, crushKnobW + 13 });

        // Bottom right — Portamento
        int portaAreaX = contentX + halfModW;
        int portaAreaY = modTop + halfModH;
        int portaKnobW  = juce::jmin(halfModW - 16, 50);
        int portaKnobH  = portaKnobW + 13;
        int knobSpacing = (halfModW - portaKnobW * 2 - 8) / 3;
        int portaKnobY  = portaAreaY + halfModH - portaKnobH - 4;
        int portaKnob1X = portaAreaX + knobSpacing + 4;
        int portaKnob2X = portaAreaX + knobSpacing * 2 + portaKnobW + 4;

        layoutKnobColumn(portaTimeKnob,      portaTimeLabel,
            { portaKnob1X, portaKnobY, portaKnobW, portaKnobH });
        layoutKnobColumn(pitchBendRangeKnob, pitchBendRangeLabel,
            { portaKnob2X, portaKnobY, portaKnobW, portaKnobH });

        portaOnButton.setBounds(portaAreaX + halfModW * 0.65,
                                portaAreaY + 4,
                                halfModW / 2 - 4, 20);
    }
    x += fxW + pad;

    // ================================================================
    // PERFORMANCE PANEL + KEYBOARD
    // ================================================================
    // ---- Title bar master tune knob ----
    

    // ---- Keyboard full width ----
    // C2 (36) to C7 (96) inclusive — 5 octaves × 7 + 1 = 36 white keys, fixed by setAvailableRange
    constexpr int totalWhiteKeys = 36;
    float keyWidth = (float)getWidth() / (float)totalWhiteKeys;
    keyboard.setKeyWidth(keyWidth);
    keyboard.setBounds(0, getHeight() - keyboardH, getWidth(), keyboardH);

    savePresetOverlay.setBounds(getLocalBounds());
    updateFxTabVisibility();
}