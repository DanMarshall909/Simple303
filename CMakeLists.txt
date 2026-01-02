cmake_minimum_required(VERSION 3.24)
project(Simple303 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE
add_subdirectory(JUCE)

# Create the plugin
juce_add_plugin(Simple303
    PRODUCT_NAME "Simple303"
    COMPANY_NAME "Simple303"
    FORMATS VST3 Standalone
    PLUGIN_DESCRIPTION "A TB-303 bassline synthesizer emulation"
    PLUGIN_CODE S303
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
)

# Plugin source files
target_sources(Simple303 PRIVATE
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
    src/Synth/Oscillator.cpp
    src/Synth/Filter.cpp
    src/Synth/Envelope.cpp
    src/Synth/Voice.cpp
)

# Include directories
target_include_directories(Simple303 PRIVATE
    src
    src/Synth
)

# Link JUCE
target_link_libraries(Simple303 PRIVATE
    juce::juce_audio_basics
    juce::juce_audio_devices
    juce::juce_audio_formats
    juce::juce_audio_processors
    juce::juce_audio_utils
    juce::juce_core
    juce::juce_data_structures
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_gui_extra
    juce::juce_dsp
)

# Define compiler definitions
target_compile_definitions(Simple303 PRIVATE
    JUCE_IGNORE_VST3_MISMATCHED_PARAMETER_ID_WARNING=1
)

# Compiler options
if(MSVC)
    target_compile_options(Simple303 PRIVATE /fp:fast)
else()
    target_compile_options(Simple303 PRIVATE -ffast-math)
endif()
