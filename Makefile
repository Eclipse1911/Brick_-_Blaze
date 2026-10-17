# Makefile for Dangerous Relics (C++17 / SDL2)
CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2 -Iinclude
LDFLAGS ?=

# Detect OS
UNAME_S := $(shell uname -s 2>/dev/null || echo Windows)

ifeq ($(UNAME_S), Linux)
    CXXFLAGS += $(shell sdl2-config --cflags)
    LDFLAGS += $(shell sdl2-config --libs) -lSDL2_image -lSDL2_ttf
    TARGET = DangerousRelics
else ifeq ($(UNAME_S), Darwin)
    CXXFLAGS += $(shell sdl2-config --cflags)
    LDFLAGS += $(shell sdl2-config --libs) -lSDL2_image -lSDL2_ttf
    TARGET = DangerousRelics
else
    # Windows / MinGW
    CXXFLAGS += $(shell sdl2-config --cflags 2>/dev/null || echo -I/usr/include/SDL2)
    LDFLAGS += $(shell sdl2-config --libs 2>/dev/null || echo -lmingw32 -lSDL2main -lSDL2) -lSDL2_image -lSDL2_ttf
    TARGET = DangerousRelics.exe
endif

SRC = src/main.cpp \
      src/Game.cpp \
      src/Player.cpp \
      src/Enemy.cpp \
      src/NPC.cpp \
      src/DialogueSystem.cpp \
      src/Level.cpp \
      src/Camera.cpp \
      src/HUD.cpp \
      src/AssetManager.cpp

OBJ = $(SRC:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET)
