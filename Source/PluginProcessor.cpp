#include "PluginProcessor.h"
#include "PluginEditor.h"

// ---------------------------------------------------------------
//  Parameter layout — defines all knobs/sliders
// ---------------------------------------------------------------
juce::AudioProcessorValueTreeState::ParameterLayout
Kech27AudioProcessor::createParameters()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // ---- Attribute helpers ----
    auto msAttr = juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction([](float v, int)
            { return juce::String(v, 0) + " ms"; })
        .withValueFromStringFunction([](const juce::String& s)
            { return s.getFloatValue(); });

    auto pctAttr = juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction([](float v, int)
            { return juce::String(v * 100.f, 0) + " %"; })
        .withValueFromStringFunction([](const juce::String& s)
            { return s.getFloatValue() / 100.f; });

    auto hzAttr = juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction([](float v, int)
            {
                if (v >= 1000.f)
                    return juce::String(v / 1000.f, 1) + " kHz";
                return juce::String(v, 0) + " Hz";
            })
        .withValueFromStringFunction([](const juce::String& s)
            {
                float v = s.getFloatValue();
                if (s.containsIgnoreCase("k")) v *= 1000.f;
                return v;
            });

    auto lfoHzAttr = juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction([](float v, int)
            { return juce::String(v, 2) + " Hz"; })
        .withValueFromStringFunction([](const juce::String& s)
            { return s.getFloatValue(); });

    auto bitAttr = juce::AudioParameterFloatAttributes()
        .withStringFromValueFunction([](float v, int)
            { return juce::String((int)v) + " bit"; })
        .withValueFromStringFunction([](const juce::String& s)
            { return s.getFloatValue(); });

    // ---- Amp ADSR ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("ampAttack", 1), "Amp Attack",
        juce::NormalisableRange<float>(1.f, 5000.f, 0.f, 0.3f), 5.f, msAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("ampDecay", 1), "Amp Decay",
        juce::NormalisableRange<float>(1.f, 5000.f, 0.f, 0.3f), 800.f, msAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("ampSustain", 1), "Amp Sustain",
        juce::NormalisableRange<float>(0.f, 1.f), 1.0f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("ampRelease", 1), "Amp Release",
        juce::NormalisableRange<float>(1.f, 5000.f, 0.f, 0.3f), 50.f, msAttr));

    // ---- Filter ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("cutoff", 1), "Cutoff",
        juce::NormalisableRange<float>(20.f, 20000.f, 0.f, 0.3f), 4000.f, hzAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("resonance", 1), "Resonance",
        juce::NormalisableRange<float>(0.f, 1.f), 0.1f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("filterEnvAmt", 1), "Filter Env Amt",
        juce::NormalisableRange<float>(0.f, 1.f), 0.8f, pctAttr));

    // ---- Filter ADSR ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("filterAttack", 1), "Filter Attack",
        juce::NormalisableRange<float>(1.f, 5000.f, 0.f, 0.3f), 5.f, msAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("filterDecay", 1), "Filter Decay",
        juce::NormalisableRange<float>(1.f, 5000.f, 0.f, 0.3f), 600.f, msAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("filterSustain", 1), "Filter Sustain",
        juce::NormalisableRange<float>(0.f, 1.f), 0.0f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("filterRelease", 1), "Filter Release",
        juce::NormalisableRange<float>(1.f, 5000.f, 0.f, 0.3f), 50.f, msAttr));

    // ---- Chorus ----
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("chorusMode", 1), "Chorus",
        juce::StringArray { "Off", "Chorus I", "Chorus II", "Both" }, 1));

    // ---- Sub oscillator ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("subLevel", 1), "Sub Level",
        juce::NormalisableRange<float>(0.f, 1.f), 0.0f, pctAttr));

    // ---- LFO ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("lfoRate", 1), "LFO Rate",
        juce::NormalisableRange<float>(0.1f, 20.f), 0.5f, lfoHzAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("lfoToPitch", 1), "LFO -> Pitch",
        juce::NormalisableRange<float>(0.f, 1.f), 0.0f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("lfoToFilter", 1), "LFO -> Filter",
        juce::NormalisableRange<float>(0.f, 1.f), 0.0f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("lfoWaveform", 1), "LFO Waveform",
        juce::StringArray { "Triangle", "Sine", "Square" }, 0));

    // ---- Portamento ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("portaTime", 1), "Portamento Time",
        juce::NormalisableRange<float>(0.f, 2000.f, 0.f, 0.3f), 0.f, msAttr));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("portaOn", 1), "Portamento On", false));

    // ---- Pitch bend range ----
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID("pitchBendRange", 1), "Pitch Bend Range", 1, 24, 2));

    // ---- Volume ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("volume", 1), "Volume",
        juce::NormalisableRange<float>(0.f, 1.f), 0.7f, pctAttr));

    // ---- Reverb ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverbSize", 1), "Reverb Size",
        juce::NormalisableRange<float>(0.f, 1.f), 0.5f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverbDecay", 1), "Reverb Decay",
        juce::NormalisableRange<float>(0.f, 1.f), 0.5f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverbDamping", 1), "Reverb Damping",
        juce::NormalisableRange<float>(0.f, 1.f), 0.5f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverbMix", 1), "Reverb Mix",
        juce::NormalisableRange<float>(0.f, 1.f), 0.f, pctAttr));

    // ---- Delay ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("delayTime", 1), "Delay Time",
        juce::NormalisableRange<float>(10.f, 2000.f, 0.f, 0.3f), 375.f, msAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("delayFeedback", 1), "Delay Feedback",
        juce::NormalisableRange<float>(0.f, 0.95f), 0.4f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("delayDamping", 1), "Delay Damping",
        juce::NormalisableRange<float>(0.f, 1.f), 0.3f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("delayMix", 1), "Delay Mix",
        juce::NormalisableRange<float>(0.f, 1.f), 0.f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("delaySync", 1), "Delay Sync", false));

    // ---- Noise ----
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("noiseLevel", 1), "Noise Level",
        juce::NormalisableRange<float>(0.f, 0.5f), 0.f, pctAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("noiseTone", 1), "Noise Tone",
        juce::NormalisableRange<float>(20.f, 2000.f, 0.f, 0.3f), 500.f, hzAttr));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("noiseColor", 1), "Noise Color",
        juce::StringArray { "White", "Pink", "Brown" }, 0));

    // ---- Unison ----
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("unisonOn", 1), "Unison", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("unisonDetune", 1), "Unison Detune",
        juce::NormalisableRange<float>(0.f, 1.f), 0.3f, pctAttr));

    // ---- Bit Crusher ----
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("bitCrusherOn", 1), "Bit Crusher", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("bitDepth", 1), "Bit Depth",
        juce::NormalisableRange<float>(1.f, 16.f, 1.f), 16.f, bitAttr));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("bitCrushRate", 1), "Sample Rate Red.",
        juce::NormalisableRange<float>(0.f, 1.f), 0.f, pctAttr));

    return { params.begin(), params.end() };
}
// ---------------------------------------------------------------
//  Constructor
// ---------------------------------------------------------------
Kech27AudioProcessor::Kech27AudioProcessor()
    : AudioProcessor(BusesProperties()
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameters()),
      presetManager(*this)
{}

