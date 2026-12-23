# Windows CMD: use native GNU Make and 64-bit MinGW-w64 g++.
ifeq ($(OS),Windows_NT)
    SHELL = cmd.exe
    .SHELLFLAGS = /D /C
    RAYLIB = raylib-5.5_win64_mingw-w64
endif

CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

SRCS = $(wildcard *.cpp utils/*.cpp \
                  BoardGames/TicTacToe/*.cpp BoardGames/ConnectFour/*.cpp \
                  ArcadeGames/Snake/*.cpp ArcadeGames/Tetris/*.cpp)

.PHONY: all setup run clean

all:
ifeq ($(OS),Windows_NT)
	g++ $(CXXFLAGS) $(SRCS) -o game.exe -I$(RAYLIB)/include $(RAYLIB)/lib/libraylib.a -lopengl32 -lgdi32 -lwinmm
else ifeq ($(shell uname -s),Darwin)
	g++ $(CXXFLAGS) $(SRCS) -o game $(shell pkg-config --cflags --libs raylib)
else
	g++ $(CXXFLAGS) $(SRCS) -o game -I/usr/local/include -L/usr/local/lib \
	    -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

setup:
ifeq ($(OS),Windows_NT)
	curl.exe -fL https://github.com/raysan5/raylib/releases/download/5.5/$(RAYLIB).zip -o $(RAYLIB).zip
	tar.exe -xf $(RAYLIB).zip
	del /Q $(RAYLIB).zip
else ifeq ($(shell uname -s),Darwin)
	brew install raylib pkgconf
else
	@echo "Running install.sh to install Linux dependencies..."
	bash install.sh
endif

run: all
ifeq ($(OS),Windows_NT)
	.\game.exe
else
	./game
endif

clean:
ifeq ($(OS),Windows_NT)
	if exist game.exe del /Q game.exe
else
	rm -f game
endif
