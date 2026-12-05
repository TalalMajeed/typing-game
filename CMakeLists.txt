cmake_minimum_required(VERSION 3.21)
project(TypingGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# SFML 2.5 or 2.6. SFML 3 changed its API and is not supported.
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(typing-game
  src/main.cpp
  src/assets.cpp
  src/menus.cpp
  src/game.cpp
  src/profiles.cpp
  src/bomb.cpp
  src/plane.cpp
  src/button.cpp
  src/input.cpp
  src/text.cpp
  src/frame.cpp
  src/fade.cpp
)
target_link_libraries(typing-game PRIVATE sfml-graphics sfml-window sfml-system)

# Lets the game find its assets when started from any folder.
target_compile_definitions(typing-game PRIVATE TYPING_GAME_ASSET_DIR="${CMAKE_SOURCE_DIR}/assets")

if(MSVC)
  target_compile_options(typing-game PRIVATE /W4)
else()
  target_compile_options(typing-game PRIVATE -Wall -Wextra)
endif()

# Windows: put the SFML DLLs next to the executable.
if(WIN32)
  add_custom_command(TARGET typing-game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:typing-game> $<TARGET_FILE_DIR:typing-game>
    COMMAND_EXPAND_LISTS)
endif()