Kech27AudioProcessor::~Kech27AudioProcessor() {}

void Kech27AudioProcessor::prepareToPlay(double sampleRate, int /*samplesPerBlock*/)
{
    currentSampleRate  = sampleRate;
    filterSlewCoeff    = std::exp(-1.0f / (0.003f * (float)sampleRate));
    for (auto& v : voices) v = Voice{};
    voiceTimestamp        = 0;
    currentPitchBend      = 0.0f;
    bitCrushHeldL         = 0.0f;
    bitCrushHeldR         = 0.0f;
    bitCrushHoldCounter   = 0.0f;

    chorus  .prepare(sampleRate);
    lfo     .prepare(sampleRate);
    reverb  .prepare(sampleRate);
    delay   .prepare(sampleRate);
    noiseGen.prepare((float)sampleRate);

    // Initialise smoothers — 20ms smoothing time
    const double smoothTime = 0.02;
    smoothedCutoff     .reset(sampleRate, smoothTime);
    smoothedResonance  .reset(sampleRate, smoothTime);
    smoothedVolume     .reset(sampleRate, smoothTime);
    smoothedFilterAmt  .reset(sampleRate, smoothTime);
    smoothedLfoToPitch .reset(sampleRate, smoothTime);
    smoothedLfoToFilter.reset(sampleRate, smoothTime);
    smoothedSubLevel   .reset(sampleRate, smoothTime);

    // Set initial values from parameters
    smoothedCutoff     .setCurrentAndTargetValue(
        apvts.getRawParameterValue("cutoff")      ->load());
    smoothedResonance  .setCurrentAndTargetValue(
        apvts.getRawParameterValue("resonance")   ->load());
    smoothedVolume     .setCurrentAndTargetValue(
        apvts.getRawParameterValue("volume")      ->load());
    smoothedFilterAmt  .setCurrentAndTargetValue(
        apvts.getRawParameterValue("filterEnvAmt")->load());
    smoothedLfoToPitch .setCurrentAndTargetValue(
        apvts.getRawParameterValue("lfoToPitch")  ->load());
    smoothedLfoToFilter.setCurrentAndTargetValue(
        apvts.getRawParameterValue("lfoToFilter") ->load());
    smoothedSubLevel   .setCurrentAndTargetValue(
        apvts.getRawParameterValue("subLevel")    ->load());
}
void Kech27AudioProcessor::releaseResources() {}

