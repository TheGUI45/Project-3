# Makefile for Corner Grocer Item Tracker
# Author: Nate Cowart
# Date: October 13, 2025
# Project: Corner Grocer Item Tracker
# Purpose: Optional g++ build rules for local compilation/testing.
# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2

# Target executable name
TARGET = CornerGrocerTracker

# Source files
SOURCES = main.cpp GroceryTracker.cpp

# Header files
HEADERS = GroceryTracker.h

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	del /Q *.o $(TARGET).exe frequency.dat 2>nul || true

# Rebuild everything
rebuild: clean all

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean rebuild run