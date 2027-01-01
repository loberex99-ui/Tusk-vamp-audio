cmake_minimum_required(VERSION 3.22)
project(VampireSampler VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(JUCE
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.13
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(VampireSampler
  PRODUCT_NAME "Vampire Sampler"
  COMPANY_NAME "Vampire"
  PLUGIN_MANUFACTURER_CODE Vamp
  PLUGIN_CODE Vsmp
  FORMATS VST3
  IS_SYNTH TRUE
  NEEDS_MIDI_INPUT TRUE)

target_sources(VampireSampler PRIVATE Plugin.cpp)

target_compile_definitions(VampireSampler PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_USE_MP3AUDIOFORMAT=1
  JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(VampireSampler
  PRIVATE juce::juce_audio_utils
  PUBLIC juce::juce_recommended_config_flags)
