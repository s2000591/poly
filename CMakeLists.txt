cmake_minimum_required(VERSION 3.22)
project(Poly VERSION 0.3.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
add_executable(render render.cpp)
option(BUILD_PLUGIN "Build JUCE VST3 and Standalone" ON)
if(BUILD_PLUGIN)
  include(FetchContent)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6 GIT_SHALLOW TRUE)
  # Pin the tested UI revision. Offline override: FETCHCONTENT_SOURCE_DIR_KIRJASTO
  FetchContent_Declare(kirjasto GIT_REPOSITORY https://github.com/s2000591/kirjasto.git
      GIT_TAG ca8ef2dd1d0ed826f2de30779e6831c57a9498bb
      GIT_SUBMODULES "" SOURCE_SUBDIR include/ui)
  FetchContent_MakeAvailable(JUCE kirjasto)
  juce_add_plugin(Poly COMPANY_NAME "Attic Workshop" PLUGIN_MANUFACTURER_CODE Vuoh PLUGIN_CODE Poly
      IS_SYNTH TRUE NEEDS_MIDI_INPUT TRUE FORMATS VST3 Standalone PRODUCT_NAME Poly)
  juce_generate_juce_header(Poly)
  target_include_directories(Poly PRIVATE "${kirjasto_SOURCE_DIR}/include")
  target_sources(Poly PRIVATE Plugin.cpp)
  target_compile_definitions(Poly PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
  target_link_libraries(Poly PRIVATE juce::juce_audio_utils)
endif()