// ---------------------------------------------------------------
//  PolyBLEP anti-aliasing correction
//  t    = current phase 0..1
//  dt   = phase increment per sample
//  Returns a correction value to subtract from the naive waveform
// ---------------------------------------------------------------
static float polyBLEP(float t, float dt)
{
    if (t < dt)
    {
        t /= dt;
        return t + t - t * t - 1.0f;
    }
    else if (t > 1.0f - dt)
    {
        t = (t - 1.0f) / dt;
        return t * t + t + t + 1.0f;
    }
    return 0.0f;
}

// ---------------------------------------------------------------
//  Sub-oscillator — band-limited square one octave below the main osc
// ---------------------------------------------------------------
static float computeSubSample(float subPhase, float subPhaseInc)
{
    float sub  = (subPhase < 0.5f) ? 1.0f : -1.0f;
    sub += polyBLEP(subPhase, subPhaseInc);
    sub -= polyBLEP(std::fmod(subPhase + 0.5f, 1.0f), subPhaseInc);
    return sub;
}

// ---------------------------------------------------------------
//  Main audio callback
// ---------------------------------------------------------------
void Kech27AudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                         juce::MidiBuffer& midiMessages)
{
    keyboardState.processNextMidiBuffer(midiMessages, 0,
                                        buffer.getNumSamples(), true);
    buffer.clear();

    // Get host BPM if available
    if (auto* ph = getPlayHead())
        if (auto position = ph->getPosition())
            if (auto bpm = position->getBpm())
                currentBpm = *bpm;

    // Read non-smoothed parameters once per buffer
    float lfoRate    = apvts.getRawParameterValue("lfoRate")       ->load();
    float noiseLevel = apvts.getRawParameterValue("noiseLevel")    ->load();
    float noiseTone  = apvts.getRawParameterValue("noiseTone")     ->load();
    float reverbSize = apvts.getRawParameterValue("reverbSize")    ->load();
    float reverbDecay= apvts.getRawParameterValue("reverbDecay")   ->load();
    float reverbDamp = apvts.getRawParameterValue("reverbDamping") ->load();
    float reverbMix  = apvts.getRawParameterValue("reverbMix")     ->load();
    float delayTime  = apvts.getRawParameterValue("delayTime")     ->load();
    float delayFback = apvts.getRawParameterValue("delayFeedback") ->load();
    float delayDamp  = apvts.getRawParameterValue("delayDamping")  ->load();
    float delayMix   = apvts.getRawParameterValue("delayMix")      ->load();
    float pbRange    = apvts.getRawParameterValue("pitchBendRange")->load();
    float unisonDet  = apvts.getRawParameterValue("unisonDetune")  ->load();
    float bitDepth   = apvts.getRawParameterValue("bitDepth")      ->load();
    float crushRate  = apvts.getRawParameterValue("bitCrushRate")  ->load();
    int   lfoWaveform= (int)apvts.getRawParameterValue("lfoWaveform") ->load();
    int   chorusMode = (int)apvts.getRawParameterValue("chorusMode")  ->load();
    int   noiseColor = (int)apvts.getRawParameterValue("noiseColor")  ->load();
    bool  delaySync  = apvts.getRawParameterValue("delaySync")     ->load() > 0.5f;
    bool  unisonOn   = apvts.getRawParameterValue("unisonOn")      ->load() > 0.5f;
    bool  bitCrushOn = apvts.getRawParameterValue("bitCrusherOn")  ->load() > 0.5f;

    float ampA = apvts.getRawParameterValue("ampAttack") ->load();
    float ampD = apvts.getRawParameterValue("ampDecay")  ->load();
    float ampS = apvts.getRawParameterValue("ampSustain")->load();
    float ampR = apvts.getRawParameterValue("ampRelease")->load();

    float filA = apvts.getRawParameterValue("filterAttack") ->load();
    float filD = apvts.getRawParameterValue("filterDecay")  ->load();
    float filS = apvts.getRawParameterValue("filterSustain")->load();
    float filR = apvts.getRawParameterValue("filterRelease")->load();

    float cutoff    = apvts.getRawParameterValue("cutoff")      ->load();
    float portaTime = apvts.getRawParameterValue("portaTime")   ->load();
    bool  portaOn   = apvts.getRawParameterValue("portaOn")     ->load() > 0.5f;

    // Set smoother targets
    smoothedCutoff     .setTargetValue(cutoff);
    smoothedResonance  .setTargetValue(apvts.getRawParameterValue("resonance")   ->load());
    smoothedVolume     .setTargetValue(apvts.getRawParameterValue("volume")      ->load());
    smoothedFilterAmt  .setTargetValue(apvts.getRawParameterValue("filterEnvAmt")->load());
    smoothedLfoToPitch .setTargetValue(apvts.getRawParameterValue("lfoToPitch")  ->load());
    smoothedLfoToFilter.setTargetValue(apvts.getRawParameterValue("lfoToFilter") ->load());
    smoothedSubLevel   .setTargetValue(apvts.getRawParameterValue("subLevel")    ->load());

    lfo.waveform = static_cast<LFO::Waveform>(lfoWaveform);

    // MIDI handling
    for (const auto metadata : midiMessages)
    {
        auto msg = metadata.getMessage();

        if (msg.isNoteOn())
        {
            float newFreq = 440.0f * std::pow(2.0f,
                            (msg.getNoteNumber() - 69) / 12.0f);

            if (unisonOn)
            {
                unisonMidiNote = msg.getNoteNumber();
                float detuneSpread = unisonDet * 0.5f;
                for (int vi = 0; vi < MAX_VOICES; ++vi)
                {
                    Voice& v     = voices[vi];
                    float detune = (MAX_VOICES > 1)
                        ? (vi / (float)(MAX_VOICES - 1) - 0.5f) * detuneSpread
                        : 0.0f;
                    float detuneFreq = newFreq * std::pow(2.0f, detune / 12.0f);
                    float startFreq  = (portaOn && v.isActive
                                        && v.currentFreq > 0.0f)
                                     ? v.currentFreq : detuneFreq;

                    v = Voice{};
                    v.isActive       = true;
                    v.midiNote       = msg.getNoteNumber();
                    v.velocity       = msg.getVelocity() / 127.0f;
                    v.targetFreq     = detuneFreq;
                    v.currentFreq    = startFreq;
                    v.noteOnTime     = voiceTimestamp++;
                    v.ampEnvStage    = Voice::EnvStage::Attack;
                    v.filterEnvStage = Voice::EnvStage::Attack;
                    v.smoothedCutoff = cutoff;
                }
            }
            else
            {
                Voice* target = nullptr;
                for (auto& v : voices)
                    if (!v.isActive) { target = &v; break; }
                if (target == nullptr)
                    target = findVoiceToSteal();

                float startFreq = (portaOn && target->isActive
                                   && target->currentFreq > 0.0f)
                                ? target->currentFreq : newFreq;

                if (target->isActive && target->ampEnvLevel > 0.05f)
                {
                    target->isBeingStolen  = true;
                    target->stolenMidiNote = msg.getNoteNumber();
                    target->stolenVelocity = msg.getVelocity() / 127.0f;
                }
                else
                {
                    *target = Voice{};
                    target->isActive       = true;
                    target->midiNote       = msg.getNoteNumber();
                    target->velocity       = msg.getVelocity() / 127.0f;
                    target->targetFreq     = newFreq;
                    target->currentFreq    = startFreq;
                    target->noteOnTime     = voiceTimestamp++;
                    target->ampEnvStage    = Voice::EnvStage::Attack;
                    target->filterEnvStage = Voice::EnvStage::Attack;
                    target->smoothedCutoff = cutoff;
                }
            }
        }

        if (msg.isNoteOff())
        {
            if (unisonOn)
            {
                if (msg.getNoteNumber() == unisonMidiNote)
                    for (auto& v : voices)
                        if (v.isActive)
                        {
                            v.ampEnvStage    = Voice::EnvStage::Release;
                            v.filterEnvStage = Voice::EnvStage::Release;
                            v.isReleasing    = true;
                        }
            }
            else
            {
                for (auto& v : voices)
                    if (v.isActive
                        && v.midiNote == msg.getNoteNumber()
                        && !v.isBeingStolen)
                    {
                        v.ampEnvStage    = Voice::EnvStage::Release;
                        v.filterEnvStage = Voice::EnvStage::Release;
                        v.isReleasing    = true;
                    }
            }
        }

        if (msg.isPitchWheel())
            currentPitchBend = (msg.getPitchWheelValue() - 8192) / 8192.0f;
    }

    auto* left  = buffer.getWritePointer(0);
    auto* right = buffer.getWritePointer(1);

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        // Advance smoothers one sample at a time
        float sCutoff      = smoothedCutoff     .getNextValue();
        float sResonance   = smoothedResonance  .getNextValue();
        float sVolume      = smoothedVolume     .getNextValue();
        float sFilterAmt   = smoothedFilterAmt  .getNextValue();
        float sLfoToPitch  = smoothedLfoToPitch .getNextValue();
        float sLfoToFilter = smoothedLfoToFilter.getNextValue();
        float sSubLevel    = smoothedSubLevel   .getNextValue();

        float lfoValue = lfo.tick(lfoRate);
        float out      = 0.0f;

        for (auto& v : voices)
        {
            if (!v.isActive) continue;

            if (v.isBeingStolen)
            {
                float rampRate = 1.0f / (0.001f * (float)currentSampleRate);
                v.stealRamp -= rampRate;

                if (v.stealRamp <= 0.0f)
                {
                    int   newNote     = v.stolenMidiNote;
                    float newVelocity = v.stolenVelocity;
                    float newFreq     = 440.0f * std::pow(2.0f,
                                        (newNote - 69) / 12.0f);
                    float savedFreq   = v.currentFreq;

                    v = Voice{};
                    v.isActive       = true;
                    v.midiNote       = newNote;
                    v.velocity       = newVelocity;
                    v.targetFreq     = newFreq;
                    v.currentFreq    = savedFreq;
                    v.noteOnTime     = voiceTimestamp++;
                    v.ampEnvStage    = Voice::EnvStage::Attack;
                    v.filterEnvStage = Voice::EnvStage::Attack;
                    v.stealRamp      = 1.0f;
                    v.isBeingStolen  = false;
                    v.smoothedCutoff = sCutoff;
                }

                // Fading stolen voice
                float sample = renderVoice(v, lfoValue * sLfoToPitch,
                                           currentPitchBend * pbRange,
                                           portaTime, portaOn);
                sample += computeSubSample(v.subPhase, v.subPhaseInc) * sSubLevel * 0.7f;
                sample  = applyFilter(v, sample, sCutoff, sResonance);
                sample *= v.ampEnvLevel * v.velocity * v.stealRamp;
                out    += sample;
            }
            else
            {
                // Normal DSP path
                float sample = renderVoice(v, lfoValue * sLfoToPitch,
                                           currentPitchBend * pbRange,
                                           portaTime, portaOn);
                sample += computeSubSample(v.subPhase, v.subPhaseInc) * sSubLevel * 0.7f;

                float filterEnv = processFilterEnv(v, filA, filD, filS, filR);
                float lfoFilterMod    = lfoValue * sLfoToFilter * 8000.0f;
                float modulatedCutoff = sCutoff
                                      + (filterEnv * sFilterAmt * 18000.0f)
                                      + lfoFilterMod;
                modulatedCutoff = juce::jlimit(20.0f, 20000.0f, modulatedCutoff);

                sample  = applyFilter(v, sample, modulatedCutoff, sResonance);
                sample *= processAmpEnv(v, ampA, ampD, ampS, ampR) * v.velocity * v.stealRamp;
                out    += sample;
            }
        }

        out    *= 0.2f * sVolume;
        left[i] = right[i] = out;
    }

    // Noise — follows voice envelope
    float voiceEnvSum = 0.0f;
    int   activeCount = 0;
    for (const auto& v : voices)
        if (v.isActive) { voiceEnvSum += v.ampEnvLevel; ++activeCount; }

    float noiseEnvScale = (activeCount > 0)
                        ? (voiceEnvSum / (float)activeCount) : 0.0f;

    noiseGen.process(buffer.getWritePointer(0),
                     buffer.getWritePointer(1),
                     buffer.getNumSamples(),
                     noiseLevel * noiseEnvScale, noiseColor, noiseTone);

    // Bit crusher
    if (bitCrushOn)
    {
        float holdSamples = 1.0f + crushRate * 20.0f;
        float levels      = std::pow(2.0f, bitDepth) - 1.0f;

        auto* crushL = buffer.getWritePointer(0);
        auto* crushR = buffer.getWritePointer(1);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            bitCrushHoldCounter += 1.0f;
            if (bitCrushHoldCounter >= holdSamples)
            {
                bitCrushHoldCounter = 0.0f;
                bitCrushHeldL = std::round(crushL[i] * levels) / levels;
                bitCrushHeldR = std::round(crushR[i] * levels) / levels;
            }
            crushL[i] = bitCrushHeldL;
            crushR[i] = bitCrushHeldR;
        }
    }
    else
    {
        bitCrushHeldL       = 0.0f;
        bitCrushHeldR       = 0.0f;
        bitCrushHoldCounter = 0.0f;
    }

    // Effects chain
    chorus.process(buffer.getWritePointer(0),
                   buffer.getWritePointer(1),
                   buffer.getNumSamples(),
                   chorusMode);

    delay.process(buffer.getWritePointer(0),
                  buffer.getWritePointer(1),
                  buffer.getNumSamples(),
                  delayTime, delayFback, delayMix,
                  delayDamp, (float)currentBpm, delaySync);

    reverb.process(buffer.getWritePointer(0),
                   buffer.getWritePointer(1),
                   buffer.getNumSamples(),
                   reverbSize, reverbDecay, reverbDamp, reverbMix);
}

