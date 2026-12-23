## This is a collection of games of all kinds, which I have played and loved, and I am going to implement the same in C++. 

**Tic-tac-toe**, **Connect Four**, **Snake** and **Tetris** are completely implemented and ready to play. 

**Snake**:- 

<img width="880" height="540" alt="Snake" src="https://github.com/user-attachments/assets/84582d0f-743a-4b3a-86a4-0a9f119deb09" />

**Tetris**:-

<img width="1280" height="720" alt="Tetris" src="https://github.com/user-attachments/assets/5a136b19-1cae-42f6-8ac8-b53ff0cd3083" />


**TicTacToe**:- 

<img width="880" height="540" alt="TicTacToe" src="https://github.com/user-attachments/assets/ccb15407-8a4c-4f39-b12d-8435f9830e8f" />

**ConnectFour**:- 

<img width="880" height="540" alt="ConnectFour" src="https://github.com/user-attachments/assets/a1b2adf1-8b0e-4a4e-bc4d-2cba566f4272" />

## Build Instructions

You need CMake 3.25 or newer and a C++17 compiler. CMake uses raylib if it is installed, and downloads it otherwise.

### Linux
Install the build tools and the libraries raylib needs once (Debian and Ubuntu):

```bash
sudo apt install cmake build-essential libasound2-dev libx11-dev libxrandr-dev libxi-dev \
    libxcursor-dev libxinerama-dev libgl1-mesa-dev libglu1-mesa-dev
```

Then build and run:

```bash
cmake -B build
cmake --build build
./build/game
```

### macOS
Run `brew install cmake raylib` once, then use the same commands as Linux.

### Windows
With MinGW-w64 and CMake installed:

```bat
cmake -B build -G "MinGW Makefiles"
cmake --build build
build\game.exe
```

More games coming soon......
