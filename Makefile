# Makefile at project root

CXX := g++
CXXFLAGS := -O3 -std=c++17 -Iinclude
LDFLAGS :=

SRC := $(wildcard src/*.cpp)
OBJ := $(SRC:src/%.cpp=build/%.o)
BIN := build/train build/evaluate

all: $(BIN)

build/%.o: src/%.cpp | build
    $(CXX) $(CXXFLAGS) -c $< -o $@

build/train: build/train.o
    $(CXX) $^ $(LDFLAGS) -o $@

build/evaluate: build/evaluate.o
    $(CXX) $^ $(LDFLAGS) -o $@

build:
    mkdir -p build

clean:
    rm -rf build

.PHONY: all clean

