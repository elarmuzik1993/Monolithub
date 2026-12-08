# MONOLITHUB - the Monolit Beatz plugin hub (install, update and remove the plugins), with JUCE 8.
#   cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --config Release
# JUCE comes from GitHub (or -DMONOLITHUB_JUCE_DIR=/path/to/JUCE).
cmake_minimum_required(VERSION 3.22)

if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "")
    if(NOT CMAKE_OSX_ARCHITECTURES)
        set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE)
    endif()
endif()
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# the version is the one in VERSION (the release, the file names and the window all say the same)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" MONOLITHUB_VERSION)
string(STRIP "${MONOLITHUB_VERSION}" MONOLITHUB_VERSION)

project(MONOLITHUB VERSION ${MONOLITHUB_VERSION} LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(MONOLITHUB_JUCE_DIR "" CACHE PATH "a JUCE checkout (empty: from GitHub)")
if(MONOLITHUB_JUCE_DIR)
    add_subdirectory(${MONOLITHUB_JUCE_DIR} juce)
else()
    include(FetchContent)
    FetchContent_Declare(juce
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.9
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(juce)
endif()

# a build without the internet libraries and X extensions (only for a quick local test)
option(MONOLITHUB_LOCAL_TEST "build without libcurl and the X extensions" OFF)

set(MONOLITHUB_DEFS
    JUCE_WEB_BROWSER=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    MONOLITHUB_VERSION_STRING="${MONOLITHUB_VERSION}")
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT MONOLITHUB_LOCAL_TEST)
    list(APPEND MONOLITHUB_DEFS JUCE_USE_CURL=1 JUCE_LOAD_CURL_SYMBOLS_LAZILY=1)
else()
    list(APPEND MONOLITHUB_DEFS JUCE_USE_CURL=0)
endif()
if(MONOLITHUB_LOCAL_TEST)
    list(APPEND MONOLITHUB_DEFS JUCE_USE_XRANDR=0 JUCE_USE_XINERAMA=0 JUCE_USE_XCURSOR=0 JUCE_USE_XRENDER=0)
endif()

# the site's two fonts and the M mark, carried in the app so it looks the same on every computer
juce_add_binary_data(MONOLITHUBData SOURCES
    fonts/BebasNeue.ttf
    fonts/Inter-Regular.ttf
    fonts/Inter-Medium.ttf
    fonts/Inter-Bold.ttf
    res/logo.png)

# the part that knows the list, the folders and the archives - no windows (the tests use it too)
set(MONOLITHUB_CORE src/Catalog.cpp src/Installer.cpp)

juce_add_gui_app(MONOLITHUB
    PRODUCT_NAME "MONOLITHUB"
    COMPANY_NAME "Monolit Beatz"
    BUNDLE_ID "com.monolitbeatz.monolithub"
    VERSION ${MONOLITHUB_VERSION}
    ICON_BIG res/icon.png
    MICROPHONE_PERMISSION_ENABLED FALSE)

target_sources(MONOLITHUB PRIVATE
    src/Main.cpp
    src/MainComponent.cpp
    src/Look.cpp
    src/SelfUpdate.cpp
    src/Notes.cpp
    ${MONOLITHUB_CORE})
target_include_directories(MONOLITHUB PRIVATE src)
target_compile_definitions(MONOLITHUB PRIVATE ${MONOLITHUB_DEFS})
target_link_libraries(MONOLITHUB PRIVATE
    MONOLITHUBData
    juce::juce_gui_extra
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags)

# the tests: a list with plugins in made-up archives, installed, found, updated and removed in a made-up home
option(MONOLITHUB_TESTS "build the installer tests" ON)
if(MONOLITHUB_TESTS)
    juce_add_console_app(MONOLITHUBTests PRODUCT_NAME "MONOLITHUBTests")
    target_sources(MONOLITHUBTests PRIVATE tests/installer_tests.cpp ${MONOLITHUB_CORE})
    target_include_directories(MONOLITHUBTests PRIVATE src)
    target_compile_definitions(MONOLITHUBTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
        MONOLITHUB_VERSION_STRING="${MONOLITHUB_VERSION}")
    target_link_libraries(MONOLITHUBTests PRIVATE juce::juce_events juce::juce_recommended_config_flags)
endif()
