cmake_minimum_required(VERSION 3.16)
project(CyberSerpent LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# SFML Dependency setup
find_package(SFML 2.6 COMPONENTS graphics window audio system QUIET)

if(NOT SFML_FOUND)
    message(STATUS "SFML 2.6+ not found locally. Fetching SFML via CMake FetchContent...")
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build SFML as static libraries" FORCE)
    set(SFML_USE_STATIC_STD_LIBS ON CACHE BOOL "Use static std libs" FORCE)
    if(MINGW)
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++")
    endif()
    include(FetchContent)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        2.6.1
    )
    FetchContent_MakeAvailable(SFML)
endif()

# Source files
set(SOURCES
    main.cpp
    Game.cpp
    Snake.cpp
    Food.cpp
    ParticleSystem.cpp
    SoundManager.cpp
)

set(HEADERS
    Game.h
    Snake.h
    Food.h
    ParticleSystem.h
    SoundManager.h
)

add_executable(CyberSerpent ${SOURCES} ${HEADERS})

target_include_directories(CyberSerpent PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(CyberSerpent PRIVATE SFML_STATIC)

if(TARGET sfml-graphics)
    target_link_libraries(CyberSerpent PRIVATE sfml-graphics sfml-window sfml-audio sfml-system)
elseif(TARGET SFML::Graphics)
    target_link_libraries(CyberSerpent PRIVATE SFML::Graphics SFML::Window SFML::Audio SFML::System)
else()
    target_link_libraries(CyberSerpent PRIVATE sfml-graphics sfml-window sfml-audio sfml-system)
endif()

# Set working directory for debugging in IDEs
set_target_properties(CyberSerpent PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
