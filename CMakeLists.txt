cmake_minimum_required(VERSION 3.22)

project(LeDigit
    VERSION 1.0.0
    DESCRIPTION "Polyphonic four-operator FM sound module"
    LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version")
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "macOS architectures")
endif()

option(LEDIGIT_BUILD_TESTS "Build the engine and preset tests" ON)
option(LEDIGIT_BUILD_PREVIEW "Build the off-screen interface renderer" OFF)
set(JUCE_DIR "$ENV{JUCE_DIR}" CACHE PATH
    "Path to a local JUCE 9 source tree. If empty, ~/JUCE is used when present, otherwise JUCE is fetched.")

if(NOT JUCE_DIR)
    if(EXISTS "$ENV{HOME}/JUCE/CMakeLists.txt")
        set(JUCE_DIR "$ENV{HOME}/JUCE" CACHE PATH
            "Path to a local JUCE 9 source tree. If empty, ~/JUCE is used when present, otherwise JUCE is fetched." FORCE)
    elseif(EXISTS "$ENV{USERPROFILE}/JUCE/CMakeLists.txt")
        set(JUCE_DIR "$ENV{USERPROFILE}/JUCE" CACHE PATH
            "Path to a local JUCE 9 source tree. If empty, ~/JUCE is used when present, otherwise JUCE is fetched." FORCE)
    endif()
endif()

if(JUCE_DIR)
    message(STATUS "Using local JUCE from ${JUCE_DIR}")
    add_subdirectory("${JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE" EXCLUDE_FROM_ALL)
else()
    message(STATUS "Fetching JUCE 9.0.7 from GitHub")
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 9.0.7
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

find_package(Threads REQUIRED)

# -----------------------------------------------------------------------------
# Vendored AMY synthesiser (compiled as a static C library)
# -----------------------------------------------------------------------------
file(GLOB LEDIGIT_AMY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/amy/src/*.c")

add_library(LeDigitAmy STATIC ${LEDIGIT_AMY_SOURCES} Source/AmyHostMidi.c)
set_target_properties(LeDigitAmy PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    C_STANDARD 11
    C_STANDARD_REQUIRED ON)
target_include_directories(LeDigitAmy PUBLIC third_party/amy/src)
target_compile_definitions(LeDigitAmy PUBLIC
    AMY_SAMPLE_RATE=48000
    BLOCK_SIZE_BITS=8
    AMY_WAVETABLE
    AMY_NO_MINIAUDIO
    AMY_HOST_MIDI=1)
if(MSVC)
    target_compile_options(LeDigitAmy PRIVATE /W0)
else()
    target_compile_options(LeDigitAmy PRIVATE -w)
endif()
target_link_libraries(LeDigitAmy PUBLIC Threads::Threads)
if(UNIX)
    target_link_libraries(LeDigitAmy PUBLIC m)
endif()

# -----------------------------------------------------------------------------
# Embedded assets
# -----------------------------------------------------------------------------
juce_add_binary_data(LeDigitAssets
    HEADER_NAME LeDigitAssets.h
    NAMESPACE LeDigitAssets
    SOURCES
        Assets/onctom_logo.png
        Assets/fonts/BarlowCondensed-Regular.ttf
        Assets/fonts/BarlowCondensed-Medium.ttf
        Assets/fonts/BarlowCondensed-SemiBold.ttf)

set(LEDIGIT_SHARED_SOURCES
    Source/Presets.cpp
    Source/Presets.h
    Source/Parameters.cpp
    Source/Parameters.h
    Source/SoundEngine.cpp
    Source/SoundEngine.h
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/ui/Controls.cpp
    Source/ui/Controls.h
    Source/ui/LeDigitLookAndFeel.cpp
    Source/ui/LeDigitLookAndFeel.h
    Source/ui/Layout.h)

set(LEDIGIT_FORMATS VST3 Standalone)
if(APPLE)
    list(APPEND LEDIGIT_FORMATS AU)
endif()

juce_add_plugin(LeDigit
    COMPANY_NAME "oncTom"
    BUNDLE_ID "com.onctom.ledigit"
    PRODUCT_NAME "LeDigit"
    PLUGIN_NAME "LeDigit"
    DESCRIPTION "Polyphonic four-operator FM sound module"
    VERSION ${PROJECT_VERSION}
    BUILD_VERSION ${PROJECT_VERSION}
    PLUGIN_MANUFACTURER_CODE Onct
    PLUGIN_CODE LDGT
    IS_SYNTH TRUE
    IS_MIDI_EFFECT FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    VST3_CATEGORIES "Instrument"
    AU_MAIN_TYPE "kAudioUnitType_MusicDevice"
    FORMATS ${LEDIGIT_FORMATS}
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(LeDigit PRIVATE ${LEDIGIT_SHARED_SOURCES})
target_include_directories(LeDigit PRIVATE Source)
target_compile_definitions(LeDigit PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_REPORT_APP_USAGE=0)
target_link_libraries(LeDigit
    PRIVATE
        LeDigitAssets
        LeDigitAmy
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

# -----------------------------------------------------------------------------
# Off-screen panel renderer
# -----------------------------------------------------------------------------
if(LEDIGIT_BUILD_PREVIEW)
    juce_add_console_app(LeDigitPreview PRODUCT_NAME "LeDigitPreview")
    target_sources(LeDigitPreview PRIVATE Tools/PreviewRender.cpp ${LEDIGIT_SHARED_SOURCES})
    target_include_directories(LeDigitPreview PRIVATE Source)
    target_compile_definitions(LeDigitPreview PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_REPORT_APP_USAGE=0)
    target_link_libraries(LeDigitPreview
        PRIVATE LeDigitAssets LeDigitAmy juce::juce_audio_utils
        PUBLIC juce::juce_recommended_config_flags)
endif()

# -----------------------------------------------------------------------------
# Tests
# -----------------------------------------------------------------------------
if(LEDIGIT_BUILD_TESTS)
    juce_add_console_app(LeDigitTests PRODUCT_NAME "LeDigitTests")
    target_sources(LeDigitTests PRIVATE
        Tests/LeDigitTests.cpp
        Source/Presets.cpp
        Source/Presets.h
        Source/Parameters.cpp
        Source/Parameters.h
        Source/SoundEngine.cpp
        Source/SoundEngine.h)
    target_include_directories(LeDigitTests PRIVATE Source)
    target_compile_definitions(LeDigitTests PRIVATE JUCE_STANDALONE_APPLICATION=1)
    target_link_libraries(LeDigitTests
        PRIVATE
            LeDigitAmy
            juce::juce_audio_basics
            juce::juce_audio_processors
        PUBLIC
            juce::juce_recommended_config_flags
            juce::juce_recommended_warning_flags)
    enable_testing()
    add_test(NAME LeDigitTests COMMAND LeDigitTests)
endif()
