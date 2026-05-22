cmake_minimum_required(VERSION 3.20)

project(OpenOBMovement LANGUAGES CXX)

if(NOT MSVC)
    message(FATAL_ERROR "This OBSE plugin scaffold requires MSVC because the current hooks use 32-bit naked inline assembly.")
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "This OBSE plugin must be configured as Win32/x86 for Oblivion and OBSE.")
endif()

add_library(OpenOBMovement SHARED
    src/Hooks.cpp
    src/MovementDisciplines.cpp
    src/Oblivion.cpp
    src/ObseCommands.cpp
    src/Plugin.cpp
    src/Raycast.cpp
    src/RuntimeConfig.cpp
    src/Trampoline.cpp
)

target_compile_features(OpenOBMovement PRIVATE cxx_std_17)
target_compile_definitions(OpenOBMovement PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)
target_include_directories(OpenOBMovement PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

if(MSVC)
    target_compile_options(OpenOBMovement PRIVATE /W4 /permissive- /arch:SSE2)
endif()

set_target_properties(OpenOBMovement PROPERTIES
    OUTPUT_NAME "OpenOBMovement"
    SUFFIX ".dll"
)