// ---------------------------------------------------------------
//  Voice stealing — returns the best voice to reuse
//
//  Priority order (most expendable first):
//  1. Any voice already in release stage
//  2. The oldest active voice (lowest noteOnTime)
// ---------------------------------------------------------------
Kech27AudioProcessor::Voice* Kech27AudioProcessor::findVoiceToSteal()
{
    // First preference — steal a releasing voice
    // These are already fading out so stealing them is least noticeable
    Voice* oldest         = nullptr;
    Voice* oldestReleasing = nullptr;

    for (auto& v : voices)
    {
        if (!v.isActive) continue;

        if (v.isReleasing)
        {
            if (oldestReleasing == nullptr ||
                v.noteOnTime < oldestReleasing->noteOnTime)
                oldestReleasing = &v;
        }
        else
        {
            if (oldest == nullptr ||
                v.noteOnTime < oldest->noteOnTime)
                oldest = &v;
        }
    }

    // Prefer a releasing voice, fall back to oldest active
    return (oldestReleasing != nullptr) ? oldestReleasing : oldest;
}

// ---------------------------------------------------------------
//  Oscillator — sawtooth wave
// ---------------------------------------------------------------

float Kech27AudioProcessor::renderVoice(Voice& v, float pitchLfoValue,
                                         float pitchBendSemitones,
                                         float portaTime, bool portaOn)
{
    // Portamento
    if (portaOn && portaTime > 0.0f)
    {
        float slewSamples = (portaTime / 1000.0f) * (float)currentSampleRate;
        float coeff       = std::exp(-1.0f / slewSamples);
        v.currentFreq     = v.targetFreq + (v.currentFreq - v.targetFreq) * coeff;
    }
    else
    {
        v.currentFreq = v.targetFreq;
    }

    // Pitch modulation
    float totalPitchMod = pitchLfoValue + pitchBendSemitones;
    float pitchMod      = std::pow(2.0f, totalPitchMod / 12.0f);
    float freq          = v.currentFreq * pitchMod;

    // Main oscillator — sawtooth with polyBLEP
    float phaseInc = freq / (float)currentSampleRate;
    v.phase += phaseInc;
    if (v.phase >= 1.0f) v.phase -= 1.0f;

    float saw = (v.phase * 2.0f) - 1.0f;
    saw -= polyBLEP(v.phase, phaseInc);

    // Sub oscillator phase — square wave one octave down
    float subPhaseInc = (freq * 0.5f) / (float)currentSampleRate;
    v.subPhase       += subPhaseInc;
    if (v.subPhase >= 1.0f) v.subPhase -= 1.0f;
    v.subPhaseInc     = subPhaseInc;

    return saw;
}

