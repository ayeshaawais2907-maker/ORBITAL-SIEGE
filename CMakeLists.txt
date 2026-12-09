cmake_minimum_required(VERSION 3.16)
project(OrbitalSiege CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML 2.6.x  (set SFML_DIR to <sfml>/lib/cmake/SFML if CMake cannot find it)
find_package(SFML 2.6 COMPONENTS graphics window system audio REQUIRED)

file(GLOB_RECURSE GAME_SOURCES src/*.cpp)
add_executable(OrbitalSiege ${GAME_SOURCES})
target_link_libraries(OrbitalSiege PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)

# copy assets (sprites, sounds, music, fonts) next to the executable
add_custom_command(TARGET OrbitalSiege POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:OrbitalSiege>/assets)

# Headless tests of the game logic (no SFML needed):  cmake --build . --target logic_tests save_tests
file(GLOB LOGIC_SOURCES src/core/*.cpp src/entities/*.cpp src/weapons/*.cpp src/ships/*.cpp src/enemies/*.cpp src/world/*.cpp)
add_executable(logic_tests EXCLUDE_FROM_ALL tests/test_logic.cpp ${LOGIC_SOURCES})
add_executable(save_tests EXCLUDE_FROM_ALL tests/test_save.cpp src/save/SaveManager.cpp)
