cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(GDAspect_Utils VERSION 1.0.0)

# Add all source files inside src (recursively)
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

# Set up the mod binary
add_library(${PROJECT_NAME} SHARED ${SOURCES}
    src/Hooks/LevelInfoLayer.cpp
    src/Popups/DevRatePopup.hpp
    src/Popups/DevRatePopup.cpp
    src/Popups/FeatureLevelPopup.hpp
    src/Popups/FeatureLevelPopup.cpp
    src/Managers/SettingsManager.hpp
    src/Managers/SettingsManager.cpp
    src/Hooks/LevelCell.cpp
    src/Hooks/AccountBanPopup.cpp)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

CPMAddPackage("gh:dankmeme01/cue#main")

target_link_libraries(${PROJECT_NAME} cue)

# Set up dependencies, resources, and link Geode.
setup_geode_mod(${PROJECT_NAME})
