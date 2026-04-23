cmake_minimum_required(VERSION 3.22.1)

project("phantommic")

# Add Oboe (Assuming it's added via Gradle or as a subdirectory)
# For now, we will declare our library and its sources

# Find SoundTouch sources
file(GLOB SOUNDTOUCH_SOURCES
    soundtouch/AAFilter.cpp
    soundtouch/BPMDetect.cpp
    soundtouch/cpu_detect_x86.cpp
    soundtouch/FIFOSampleBuffer.cpp
    soundtouch/FIRFilter.cpp
    soundtouch/InterpolateCubic.cpp
    soundtouch/InterpolateLinear.cpp
    soundtouch/InterpolateShannon.cpp
    soundtouch/mmx_optimized.cpp
    soundtouch/PeakFinder.cpp
    soundtouch/RateTransposer.cpp
    soundtouch/SoundTouch.cpp
    soundtouch/sse_optimized.cpp
    soundtouch/TDStretch.cpp
)

add_library(
    phantommic
    SHARED
    AudioEngine.cpp
    VoiceChanger.cpp
    HookManager.cpp
    ${SOUNDTOUCH_SOURCES}
)

# Set SoundTouch to use Float samples
target_compile_definitions(phantommic PRIVATE SOUNDTOUCH_FLOAT_SAMPLES)
target_include_directories(phantommic PRIVATE soundtouch)

# Search for Oboe using Prefab
find_package(oboe REQUIRED CONFIG)

# Search for log library (for Android logging)
find_library(
    log-lib
    log
)

target_link_libraries(
    phantommic
    ${log-lib}
    oboe::oboe
)