// ---------------------------------------------------------------
//  Amp ADSR
// ---------------------------------------------------------------
float Kech27AudioProcessor::processAmpEnv(Voice& v,
                                            float a, float d,
                                            float s, float r)
{
    float sr = (float)currentSampleRate;
    float attackRate  = 1.0f / juce::jmax(1.0f, a * sr / 1000.0f);
    float decayRate   = 1.0f / juce::jmax(1.0f, d * sr / 1000.0f);
    float releaseRate = 1.0f / juce::jmax(1.0f, r * sr / 1000.0f);

    switch (v.ampEnvStage)
    {
        case Voice::EnvStage::Attack:
            v.ampEnvLevel += attackRate;
            if (v.ampEnvLevel >= 1.0f)
            { v.ampEnvLevel = 1.0f; v.ampEnvStage = Voice::EnvStage::Decay; }
            break;
        case Voice::EnvStage::Decay:
            v.ampEnvLevel -= decayRate;
            if (v.ampEnvLevel <= s)
            { v.ampEnvLevel = s; v.ampEnvStage = Voice::EnvStage::Sustain; }
            break;
        case Voice::EnvStage::Sustain:
            v.ampEnvLevel = s;
            break;
        case Voice::EnvStage::Release:
            v.ampEnvLevel -= releaseRate;
            if (v.ampEnvLevel <= 0.0f)
            {
                v.ampEnvLevel  = 0.0f;
                v.isActive     = false;
                v.isReleasing  = false;
                v.ampEnvStage  = Voice::EnvStage::Off;
            }
            break;
        case Voice::EnvStage::Off:
            v.ampEnvLevel = 0.0f;
            break;
    }
    return juce::jlimit(0.0f, 1.0f, v.ampEnvLevel);
}
// ---------------------------------------------------------------
//  Filter ADSR
// ---------------------------------------------------------------
float Kech27AudioProcessor::processFilterEnv(Voice& v,
                                               float a, float d,
                                               float s, float r)
{
    float sr = (float)currentSampleRate;
    float attackRate  = 1.0f / juce::jmax(1.0f, a * sr / 1000.0f);
    float decayRate   = 1.0f / juce::jmax(1.0f, d * sr / 1000.0f);
    float releaseRate = 1.0f / juce::jmax(1.0f, r * sr / 1000.0f);

    switch (v.filterEnvStage)
    {
        case Voice::EnvStage::Attack:
            v.filterEnvLevel += attackRate;
            if (v.filterEnvLevel >= 1.0f)
            { v.filterEnvLevel = 1.0f; v.filterEnvStage = Voice::EnvStage::Decay; }
            break;
        case Voice::EnvStage::Decay:
            v.filterEnvLevel -= decayRate;
            if (v.filterEnvLevel <= s)
            { v.filterEnvLevel = s; v.filterEnvStage = Voice::EnvStage::Sustain; }
            break;
        case Voice::EnvStage::Sustain:
            v.filterEnvLevel = s;
            break;
        case Voice::EnvStage::Release:
            v.filterEnvLevel -= releaseRate;
            if (v.filterEnvLevel <= 0.0f)
            { v.filterEnvLevel = 0.0f; v.filterEnvStage = Voice::EnvStage::Off; }
            break;
        case Voice::EnvStage::Off:
            v.filterEnvLevel = 0.0f;
            break;
    }
    return juce::jlimit(0.0f, 1.0f, v.filterEnvLevel);
}

