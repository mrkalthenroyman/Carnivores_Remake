cmake_minimum_required(VERSION 3.21)

project(CarnivoresAudioEngine LANGUAGES C)

# Temporary compile sentinel for BUILD-001.
# This is not an Audio Engine runtime or a public API.
add_library(audio_engine_build_probe STATIC
    src/build_probe.c
)

set_target_properties(audio_engine_build_probe PROPERTIES
    C_STANDARD 23
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO
)
