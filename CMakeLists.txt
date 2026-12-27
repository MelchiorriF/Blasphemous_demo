cmake_minimum_required(VERSION 4.0)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "Minimum policy version for all subprojects")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_library(common INTERFACE)
target_compile_features(common INTERFACE cxx_std_17)
target_compile_options(common INTERFACE
  $<$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>: -Wall>
  $<$<CXX_COMPILER_ID:MSVC>: /W4>
)

add_executable(TP1
    Tappa01/main.cpp
)
target_link_libraries(TP1 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(TP2
    Tappa02/main.cpp
)
target_link_libraries(TP2 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(TP3
    Tappa03/main.cpp
    Tappa03/player.cpp
)
target_link_libraries(TP3 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(TP4
    Tappa04/assets.cpp
    Tappa04/gamestate.cpp
    Tappa04/player.cpp
    Tappa04/spritesheet.cpp
    Tappa04/world.cpp
    Tappa04/main.cpp
)
target_link_libraries(TP4 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(TP5
    Tappa05/assets.cpp
    Tappa05/gamestate.cpp
    Tappa05/player.cpp
    Tappa05/spritesheet.cpp
    Tappa05/world.cpp
    Tappa05/main.cpp
)
target_link_libraries(TP5 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(TP6
    Tappa06/assets.cpp
    Tappa06/gamestate.cpp
    Tappa06/player.cpp
    Tappa06/spritesheet.cpp
    Tappa06/world.cpp
    Tappa06/main.cpp
)
target_link_libraries(TP6 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(TP7
    Tappa07/assets.cpp
    Tappa07/gamestate.cpp
    Tappa07/player.cpp
    Tappa07/spritesheet.cpp
    Tappa07/world.cpp
    Tappa07/main.cpp
)
target_link_libraries(TP7 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(TP8
    Tappa08/assets.cpp
    Tappa08/gamestate.cpp
    Tappa08/player.cpp
    Tappa08/spritesheet.cpp
    Tappa08/world.cpp
    Tappa08/main.cpp
    Tappa08/menu.cpp
)
target_link_libraries(TP8 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(TP9
    Tappa09/assets.cpp
    Tappa09/gamestate.cpp
    Tappa09/player.cpp
    Tappa09/spritesheet.cpp
    Tappa09/world.cpp
    Tappa09/main.cpp
    Tappa09/menu.cpp
    Tappa09/death.cpp
)
target_link_libraries(TP9 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(TP10
    Tappa10/assets.cpp
    Tappa10/gamestate.cpp
    Tappa10/player.cpp
    Tappa10/spritesheet.cpp
    Tappa10/world.cpp
    Tappa10/main.cpp
    Tappa10/menu.cpp
    Tappa10/ending.cpp
)
target_link_libraries(TP10 PRIVATE SFML::Graphics SFML::Audio common)