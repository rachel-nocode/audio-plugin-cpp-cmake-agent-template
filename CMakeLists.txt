cmake_minimum_required(VERSION 3.22)

project(DreamSpace VERSION 1.0.0 LANGUAGES C CXX)

# 1. Fetch JUCE
include(FetchContent)
message(STATUS "Fetching JUCE...")
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.2
)

# Disable extra JUCE components to speed up configuration/build
set(JUCE_BUILD_EXAMPLES OFF CACHE INTERNAL "")
set(JUCE_BUILD_EXTRAS OFF CACHE INTERNAL "")

FetchContent_MakeAvailable(JUCE)

# 2. Add Plugin target
juce_add_plugin(DreamSpace
    PRODUCT_NAME "DreamSpace"
    COMPANY_NAME "witch.audio"
    BUNDLE_ID "com.witchaudio.dreamspace"
    PLUGIN_MANUFACTURER_CODE "Wtch"
    PLUGIN_CODE "DrSp"
    FORMATS VST3 Standalone
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

# 3. Target Source files
target_sources(DreamSpace PRIVATE
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp
)

# 4. Target Settings
target_compile_features(DreamSpace PUBLIC cxx_std_17)

# Link modules
target_link_libraries(DreamSpace PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
)

# Create JuceHeader
juce_generate_juce_header(DreamSpace)