// ---------------------------------------------------------------
//  4-pole ladder filter (Moog-style, close to Juno's IR3109)
//
//  cutoff    — Hz (20 to 20000)
//  resonance — 0.0 (none) to 1.0 (self-oscillation)
// ---------------------------------------------------------------
float Kech27AudioProcessor::applyFilter(Voice& v, float input,
                                           float cutoff, float resonance)
{
    float nyquist = (float)currentSampleRate * 0.5f;

    // Hard ceiling — keep well clear of Nyquist
    cutoff = juce::jlimit(20.0f, nyquist * 0.75f, cutoff);

    // Smooth cutoff to prevent clicks from rapid modulation
    v.smoothedCutoff = cutoff + (v.smoothedCutoff - cutoff) * filterSlewCoeff;

    // Bilinear frequency warping — keeps coefficients stable near Nyquist
    // This is the key fix: tan() naturally compresses toward 1.0 as f->Nyquist
    float f  = v.smoothedCutoff / (float)currentSampleRate;
    float fc = std::tan(juce::MathConstants<float>::pi * f);

    // Coefficient from warped frequency — stays in safe range by construction
    float p  = fc / (1.0f + fc);

    // Resonance scaled conservatively — never reaches self-oscillation
    float r  = resonance * 3.8f;
    r = juce::jlimit(0.0f, 3.75f, r);

    // Feedback only through tanh — absorbs energy, prevents blowup
    float feedback = std::tanh(r * v.f3 * 0.25f);
    float x = input - feedback;

    // Four one-pole stages
    float oldF0 = v.f0;
    float oldF1 = v.f1;
    float oldF2 = v.f2;

    v.f0 =  x    * p + oldF0 * (1.0f - p);
    v.f1 = oldF0 * p + v.f1  * (1.0f - p);
    v.f2 = oldF1 * p + v.f2  * (1.0f - p);
    v.f3 = oldF2 * p + v.f3  * (1.0f - p);

    // Safety net
    if (!std::isfinite(v.f0) || !std::isfinite(v.f1)
     || !std::isfinite(v.f2) || !std::isfinite(v.f3))
    {
        v.f0 = v.f1 = v.f2 = v.f3 = 0.0f;
        v.smoothedCutoff = cutoff;
        return 0.0f;
    }

    return v.f3;
}

void Kech27AudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    // Serialize the entire APVTS state to binary
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void Kech27AudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    // Deserialize and restore the APVTS state
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

// ---------------------------------------------------------------
//  Boilerplate
// ---------------------------------------------------------------
juce::AudioProcessorEditor* Kech27AudioProcessor::createEditor()
{
    return new Kech27AudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Kech27AudioProcessor();
}