#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "Chorus.h"
#include "LFO.h"
#include "Reverb.h"
#include "Delay.h"
#include "NoiseGenerator.h"
#include "PresetManager.h"

class Kech27AudioProcessor : public juce::AudioProcessor
{
public:
    Kech27AudioProcessor();
    ~Kech27AudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override              { return true; }
    const juce::String getName() const override  { return "Kech-27"; }
    bool acceptsMidi() const override            { return true; }
    bool producesMidi() const override           { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override                { return 1; }
    int getCurrentProgram() override             { return 0; }
    void setCurrentProgram(int) override         {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState            keyboardState;
    PresetManager                      presetManager;

private:
    struct Voice
    {
        bool  isActive  = false;
        int   midiNote  = 0;
        float velocity  = 1.0f;
        float phase     = 0.0f;
        float subPhase  = 0.0f;
        float subPhaseInc = 0.0f;

        // Portamento
        float currentFreq = 0.0f;
        float targetFreq  = 0.0f;

        // Amp envelope
        float ampEnvLevel = 0.0f;
        enum class EnvStage { Off, Attack, Decay, Sustain, Release };
        EnvStage ampEnvStage = EnvStage::Off;

        // Filter envelope
        float filterEnvLevel = 0.0f;
        EnvStage filterEnvStage = EnvStage::Off;

        // Ladder filter state
        float f0 = 0.0f, f1 = 0.0f, f2 = 0.0f, f3 = 0.0f;
        float smoothedCutoff = 1000.0f;

        // Voice stealing
        uint32_t noteOnTime     = 0;
        bool     isReleasing    = false;
        float    stealRamp      = 1.0f;
        bool     isBeingStolen  = false;
        int      stolenMidiNote = 0;
        float    stolenVelocity = 0.0f;
    };

    static constexpr int MAX_VOICES = 6;
    Voice    voices[MAX_VOICES];
    double   currentSampleRate = 44100.0;
    uint32_t voiceTimestamp    = 0;

    // Modulation
    float  currentPitchBend = 0.0f;
    double currentBpm       = 120.0;

    // Unison
    bool unisonActive   = false;
    int  unisonMidiNote = -1;

    // Filter slew coefficient — precomputed in prepareToPlay
    float filterSlewCoeff = 0.0f;

    // Bit crusher state
    float bitCrushHeldL       = 0.0f;
    float bitCrushHeldR       = 0.0f;
    float bitCrushHoldCounter = 0.0f;

    // Parameter smoothing
    juce::SmoothedValue<float> smoothedCutoff;
    juce::SmoothedValue<float> smoothedResonance;
    juce::SmoothedValue<float> smoothedVolume;
    juce::SmoothedValue<float> smoothedFilterAmt;
    juce::SmoothedValue<float> smoothedLfoToPitch;
    juce::SmoothedValue<float> smoothedLfoToFilter;
    juce::SmoothedValue<float> smoothedSubLevel;

    // Effects
    JunoChorus     chorus;
    LFO            lfo;
    JunoReverb     reverb;
    JunoDelay      delay;
    NoiseGenerator noiseGen;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameters();

    Voice* findVoiceToSteal();
    float  renderVoice     (Voice& v, float pitchLfoValue, float pitchBendSemitones,
                             float portaTime, bool portaOn);
    float processAmpEnv   (Voice& v, float a, float d, float s, float r);
    float processFilterEnv(Voice& v, float a, float d, float s, float r);
    float  applyFilter     (Voice& v, float input, float cutoff, float resonance);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Kech27AudioProcessor)
};