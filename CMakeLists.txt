cmake_minimum_required(VERSION 3.25)
project(Games LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
    URL_HASH SHA256=2b3ee1e2120c7a0796b33062c7e9a694dd8a8caa56a96319ac8c8ecf54a90d0b
    FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(raylib)

add_executable(game
    main.cpp
    ArcadeGames/Snake/Game.cpp
    ArcadeGames/Snake/Ground.cpp
    ArcadeGames/Snake/Snake.cpp
    ArcadeGames/Tetris/Ground.cpp
    ArcadeGames/Tetris/Tetris.cpp
    ArcadeGames/Tetris/Tetromino.cpp
    BoardGames/ConnectFour/Board.cpp
    BoardGames/ConnectFour/ConnectFour.cpp
    BoardGames/TicTacToe/Board.cpp
    BoardGames/TicTacToe/TicTacToe.cpp
    utils/clearScreen.cpp
    utils/safeInput.cpp
)

target_include_directories(game PRIVATE ${PROJECT_SOURCE_DIR})
target_link_libraries(game PRIVATE raylib)

if(MSVC)
    target_compile_options(game PRIVATE /W4)
else()
    target_compile_options(game PRIVATE -Wall -Wextra -Wpedantic)
endif()
