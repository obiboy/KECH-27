cmake_minimum_required(VERSION 3.22)
project(SynthOne VERSION 1.0.0)

# Point this to wherever you extracted JUCE
add_subdirectory(/home/obiboy/opt/JUCE JUCE)

juce_add_plugin(SynthOne
    VERSION                     1.0.0
    COMPANY_NAME                "MyStudio"
    PLUGIN_MANUFACTURER_CODE    Manu
    PLUGIN_CODE                 KH27
    FORMATS                     VST3 Standalone
    PRODUCT_NAME                "KECH-27"
    IS_SYNTH                    TRUE
    NEEDS_MIDI_INPUT            TRUE
    NEEDS_MIDI_OUTPUT           FALSE
    IS_MIDI_EFFECT              FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
)

target_sources(SynthOne PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_definitions(SynthOne PUBLIC
    JUCE_WEB_BROWSER=0          # disables webkit — not needed for a synth
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(SynthOne PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_audio_devices
    juce::juce_audio_formats
    juce::juce_gui_basics
PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)