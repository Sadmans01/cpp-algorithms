CXX = c++
CXXFLAGS = -std=gnu++17 -Wall -Wextra
SOURCES = $(wildcard src/*.cpp)
TARGETS = $(patsubst src/%.cpp,build/%,$(SOURCES))

all: $(TARGETS)

build/%: src/%.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

build/matrix_layout: examples/matrix-layout/main.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@
