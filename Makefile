# Makefile for Intelligent Sudoku Generator

# Detect OS and set compiler accordingly
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    CXX = clang++
else
    CXX = g++
endif

CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = sudoku_generator
SOURCES = main.cpp Sudoku.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = Sudoku.h

# Default target
all: $(TARGET)

# Build the main executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET) puzzle.svg

# Install (copy to system path - optional)
install: $(TARGET)
	sudo cp $(TARGET) /usr/local/bin/

# Uninstall
uninstall:
	sudo rm -f /usr/local/bin/$(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: clean $(TARGET)

# Release build (optimized)
release: CXXFLAGS += -O3 -DNDEBUG
release: clean $(TARGET)

# Check for memory leaks (requires valgrind)
memcheck: debug
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

# Format code (requires clang-format)
format:
	clang-format -i *.cpp *.h

# Create distribution package
dist: clean
	tar -czf sudoku_generator.tar.gz *.cpp *.h Makefile README.md

.PHONY: all clean install uninstall run debug release memcheck format dist